#!/usr/bin/env python3
"""Every level slot (M5): warp headless, check player control, and verify parity at load."""

import argparse
import concurrent.futures
import json
import os
from pathlib import Path
import queue
import shutil
import struct
import subprocess
import sys
import threading
import time
import zlib

sys.dont_write_bytecode = True

ROOT = Path(__file__).resolve().parents[1]
TOOLS_DIR = Path(__file__).resolve().parent
if str(TOOLS_DIR) not in sys.path:
    sys.path.insert(0, str(TOOLS_DIR))
import parity as native_parity  # noqa: E402

OUT = ROOT / "work" / "levels"
SETTLE = 60         # updates the player must keep control before slot counts as reached
SETTLE_FRAME = 100  # report frame and final parity checkpoint: N updates after control starts
MAX_AFTER = 3600    # updates after the warp before giving up
HANG_S = 30         # seconds without a game update = hung
WARP_STORY = 2417
WARP_HUB = 2008
MAX_JOBS = 4

EXPECT = {"story": "reached", "hub": "reached", "cutscene": "played", "test": None}
SLOTS = [
    ("ANH Final Cutscene", "cutscene"), ("Asteroid Chase 1", "story"), ("Asteroid Chase 2", "story"),
    ("Asteroid Chase 3", "story"), ("Jabba's Tower", "story"), ("Mos Eisley Streets", "story"),
    ("Blockade Runner 1", "story"), ("Blockade Runner 2", "story"), ("Blockade Runner 3", "story"),
    ("Cantina Arena Lobby", "story"), ("Cantina Episode IV", "hub"), ("Cantina Episode V", "hub"),
    ("Cantina Episode VI", "hub"), ("Cantina Hangar", "hub"), ("Cantina Main", "hub"), ("Character Creator", "hub"),
    ("Cloud City Escape 1", "story"), ("Cloud City Escape 2", "story"), ("Cloud City Escape 3", "cutscene"),
    ("Cloud City Trap 1", "story"), ("Cloud City Trap 2", "story"), ("Cloud City Trap 3", "cutscene"),
    ("Death Star 2 Battle 1", "story"), ("Death Star 2 Battle 2", "story"), ("Death Star 2 Battle 3", "story"),
    ("Death Star 2 Battle 4", "story"), ("Death Star Escape 1", "story"), ("Death Star Escape 2", "cutscene"),
    ("Death Star Escape 3", "story"), ("Death Star Escape 4", "cutscene"), ("Death Star Rescue 1", "story"),
    ("Death Star Rescue 2", "story"), ("Death Star Rescue 2 Reactor", "story"), ("Death Star Rescue 3", "story"),
    ("Death Star Rescue 4", "cutscene"), ("Emperor Fight 1", "story"), ("Emperor Fight 2", "story"),
    ("Endor Battle 1", "cutscene"), ("Endor Battle 2", "story"), ("Endor Battle 3", "story"), ("Endor Battle 4", "story"),
    ("Endor Battle 5", "story"), ("ESB Final Cutscene", "cutscene"), ("Hoth Battle 1", "story"),
    ("Hoth Battle 2", "story"), ("Hoth Battle 3", "cutscene"), ("Hoth Escape 1", "story"), ("Hoth Escape 2", "story"),
    ("Hoth Escape 3", "story"), ("Hoth Escape 4", "story"), ("Jabba's Palace 1", "story"),
    ("Jabba's Palace 2", "cutscene"), ("Jabba's Palace 3", "story"), ("Mos Eisley 1", "story"), ("Mos Eisley 2", "story"),
    ("Mos Eisley 3", "story"), ("Mos Eisley Cantina", "story"), ("ROTJ Final Cutscene", "cutscene"),
    ("Sandbox", "test"), ("Sarlacc Pit 1", "story"), ("Sarlacc Pit 2", "story"), ("Sarlacc Pit 3", "story"),
    ("Sarlacc Pit 4", "story"), ("Space Cutscene", "story"), ("Speeder Chase 1", "story"),
    ("Speeder Chase 2", "cutscene"), ("Speeder Chase 3", "story"), ("Speeder Chase 4", "story"),
    ("Speeder Chase 5", "story"), ("Tatooine 1", "story"), ("Tatooine 2", "story"), ("Trench Run 1", "story"),
    ("Trench Run 2", "cutscene"), ("Test Map", "test"),
]
assert len(SLOTS) == 74

OUT_LOCK = threading.RLock()


def say(s=""):
    with OUT_LOCK:
        print(s, flush=True)


def bmp_to_png(bmp_bytes):
    """24-bit uncompressed BMP -> PNG bytes."""
    off = struct.unpack_from("<I", bmp_bytes, 10)[0]
    w, h = struct.unpack_from("<ii", bmp_bytes, 18)
    bpp = struct.unpack_from("<H", bmp_bytes, 28)[0]
    if bpp != 24 or bmp_bytes[:2] != b"BM":
        raise ValueError(f"unsupported BMP (bpp={bpp})")
    flip = h > 0
    h = abs(h)
    stride = (w * 3 + 3) & ~3
    rows = []
    for y in range(h):
        src = off + (h - 1 - y if flip else y) * stride
        row = bytearray(bmp_bytes[src : src + w * 3])
        row[0::3], row[2::3] = row[2::3], row[0::3]
        rows.append(b"\0" + bytes(row))

    def chunk(tag, data):
        c = struct.pack(">I", len(data)) + tag + data
        return c + struct.pack(">I", zlib.crc32(tag + data) & 0xFFFFFFFF)

    ihdr = struct.pack(">IIBBBBB", w, h, 8, 2, 0, 0, 0)
    return b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", ihdr) + chunk(b"IDAT", zlib.compress(b"".join(rows), 6)) + chunk(b"IEND", b"")


def plan(slot):
    """Return (scenario_stem, warp_tuple, warp_update)."""
    if SLOTS[slot][1] == "hub":
        return "warp_hub", (slot, 10), WARP_HUB
    return "warp_story", (slot, None), WARP_STORY


def parse_line(line):
    p = line.split()
    if len(p) == 16 and p[0] == "status":
        v = dict(zip(p[2::2], p[3::2]))
        return dict(
            kind="status",
            u=int(p[1]),
            base=int(v["base"], 16),
            slot=int(v["slot"]),
            overlay=int(v["overlay"], 16),
            cut=int(v["cut"]),
            player=int(v["player"]),
            scripted=int(v["scripted"]),
            frame=int(v["frame"]),
        )
    if len(p) == 6 and p[0] == "warp" and p[4] == "->":
        return dict(kind="warp", u=int(p[1]), old=int(p[3]), new=int(p[5]))
    return None


def control(st, slot, level_state):
    return (
        st["base"] == level_state
        and st["slot"] == slot
        and st["overlay"] == 0x30
        and not st["cut"]
        and st["player"]
        and not st["scripted"]
    )


class Tracker:
    """Tracks status lines of one run and decides what happened to the slot."""

    def __init__(self, slot, warp_u, level_state):
        self.slot = slot
        self.warp_u = warp_u
        self.level_state = level_state
        self.warped = None
        self.loaded = None
        self.intro = False
        self.ctl = None
        self.reached = None
        self.left = None
        self.last = None
        self.frames = []

    def feed(self, ev):
        if ev["kind"] == "warp":
            self.warped = ev["u"]
            return
        st = ev
        self.last = ev
        self.frames.append((st["u"], st["frame"]))
        if self.warped is None:
            return
        in_slot = st["base"] == self.level_state and st["slot"] == self.slot
        if in_slot and self.loaded is None:
            self.loaded = st["u"]
        if self.loaded is not None and not in_slot and self.left is None and st["base"] != 0xFF:
            self.left = (st["u"], st["base"], st["slot"])
        if in_slot and st["cut"] and self.reached is None:
            self.intro = True
        if control(st, self.slot, self.level_state):
            if self.ctl is None:
                self.ctl = st["u"]
        else:
            self.ctl = None

    def at(self, u):
        if self.reached is None and self.ctl is not None and u - self.ctl >= SETTLE:
            self.reached = self.ctl

    def done(self, u):
        if self.reached is not None:
            return u >= self.reached + SETTLE_FRAME
        if self.left is not None:
            return u >= self.left[0] + SETTLE_FRAME
        return False

    def frame_for(self, u):
        best = None
        for uu, f in self.frames:
            if uu <= u:
                best = f + 2 * (u - uu)
        return best


def survey(slot, d, exe, rom, reference):
    stem, warp, warp_u = plan(slot)
    sc = reference.Scenario(stem)
    stop = warp_u + MAX_AFTER
    sc.override(stop, [stop])

    shutil.rmtree(d, ignore_errors=True)
    survey_dir = d / "survey"
    bmp_dir = d / "bmp"
    save_dir = d / "save"
    survey_dir.mkdir(parents=True)
    bmp_dir.mkdir(parents=True)
    save_dir.mkdir(parents=True)
    native_parity.write_plan(survey_dir / "plan.txt", sc)

    cmd = [
        str(exe),
        str(rom),
        "--parity",
        str(survey_dir),
        "--savedir",
        str(save_dir),
        "--dump",
        str(bmp_dir),
        "--dumpfrom",
        str(2 * warp_u - 40),
        "--every",
        "20",
    ] + native_parity.warp_args(warp)

    tr = Tracker(slot, warp_u, reference.LEVEL_STATE)
    q = queue.Queue()
    t0 = time.time()
    log_path = d / "run.log"
    log = log_path.open("w")
    proc = subprocess.Popen(
        cmd,
        cwd=d,
        env=dict(os.environ, LSW2_ROM=str(rom)),
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
        errors="replace",
    )

    def reader():
        for line in proc.stdout:
            q.put(line)
        q.put(None)

    threading.Thread(target=reader, daemon=True).start()
    outcome = None
    last_t = time.time()
    tail = []
    while True:
        try:
            line = q.get(timeout=1)
        except queue.Empty:
            if time.time() - last_t > HANG_S:
                outcome = "hung"
                break
            continue
        if line is None:
            break
        log.write(line)
        tail = (tail + [line.rstrip()])[-10:]
        ev = parse_line(line.strip())
        if not ev:
            continue
        last_t = time.time()
        tr.feed(ev)
        if ev["kind"] == "status":
            tr.at(ev["u"])
            if tr.done(ev["u"]):
                outcome = "stopped"
                break
    if proc.poll() is None:
        proc.kill()
    code = proc.wait()
    log.close()
    dt = time.time() - t0
    last_u = tr.last["u"] if tr.last else 0
    if outcome is None:
        outcome = "ended" if code == 0 else "crashed"

    res = dict(
        slot=slot,
        name=SLOTS[slot][0],
        kind=SLOTS[slot][1],
        scenario=stem,
        warp=list(warp),
        seconds=round(dt, 1),
        warped=tr.warped,
        loaded=tr.loaded,
        intro=tr.intro,
        control=tr.reached,
        last_update=last_u,
        left=tr.left,
        exit=code if outcome == "crashed" else None,
    )
    if outcome == "hung":
        res["result"] = "hung"
    elif outcome == "crashed":
        res["result"] = "crashed"
        res["tail"] = tail
    elif tr.warped is None or tr.loaded is None:
        res["result"] = "not-loaded"
    elif tr.reached is not None:
        res["result"] = "reached"
    elif tr.left is not None:
        res["result"] = "played"
    else:
        res["result"] = "no-control"

    if tr.last:
        res["last_status"] = {k: tr.last[k] for k in ("u", "base", "slot", "overlay", "cut", "player", "scripted")}

    if tr.reached is not None:
        u_pic = tr.reached + SETTLE_FRAME
    elif tr.left:
        u_pic = (tr.loaded + tr.left[0]) // 2
    else:
        u_pic = last_u
    want = tr.frame_for(u_pic) or 0
    bmps = sorted(bmp_dir.glob("*.bmp"))
    pick = None
    for b in bmps:
        if int(b.stem) <= want:
            pick = b
    pick = pick or (bmps[-1] if bmps else None)
    if pick:
        png = OUT / f"{slot:02d}.png"
        png.write_bytes(bmp_to_png(pick.read_bytes()))
        res["frame"] = int(pick.stem)
        res["png"] = str(png.relative_to(ROOT) if png.is_relative_to(ROOT) else png)
    shutil.rmtree(bmp_dir, ignore_errors=True)
    return res


def checkpoints(res):
    w = res["warped"]
    if res["control"] is not None:
        end = res["control"] + SETTLE_FRAME
    elif res["left"]:
        end = res["left"][0] + SETTLE_FRAME
    else:
        end = res["last_update"]
    cps = {w - 17, w, w + 1, w + 3, end} | set(range((w // 100 + 1) * 100, end, 100))
    if res["control"] is not None:
        cps |= {res["control"], res["control"] + 1}
    return sorted(u for u in cps if 0 <= u <= end), end


def status_lines(text, upto):
    out = []
    for line in text.splitlines():
        ev = parse_line(line.strip())
        if ev and ev["kind"] == "status" and ev["u"] <= upto:
            out.append(line.strip())
    return out


def check_parity(res, exe, rom, rom_sha1, fresh, exclusions, reference, port):
    slot = res["slot"]
    d = OUT / "runs" / f"{slot:02d}"
    pwork = d / "parity_work"
    shutil.rmtree(pwork, ignore_errors=True)
    pwork.mkdir(parents=True)

    stem, warp, _ = plan(slot)
    sc = reference.Scenario(stem)
    cps, end = checkpoints(res)
    sc.override(end, cps)
    t0 = time.time()

    native_dir, status, log_text = native_parity.run_native(
        exe, sc, pwork, rom, warp=warp, state_log=True, timeout=180
    )
    missing = [u for u in cps if not (native_dir / f"{u:07d}.bin").is_file()]
    if status != 0 or missing:
        return False, f"native parity run failed (exit={status}, missing={missing[:4]})"

    a = status_lines((d / "run.log").read_text(errors="replace"), end - 1)
    b = status_lines(log_text, end - 1)
    if a != b:
        diff = next((x, y) for x, y in zip(a + [""] * len(b), b + [""] * len(a)) if x != y)
        return False, f"not deterministic: survey {diff[0]!r} vs parity {diff[1]!r}"

    source = "cached melonDS 1.1"
    melon_dir = None if fresh else native_parity.cached_melon_dir(reference, sc, cps, rom_sha1, warp=warp)
    if melon_dir is None:
        source = "live melonDS 1.1"
        melon_dir = native_parity.capture_melon_temp(
            reference, sc, pwork, rom, cps, port=port, timeout=180, warp=warp
        )

    for u in cps:
        nat = (native_dir / f"{u:07d}.bin").read_bytes()
        mel = (melon_dir / f"{u:07d}.bin").read_bytes()
        ok, bad = native_parity.compare_checkpoint(reference, sc, u, nat, mel, exclusions, verbose=False)
        if not ok:
            lines = [f"FAIL at checkpoint {u} ({len(bad)} range(s))"]
            for lo, hi in bad[:5]:
                width = min(hi - lo + 1, 8)
                lines.append(
                    f"0x{lo:08X}..0x{hi:08X} ({hi - lo + 1}B): "
                    f"native={reference.read_at(nat, lo, width).hex()} "
                    f"melonDS={reference.read_at(mel, lo, width).hex()}"
                )
            return False, "\n".join(lines)

    shutil.rmtree(pwork, ignore_errors=True)
    return True, f"{source}: {len(cps)} checkpoints (updates {cps[0]}..{cps[-1]}) in {time.time() - t0:.1f}s"


def parse_slots(items):
    out = []
    for it in items or ["0-73"]:
        lo, _, hi = it.partition("-")
        out.extend(range(int(lo), int(hi or lo) + 1))
    bad = [s for s in out if not 0 <= s < 74]
    if bad:
        sys.exit(f"level slots are 0..73 (got {bad})")
    return sorted(set(out))


def write_report(results):
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "report.json").write_text(json.dumps(results, indent=1) + "\n")
    rows = [
        "| slot | name | kind | result | warp at | level at | intro | control at | parity | frame |",
        "|---|---|---|---|---|---|---|---|---|---|",
    ]
    for r in results:
        left_note = ""
        if r.get("left"):
            left_note = f" -> slot {r['left'][2]}" if r["left"][1] == 4 else f" -> state 0x{r['left'][1]:x}"
        rows.append(
            f"| {r['slot']} | {r['name']} | {r['kind']} | {r['result']}{left_note} | "
            f"{r['warped'] if r['warped'] is not None else '-'} | "
            f"{r['loaded'] if r['loaded'] is not None else '-'} | "
            f"{'yes' if r['intro'] else 'no'} | "
            f"{r['control'] if r['control'] is not None else '-'} | "
            f"{r.get('parity', '-')} | {r.get('png', '-')} |"
        )
    (OUT / "report.md").write_text("\n".join(rows) + "\n")


def main(argv=None):
    global OUT
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("slots", nargs="*", help="slots or ranges (default 0-73)")
    ap.add_argument("--no-parity", action="store_true", help="survey only")
    ap.add_argument("--fresh", action="store_true", help="ignore cached refs and run live melonDS into temp")
    ap.add_argument("--jobs", "-j", type=int, default=1, help=f"slots in parallel (1..{MAX_JOBS})")
    ap.add_argument("--native", type=Path, default=ROOT / "build" / "lsw2-native-headless")
    ap.add_argument("--output", type=Path, default=OUT, help="directory for run files and reports")
    ap.add_argument("--melon-port", type=int, default=3340)
    a = ap.parse_args(argv)
    OUT = a.output.resolve()
    if not 1 <= a.jobs <= MAX_JOBS:
        sys.exit(f"--jobs must be 1..{MAX_JOBS}")
    if not os.environ.get("LSW2_ROM"):
        sys.exit("set LSW2_ROM to the USA (AL7E) ROM")
    exe = a.native.resolve()
    if not exe.is_file():
        sys.exit(f"missing native binary: {exe}")

    slots = parse_slots(a.slots)
    reference = native_parity.load_reference()
    rom, config = reference.build_mod.rom_path(os.environ["LSW2_ROM"])
    reference.build_mod.check_rom(rom, config)
    rom_sha1 = config.get("rom_sha1") or native_parity.file_sha1(rom)
    exclusions = reference.load_exclusions()

    OUT.mkdir(parents=True, exist_ok=True)
    prev = {}
    if (OUT / "report.json").exists():
        prev = {r["slot"]: r for r in json.loads((OUT / "report.json").read_text())}

    say(f"levels: {len(slots)} slot(s), parity={'off' if a.no_parity else 'on'}, jobs={a.jobs}")
    t_all = time.time()

    def one(s):
        lines = []
        res = survey(s, OUT / "runs" / f"{s:02d}", exe, rom, reference)
        line = f"{s:2d} {res['name']:<28} {res['kind']:<8} {res['result']:<10}"
        extra = []
        if res["warped"] is not None:
            extra.append(f"warp {res['warped']}")
        if res["control"] is not None:
            extra.append(f"control {res['control']}{' after intro' if res['intro'] else ''}")
        if res.get("left"):
            extra.append(f"then base {res['left'][1]:x} slot {res['left'][2]} at {res['left'][0]}")
        if res["result"] in ("crashed", "hung", "no-control", "not-loaded") and res.get("last_status"):
            extra.append(f"last {res['last_status']}")
        extra.append(f"{res['seconds']:.0f}s")
        lines.append(line + " " + ", ".join(extra))
        if res["result"] == "crashed":
            for t in res.get("tail", [])[-5:]:
                lines.append("      | " + t)
        if not a.no_parity and res["loaded"] is not None and res["result"] not in ("hung", "crashed"):
            try:
                ok, text = check_parity(res, exe, rom, rom_sha1, a.fresh, exclusions, reference, a.melon_port)
            except (RuntimeError, OSError, subprocess.SubprocessError) as exc:
                ok, text = False, f"parity error: {exc}"
            res["parity"] = "PASS" if ok else "FAIL"
            res["parity_text"] = text
            lines.append(f"   parity {res['parity']}  {text.splitlines()[0]}")
            if not ok:
                for t in text.splitlines()[1:6]:
                    lines.append("      " + t)
        return res, lines

    def finish(s, res, lines):
        with OUT_LOCK:
            for t in lines:
                say(t)
            prev[s] = res
            write_report([prev[k] for k in sorted(prev)])

    if a.jobs == 1:
        for s in slots:
            finish(s, *one(s))
    else:
        with concurrent.futures.ThreadPoolExecutor(a.jobs) as ex:
            futs = {ex.submit(one, s): s for s in slots}
            for f in concurrent.futures.as_completed(futs):
                finish(futs[f], *f.result())

    results = [prev[k] for k in sorted(prev) if k in slots]
    counts = {}
    for r in results:
        counts[r["result"]] = counts.get(r["result"], 0) + 1
    say("")
    say("results: " + ", ".join(f"{k} {v}" for k, v in sorted(counts.items())) + f"; total {time.time() - t_all:.0f}s")
    if not a.no_parity:
        pf = [r["slot"] for r in results if r.get("parity") == "FAIL"]
        say(f"parity: {sum(1 for r in results if r.get('parity') == 'PASS')} PASS, {len(pf)} FAIL"
            + (f" (slots {pf})" if pf else ""))
    story_bad = [r["slot"] for r in results if EXPECT[r["kind"]] and r["result"] != EXPECT[r["kind"]]]
    story_bad += [r["slot"] for r in results if not EXPECT[r["kind"]] and r["result"] in ("hung", "crashed")]
    say(f"report: {OUT / 'report.md'}, {OUT / 'report.json'}")
    ok = not story_bad and not any(r.get("parity") == "FAIL" for r in results)
    say("levels PASSED" if ok else f"levels FAILED (slots not as expected for their kind: {story_bad})")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
