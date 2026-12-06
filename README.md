# lsw2-native

A **100% pure native C11/C++17 port** of *LEGO Star Wars II: The Original Trilogy* (Nintendo DS, USA / `AL7E`), built directly from the decompiled game source in `../lsw2-cpp` — **zero ARM-to-C static lifting and zero hybrid fallback** in the final binary.

## Starting Decomp Coverage

From `../lsw2-cpp/build/usa/report.json` (`HEAD = d810d585`):

- **3,691** total ARM9 game functions (`< 0x020c0000` + ITCM, `806,440 B`, **0 overlays**):
  - **3,593** (`704,972 B`, `97.34%` fns / `87.42%` B): byte-matched on `HEAD`
  - **+18** (`24,440 B`): byte-matched on `origin/main` or `fork/exc/*` branches
  - **+60** (`75,740 B`): decompiled C/C++ in `../lsw2-repair-checkpoint/worker-records/jobs/` (mostly logic-complete, blocked only on matching-compiler walls)
  - **20** (`1,288 B`, `0.16%` B): no C source yet (`18` 4–6 B BIOS SWI stubs, `1` 20 B stub `func_02001070`, and `1` `1,192 B` hand-written ARM ITCM decompressor `func_01ff8000`)
- **237,956 / 237,956 B (`100%`)** of data/rodata matched.
- NitroSDK / MSL functions (`>= 0x020c0000`, `1,072` functions) are replaced by native C HLE shims (`src/hle/`), reusing and adapting the melonDS-verified hardware runtime and SDL3/headless backends from `../lsw2port`.

## Quickstart

On macOS, install SDL3 development files and use the same command for each desktop build. It builds the app and headless executable in Release mode, then installs the signed app in `/Applications`. Set `LSW2_BUILD_TYPE=Debug` for a debug build.

```sh
./tools/build-macos.sh
open /Applications/lsw2-native.app
build/lsw2-native-headless /path/to/game.nds --boot-only
```

The app prompts for a USA (`AL7E`) ROM on first launch and remembers the selection. You can also pass a ROM path to `/Applications/lsw2-native.app/Contents/MacOS/lsw2-native` or set `LSW2_ROM`. Pass an optional build directory to `./tools/build-macos.sh` to build from a separate working directory. For direct CMake builds, use `-DLSW2_MACOS_BUNDLE=OFF` for a standalone desktop executable or `-DLSW2_BUILD_SDL=OFF` for headless without SDL3.

For frame-driven runs, `--frames N` stops after N VBlanks. Headless accepts `--keys '0:1025/80/60,2:0'` for button masks and stylus pixels and `--dump DIR` for stacked-screen BMPs in an existing directory. The desktop defaults map the arrow keys to the D-pad, X/Z to A/B, S/A to X/Y, Q/W to L/R, Enter to Start, and Right Shift to Select. Click or touch the bottom screen to use the stylus.

| Key | Desktop action |
|---|---|
| F1 / Command+, | Open Settings |
| F2 / F3 | Cycle the screen layout / scaling mode |
| F4 / F5 | Pause or resume / choose a ROM and restart |
| F6 / F7 / F8 | Toggle mute / decrease volume / increase volume |
| F9 / F10 | Toggle widescreen / cycle 1× through 4× internal 3D resolution |
| F11 / Escape | Toggle fullscreen / close the app |

Edit `config.ini` with the app closed to remap the keyboard, controller buttons, or analog sticks. The app keeps it alongside `AL7E.sav` in `~/Library/Application Support/lsw2-native/` by default. Use `--configdir DIR` to isolate the desktop preferences and default save, or `--savedir DIR` to override just the save location. Headless defaults to in-memory saves.

Set `stick_mode=analog` for 360° movement direction from the selected `stick_x` and `stick_y` axes. Gameplay uses the game's normal movement speed, and menus receive the nearest D-pad direction. The physical D-pad and direction keys take priority. The default `stick_mode=dpad` keeps the original eight-way stick mapping.

### macOS graphics options

Open Settings with F1 or Command+, to change the display, renderer, stick mode, or texture pack. Choose Apply to use and save the changes. The same options are available in `config.ini`. A new profile uses 59.826 Hz guest pacing, software GX, the original screen proportions, and 1× internal resolution.

| Setting | Effect when enabled |
|---|---|
| `present_60=1` | Schedules SDL presents at 60 Hz. The game usually advances once per two DS VBlanks, about 30 updates per second. The same guest frame can appear in multiple presents. The display's refresh rate and the macOS compositor determine when those presents become visible. |
| `widescreen=1` | Widens perspective GX scenes on the top display to approximately 16:9. The original view and HUD stay centered at their original proportions. 2D screens use side bars, and the bottom display keeps its 4:3 touch area. The game still decides which objects to submit, so objects culled before GX may pop in at the sides. |
| `resolution_scale=2` | Renders GX at 2× the internal width and height. Choose 1–4. HUD sprites and 2D backgrounds retain their DS resolution. Choose `scale=linear` or cycle F3 to soften their edges. |
| `gpu_3d=1` | Uses SDL_GPU on Metal for GX rasterization, texture sampling, depth, and blending. The software PPU composes the two displays from the result. A GPU setup or dispatch failure switches to software. Frames with GX edge marking or that exceed the GPU staging budget use software for that frame. |
| `skip_intro=1` | On the next launch, fast-forwards the startup logos and intro and starts presenting at the title screen. The title waits for input as usual. |
| `video_stats=1` | Prints SDL present, rendered VBlank and paced game-update counts and rates, present intervals, and audio rebuffering when the app exits. Metal mode also reports GX lists rendered and software fallbacks. |

Metal uses the same GX geometry and decoded textures as software. Small differences can appear at polygon edges and texel boundaries. Shadow polygons, fog, hardware antialiasing, and clear-image rendering are outside the software reference's coverage. Run the Metal CTest from a logged-in macOS desktop with `LSW2_TEST_METAL_GUI=1`.

### GX texture packs

Set `texture_pack=/path/to/pack` or use a folder name relative to the directory containing `config.ini`. A blank value disables replacements. Files are read on first use and cached for the session. Missing or invalid files use the original decoded GX texture. This applies to 3D textures, including those on either physical screen.

- Set `texture_keys=1` and launch the app executable from a terminal. Each new decoded texture prints `texture <16-hex-digit-key> <width>x<height>`. Name the replacement `<key>.rgba` in the pack folder.
- The key is 64-bit FNV-1a, using the standard offset basis and prime. Hash the original width and height as little-endian unsigned 32-bit integers, then the original decoded pixels as tightly packed RGBA8 bytes in row order. Fully transparent source texels are zeroed by GX decoding.
- Each replacement starts with the eight ASCII bytes `LSW2RGBA`, followed by its width and height as little-endian unsigned 32-bit integers. The rest is exactly `width × height × 4` bytes of straight-alpha RGBA8, ordered from top left with no row padding. Both dimensions must be 1×, 2×, or 4× the original by the same factor, at most 2048 each. Guest wrap and mirror modes still apply. GX alpha-indexed formats support partial alpha. Other formats treat alpha below 128 as transparent.
- The app caches up to 8,192 distinct lookups and 128 MiB of replacement pixels per launch. Entries beyond those limits use the original texture.

## Source Inventory

```sh
cd /Users/solenoid/Documents/lsw2updatefable/lsw2-native

# Regenerate the read-only inventory from ../lsw2-cpp and worker-records
python3 tools/harvest_inventory.py

# Generate disjoint 10-function plumbing batches for a DeepSeek / cheap-agent swarm
python3 tools/make_batches.py --filter cpp --batch-size 10 --wave cpp-lower --dry-run
```

To start building **M1 (Core Runtime & 20-Function Canary Spike)** in a fresh session, open [`PROMPTS.md`](PROMPTS.md) and paste **Prompt 0 (Master Kickoff)** or **Prompt M1**.

## Repository Guide

- [`ARCHITECTURE.md`](ARCHITECTURE.md) — Why 64-bit naive compilation fails and how the **32-bit NDS Virtual Arena** solves it cleanly for a 100% native binary.
- [`ROADMAP.md`](ROADMAP.md) — Milestones `M0`–`M8`, model tiers (Opus/Neon vs DeepSeek/Flash swarm), and exit gates.
- [`AGENTS.md`](AGENTS.md) — Workspace boundaries, hard gates, and model routing rules for every agent runtime.
- [`SWARM.md`](SWARM.md) — How to run cheap/smaller agents (DeepSeek V3/R1, DeepSeek Coder, Flash, Haiku) safely on mechanical plumbing waves.
- [`WORKER_DEEPSEEK.md`](WORKER_DEEPSEEK.md) — 1-page unambiguous plumbing cookbook for swarm workers.
- [`PROMPTS.md`](PROMPTS.md) — Copy-pasteable prompts for every milestone, swarm wave, and triage pass.
- [`STATUS.md`](STATUS.md) — Current milestone state and harvested counts.
- [`include/ds_compat_spec.h`](include/ds_compat_spec.h) — C11 interface specification for M1 to implement.
- [`config/source_manifest.json`](config/source_manifest.json) & [`config/missing_and_audit.md`](config/missing_and_audit.md) — Per-function source map and audit list.
