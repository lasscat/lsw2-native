# Status — `lsw2-native`

Updated: 2026-12-02

## Milestones

- **M0 ✅ Source Inventory & Manifest**:
  - `tools/harvest_inventory.py` scanned `../lsw2-cpp` (`HEAD = d810d585`) and `../lsw2-repair-checkpoint/worker-records/jobs/`.
  - **3,691** ARM9 game functions (`< 0x020c0000` + ITCM, `806,440 B`, `0` overlays):
    - `3,593` (`704,972 B`) matched on `HEAD`
    - `18` (`24,440 B`) matched on `origin/main` or `fork/exc/*`
    - `60` (`75,740 B`) unmatched in `worker-records/jobs/`
    - `20` (`1,288 B`) missing C source (`18` BIOS SWIs, `1` 20 B stub `func_02001070`, `1` 1,192 B ITCM asm `func_01ff8000`)
    - Game breakdown: `369` `.cpp`, `235` MMIO (`0x0400xxxx`), `1,892` `M2C_FIELD` (`1,072` SDK functions routed to HLE)
  - Generated [`config/source_manifest.json`](config/source_manifest.json) and [`config/missing_and_audit.md`](config/missing_and_audit.md).
- **M1 ⬜ Core Runtime Spec & 20-Function Canary Spike** — **NEXT UP** (use **Prompt 0** in [`PROMPTS.md`](PROMPTS.md))
- **M2 ⬜ Rewrite Missing ITCM Asm & Audit Outliers**
- **M3 ⬜ Bulk Game Code Plumbing (Waves A–E)**
- **M4 ⬜ Native HLE, Data Arena Loader & Platform Wiring**
- **M5 ⬜ Full-Game Boot & 100% Logic Parity**
- **M6 ⬜ Desktop Polish & Multi-Platform**
- **M7 ⬜ Native Enhancements (60 FPS, Widescreen, GPU 3D)**
- **M8 ⬜ Optional Phase 2 Struct/Symbol Cleanup**
