# M4 Handoff & Options — `lsw2-native`

Created: 2026-12-05
Pre-M4 Baseline Commit: `4058a1e` (follows M3 Architect Closeout `6436c9f` / `b721f9c`)

---

## 1. Verified Pre-M4 Baseline

After completing M3 (`3,668 / 3,668` unit-green) and the pre-M4 hygiene pass (`48` files fixed in `4058a1e`):

- **`check_unit.py --all --quiet`**: `3,668 / 3,668` PASS (`0` failed, `0` regressions).
- **Clean full CMake rebuild** (`cmake --build build --clean-first --target lsw2runtime lsw2game lsw2_canary_tests lsw2_m2_tests lsw2_boot_contract_tests lsw2_sbc_fifo_tests -j`): **exit `0`**, **`0` warnings**, **`0` errors**.
- **Archive integrity** (`nm -g build/liblsw2game.a`): `3,668` defined globals, `0` duplicates, `0` bare `extern data_*` / `pivotUtil_` externals.
- **CTest (`ctest --test-dir build --output-on-failure`)**: **4/4 PASS** (`canary_tests`, `m2_tests`, `boot_contract_tests`, `sbc_fifo_tests`).
- **Link gap (`liblsw2game.a` − `liblsw2runtime.a`)**: **`286` unresolved symbols** (listed in full in Section 5) plus the **`40` game C++ static constructors** tracked in [`STATUS.md`](STATUS.md).

---

## 2. Hard Boundaries (Always Enforce — See [`AGENTS.md`](AGENTS.md))

1. **Read-only on sibling repos**: NEVER edit, create, or delete files inside:
   - `../lsw2-cpp` (`d810d585`)
   - `../lsw2port`
   - `../lsw2-repair-checkpoint`
   Read from them only to verify ARM behavior, symbol tables, or adapt HLE/platform code cleanly into `lsw2-native`.
2. **No ROMs or ROM-derived binaries in Git**: Never commit `.nds`, lifted C, raw dumps, or save files.
3. **100% pure native C11**: Never introduce ARM-to-C lifted functions (`arm2c`) into `lsw2-native` targets.
4. **Never invent or alter game logic**: Verify ambiguous HLE/SDK signatures and state layout against `../lsw2-cpp/extract/usa/arm9/arm9.bin` (`--adjust-vma=0x02000000`) / `itcm.bin` (`--adjust-vma=0x01ff8000`) and `../lsw2-cpp/config/usa/arm9/symbols.txt`.

---

## 3. Ordered M4 Work Slices (See [`ROADMAP.md`](ROADMAP.md))

### M4.1 ✅ — Function Dispatch Table, 40 Static Constructors & Core Runtime Helpers (Completed)
1. **Function dispatch table (`src/hle/ds_fn_table.c`, `include/ds_fn_table.h`, `tools/gen_fn_table.py`)**:
   - Generated `lsw2fntable` mapping all **3,668** compiled game functions (`61` ITCM + `3,607` ARM9) to their native C11 function pointers.
2. **40 static constructors (`src/hle/ds_ctors.c`, `lsw2ctors`)**:
   - Converted `__sinit_020e4c60`..`__sinit_020e5b4c` + `5` `0x020c08xx/09xx` helpers + `func_020e4858` and verified Checkpoint B1 execution (`21` `__global_destructor_chain` nodes) in [`tests/m4_1_tests.c`](tests/m4_1_tests.c).
3. **`ds_*`, CRT/soft-math & FX/MI helpers (`src/hle/ds_libc.c`, `src/hle/ds_fx.c`, `src/hle/ds_mi.c`)**:
   - Implemented all `8` `ds_*` helpers, `4` ARM soft-math helpers (`_dflt`, `_dmul`, `_ll_udiv`, `_s32_div_f`), `5` C++ array/dtor helpers, `3` tiny SDK helpers, `MIi_CpuClearFast`, `MTX_Identity44_`, `FX_Div`, `FX_DivAsync`, `FX_Sqrt`, `func_020c930c`, and `func_020c93c8`.
   - Reduced link gap from `286` to **`260`** (`255` non-libc HLE + `5` libc/fortify symbols); `ctest` **5/5 PASS**.

### M4.2 ✅ — Runtime ROM / Data Arena Loader & NitroFS (`FS_*` / `CARD_*`) (Completed)
1. **Runtime `.nds` ROM & Arena Loader (`include/ds_rom.h`, `src/hle/ds_rom.c`)**:
   - Implemented `ds_rom_load_file` / `ds_rom_load_memory` / `ds_rom_chip_id` / `ds_rom_stage_arena` loading ARM9/ARM7 images, `0x027FFE00` header copy, `0x027FF800`/`0x027FFC00` boot area, `0x027FFC80` user settings (with CRC-16), `0x027FFFB0` spinlock masks, and `POSTFLG=1` into `g_ds_mem`.
2. **Cartridge, Backup & NitroFS HLE (`src/hle/ds_fs.c`, `src/hle/ds_card.c`)**:
   - Implemented `FS_Init`, `FS_OpenFile`, `FS_SeekFile`, `FS_TryLoadTable`, `func_020d2898`, `func_020d2bc0`, `func_020d2cbc` against loaded ROM FNT/FAT.
   - Implemented `CARD_IdentifyBackup`, `CARD_IsAvailable`, `CARD_LockBackup`, `CARD_UnlockBackup`, `CARD_SetPulledOutCallback`, `CARDi_ReadRomID`, `CARDi_RequestStreamCommand`, `MIi_LockCard`, `MIi_UnlockCard`, `func_020ccec8`, `func_020ccf20` with `saves/` persistence.
   - Verified in [`tests/m4_2_tests.c`](tests/m4_2_tests.c) (including real USA `AL7E` ROM boot through BLZ decompression + autoload + 40 ctors to Checkpoint B1 + real `rom.bin` & `../Sound/SoundData.rom` NitroFS reads); link gap reduced `260 -> 242` (`237` non-libc HLE + `5` libc/fortify); `ctest` **6/6 PASS**.

### M4.3 ✅ — NitroSDK (`>= 0x020C0000`), NitroSystem & BIOS SWI HLE (`src/hle/`)
Close the remaining SDK/HLE gaps cleanly by subsystem (checking `../lsw2port` and `../lsw2-cpp` read-only for exact ABI & state expectations):
- **M4.3a ✅ Core OS, MI/DMA/Huffman, FX/MTX/VEC, ExpHeap (`NNS_Fnd*`) & MSL/CRT (`67` symbols + `2` callbacks)**:
  - Implemented [`include/ds_os.h`](include/ds_os.h) + [`src/hle/ds_os.c`](src/hle/ds_os.c) (`OS_*` `16` + `func_020cdf48`/`cdf5c`/`ce878`, `DC_*` `3`, `CP_*` `2`, `RTC_*` `4` + `func_020d4480`, `PM_ForceToPowerOff` + `func_020d403c`), [`src/hle/ds_mi.c`](src/hle/ds_mi.c) (`+14` incl. Huffman `func_020cf544`/`020cf708`), [`src/hle/ds_fx.c`](src/hle/ds_fx.c) (`+10`), [`src/hle/ds_heap.c`](src/hle/ds_heap.c) (`7` `NNS_Fnd*` + `2` callbacks), and [`src/hle/ds_libc.c`](src/hle/ds_libc.c) (`+5` MSL/sort).
  - Verified in [`tests/m4_3a_tests.c`](tests/m4_3a_tests.c) (`229` assertions incl. real USA `AL7E` ROM); removed temporary `NNS_FndFreeToExpHeap` test mocks; link gap reduced `242 -> 175` (`170` non-libc HLE + `5` libc/fortify); `ctest` **7/7 PASS**.
- **M4.3b ✅ Graphics (`GX_*`/`G3*`, `41` + `9` unnamed), NitroSystem G3D/GFD (`29` + `20` unnamed) & `0x020c09xx/0fxx` Engine Helpers (`5`)** (`104` symbols + `15` callbacks):
  - Implemented [`include/ds_gx.h`](include/ds_gx.h) + [`src/hle/ds_gx.c`](src/hle/ds_gx.c) (`50` symbols), [`src/hle/ds_g3d.c`](src/hle/ds_g3d.c) (`49` symbols + `15` callbacks), [`src/hle/ds_engine_sdk.c`](src/hle/ds_engine_sdk.c) (`5` symbols), MMIO-safe 32-bit helpers in [`src/hle/ds_mi.c`](src/hle/ds_mi.c), and `ds_fn_table_register_runtime()` entries in [`src/hle/ds_libc.c`](src/hle/ds_libc.c).
  - Verified in [`tests/m4_3b_tests.c`](tests/m4_3b_tests.c) (`164` synthetic assertions, `174` with real USA `AL7E` ROM); link gap reduced `175 -> 71` (`66` non-libc HLE + `5` libc/fortify); `ctest` **8/8 PASS**.
- **M4.3c ✅ Sound (19), Touch Panel (10) & Offline Wireless/Multiboot (37)**
  - [Sound HLE](src/hle/ds_snd.c) preserves the SDK command list and reply lifecycle, including tag completion when the ARM9 collects replies. Use [`ds_snd_state()`, `ds_snd_advance()`, and `ds_snd_finish_channel()`](include/ds_snd.h) from the emulation thread for PCM state, alarm ticks, and one-shot completion.
  - [Touch HLE](src/hle/ds_tp.c) implements calibration from `0x027FFC80` and maps the four unnamed functions to calibration setup, latest sample index, calibrated conversion, and error flags. Feed 12-bit ADC values via [`ds_tp_set_raw()`](include/ds_tp.h) and call `ds_tp_scanline()` as scanlines advance.
  - [Wireless and multiboot HLE](src/hle/ds_net.c) pumps callbacks from OS spin waits, halt, and VBlank, with a bounded poll so a scan callback can schedule another scan. Offline scans yield no peers, connections fail deterministically, and the MB parent can register a staged segment and shut down through its SDK callback.
  - The archive gap fell from **71 to 5 raw** and **66 to 0 non-libc HLE**. The remaining archive references are `__stack_chk_fail`, `__stack_chk_guard`, `__strcpy_chk`, `memcpy`, and `memset`. The runtime has **0** references to game or constructor archive definitions.
  - The [M4.3c suite](tests/m4_3c_tests.c) links the full dispatch tables and passes 212 synthetic assertions and 244 with the USA ROM. Clean rebuild had **0 warnings and 0 errors**, CTest passed **9/9**, the unit gate passed **3,668/3,668**, and M4.2, M4.3a, M4.3b, and M4.3c all passed with the USA ROM.
  - **BLOCKED for game-path parity.** [`func_020afd7c`](src/game/func_020afd7c.c) tests the channel argument after calling `MB_StartParentFromIdle`. ARM9 `0x020AFD98` tests the SDK return in r0. The HLE exposes the verified return type. Correcting the game caller requires a separate game-source change.

### M4.4 — Platform Wiring & Full-Game Link Gate

- [`src/platform/`](src/platform/) adapts the reference software PPU, GX rasterizer, and DS timing. Both targets use the same runtime clock, DMA, IRQ, PCM/ADPCM mixer, sound alarm and one-shot handling, and touch scanline sampling. SDL3 presents the two screens and queues stereo audio. Headless provides key scripts and optional BMP output.
- Both [CMake targets](CMakeLists.txt) load and stage the supplied ROM, register the complete runtime, game, and constructor dispatch tables, and enter `ds_boot_run`. The clean build linked both executables with **0 unresolved symbols, 0 compiler warnings, and 0 ARM-lifted functions**. Each includes all **3,668** game definitions and **40** static constructors. Headless has no SDL3 dependency.
- Both executables reached Checkpoint B1 with the USA ROM, using SDL dummy drivers for the desktop smoke. CTest passed **10/10**, including the [platform bridge test](tests/m4_4_tests.c), and the per-function gate passed **3,668/3,668**.
- **BLOCKED for startup parity.** A normal headless launch enters `ds_main` and faults in [`func_02086458`](src/game/func_02086458.c) via `func_0208580c`. The first table load dereferences a DS address as a host pointer. The crash report records `0x020EEF44`. The function needs an arena conversion in M5.

---

## 4. Next Session

M5 starts with the `func_02086458` startup fault. Carry forward the M4.3c multiboot caller issue in `func_020afd7c`, which must test the return from `MB_StartParentFromIdle`. The M4.4 executables and headless backend are available for parity work.

---

## 5. Complete Categorized Unresolved Symbol Appendix (`286` total)

Extracted from `nm -g build/liblsw2game.a` minus `nm -g build/liblsw2runtime.a` at commit `4058a1e` (with Darwin leading `_` stripped):

### 1. Unnamed SDK / High-Address Functions (`76`)
`func_020c099c`, `func_020c0f68`, `func_020c0f98`, `func_020c0fb8`, `func_020c0fd0`, `func_020c292c`, `func_020c293c`, `func_020c2944`, `func_020c2b6c`, `func_020c38f0`, `func_020c3af4`, `func_020c3c34`, `func_020c3c48`, `func_020c3c54`, `func_020c3c60`, `func_020c3d2c`, `func_020c3d38`, `func_020c4070`, `func_020c4234`, `func_020c42dc`, `func_020c4304`, `func_020c5dec`, `func_020c61d4`, `func_020c61e0`, `func_020c6240`, `func_020c62dc`, `func_020c6458`, `func_020c6578`, `func_020c65c8`, `func_020c8228`, `func_020c8244`, `func_020c8260`, `func_020c8bd0`, `func_020c930c`, `func_020c93c8`, `func_020c96f8`, `func_020c96fc`, `func_020c987c`, `func_020c98ec`, `func_020ca040`, `func_020ca218`, `func_020ca724`, `func_020ca738`, `func_020ca87c`, `func_020cb098`, `func_020ccec8`, `func_020ccf20`, `func_020cdf48`, `func_020cdf5c`, `func_020ce878`, `func_020cf528`, `func_020cf544`, `func_020cf708`, `func_020d2898`, `func_020d2bc0`, `func_020d2cbc`, `func_020d33bc`, `func_020d36c0`, `func_020d38bc`, `func_020d39f4`, `func_020d403c`, `func_020d4480`, `func_020d78c0`, `func_020d7d48`, `func_020d89bc`, `func_020d9da4`, `func_020dc470`, `func_020dde64`, `func_020de318`, `func_020de878`, `func_020e0ad4`, `func_020e0db0`, `func_020e4600`, `func_020e46bc`, `func_020e47fc`, `func_020e4858`

### 2. Graphics — `GX_*`, `GXS_*`, `G3_*`, `G3X_*`, `G3i_*`, `GXx_*` (`41`)
`G3X_GetBoxTestResult`, `G3X_GetClipMtx`, `G3X_SetClearColor`, `G3X_SetFog`, `G3_MultMtx43`, `G3_Shininess`, `G3i_LookAt_`, `G3i_OrthoW_`, `GXS_BeginLoadBGExtPltt`, `GXS_BeginLoadOBJExtPltt`, `GXS_EndLoadBGExtPltt`, `GXS_EndLoadOBJExtPltt`, `GXS_LoadBGExtPltt`, `GXS_LoadOBJExtPltt`, `GX_BeginLoadBGExtPltt`, `GX_BeginLoadOBJExtPltt`, `GX_BeginLoadTex`, `GX_BeginLoadTexPltt`, `GX_DispOff`, `GX_EndLoadBGExtPltt`, `GX_EndLoadOBJExtPltt`, `GX_EndLoadTex`, `GX_EndLoadTexPltt`, `GX_GetBankForBG`, `GX_GetBankForSubBG`, `GX_GetSizeOfTex`, `GX_GetSizeOfTexPltt`, `GX_HBlankIntr`, `GX_LoadBGExtPltt`, `GX_LoadOBJExtPltt`, `GX_LoadTex`, `GX_LoadTexPltt`, `GX_SetBankForBG`, `GX_SetBankForBGExtPltt`, `GX_SetBankForLCDC`, `GX_SetBankForOBJ`, `GX_SetBankForSubBG`, `GX_SetBankForSubBGExtPltt`, `GX_SetBankForSubOBJ`, `GX_SetDefaultDMA`, `GXx_SetMasterBrightness_`

### 3. NitroSystem (`NNS_Fnd*`, `NNS_G3d*`, `NNS_Gfd*`) & G3D Helpers (`34`)
- **`NNS_Fnd*` (`5`)**: `NNS_FndAllocFromExpHeapEx`, `NNS_FndCreateExpHeapEx`, `NNS_FndFreeToExpHeap`, `NNS_FndResizeForMBlockExpHeap`, `NNS_FndSetAllocModeForExpHeap`
- **`NNS_G3d*` (`13`)**: `NNS_G3dAllocAnmObj`, `NNS_G3dGeSendDL`, `NNS_G3dGeSetBuffer`, `NNS_G3dGlbGetInvV`, `NNS_G3dGlbMaterialColorDiffAmb`, `NNS_G3dGlbMaterialColorSpecEmi`, `NNS_G3dGlbPolygonAttr`, `NNS_G3dInit`, `NNS_G3dPlttLoad`, `NNS_G3dRenderObjInit`, `NNS_G3dRenderObjRemoveAnmObj`, `NNS_G3dScrPosToWorldLine`, `NNS_G3dTexLoad`
- **`NNS_Gfd*` (`9`)**: `NNS_GfdDefaultFuncAllocPlttVram`, `NNS_GfdDefaultFuncAllocTexVram`, `NNS_GfdDefaultFuncFreePlttVram`, `NNS_GfdDefaultFuncFreeTexVram`, `NNS_GfdDoVramTransfer`, `NNS_GfdInitLnkPlttVramManager`, `NNS_GfdInitLnkTexVramManager`, `NNS_GfdInitVramTransferManager`, `NNS_GfdRegisterNewVramTransferTask`
- **G3D internal helpers (`7`)**: `getMdlRot_`, `getMdlScale_`, `getMdlTrans_`, `getRotDataEx_`, `getScaleDataEx_`, `getScaleData_`, `getTransDataEx_`

### 4. Core OS / Memory / Math / RTC / PM (`50`)
- **`OS_*` (`16`)**: `OS_DisableInterrupts`, `OS_DisableIrqMask`, `OS_EnableInterrupts`, `OS_EnableIrqMask`, `OS_GetOwnerInfo`, `OS_GetTick`, `OS_Halt`, `OS_Init`, `OS_InitAlarm`, `OS_InitTick`, `OS_LoadContext`, `OS_RestoreInterrupts`, `OS_SaveContext`, `OS_SetIrqFunction`, `OS_SpinWait`, `OS_Terminate`
- **`MI_*` / `MIi_*` (`14`)**: `MI_Copy36B`, `MI_Copy64B`, `MI_DmaCopy16`, `MI_DmaCopy32`, `MI_DmaFill16`, `MI_DmaFill16Async`, `MI_HBlankDmaCopy16`, `MI_StopDma`, `MIi_CpuClear16`, `MIi_CpuClear32`, `MIi_CpuClearFast`, `MIi_CpuCopy32`, `MIi_LockCard`, `MIi_UnlockCard`
- **`FX_*` / `MTX_*` / `VEC_*` (`10`)**: `FX_AtanIdx`, `FX_Div`, `FX_DivAsync`, `FX_Sqrt`, `MTX_Concat43`, `MTX_Copy44To43_`, `MTX_Identity33_`, `MTX_Identity44_`, `VEC_CrossProduct`, `VEC_Normalize`
- **`DC_*` / `CP_*` / `RTC_*` / `PM_*` (`10`)**: `DC_FlushRange`, `DC_InvalidateRange`, `DC_StoreRange`, `CP_SaveContext`, `CPi_RestoreContext`, `RTC_GetDateTime`, `RTC_GetDateTimeAsync`, `RTC_GetTime`, `RTC_Init`, `PM_ForceToPowerOff`

### 5. Cartridge / Save / NitroFS — `FS_*`, `CARD_*`, `CARDi_*` (`11`)
`CARD_IdentifyBackup`, `CARD_IsAvailable`, `CARD_LockBackup`, `CARD_SetPulledOutCallback`, `CARD_UnlockBackup`, `CARDi_ReadRomID`, `CARDi_RequestStreamCommand`, `FS_Init`, `FS_OpenFile`, `FS_SeekFile`, `FS_TryLoadTable`

### 6. Audio & Touch Input — `SND_*`, `TP_*` (`25`)
- **`SND_*` (`19`)**: `SND_FlushCommand`, `SND_GetChannelStatus`, `SND_GetCurrentCommandTag`, `SND_Init`, `SND_IsFinishedCommandTag`, `SND_LockChannel`, `SND_RecvCommandReply`, `SND_SetChannelPan`, `SND_SetChannelTimer`, `SND_SetChannelVolume`, `SND_SetMasterVolume`, `SND_SetOutputSelector`, `SND_SetupAlarm`, `SND_SetupCapture`, `SND_SetupChannelPcm`, `SND_StartTimer`, `SND_StopTimer`, `SND_WaitForCommandProc`, `SND_WaitForFreeCommand`
- **`TP_*` (`6`)**: `TP_GetUserInfo`, `TP_Init`, `TP_RequestAutoSamplingStartAsync`, `TP_RequestSamplingAsync`, `TP_WaitBusy`, `TP_WaitRawResult`

### 7. Wireless / Multiboot — `WM_*`, `MB_*` (`32`)
- **`WM_*` (`22`)**: `WM_Disconnect`, `WM_Enable`, `WM_End`, `WM_EndMP`, `WM_EndParent`, `WM_EndScan`, `WM_GetAllowedChannel`, `WM_GetDispersionBeaconPeriod`, `WM_GetDispersionScanPeriod`, `WM_GetLinkLevel`, `WM_GetSharedDataAddress`, `WM_Init`, `WM_MeasureChannel`, `WM_PowerOn`, `WM_Reset`, `WM_SetEntry`, `WM_SetParentParameter`, `WM_StartConnectEx`, `WM_StartDataSharing`, `WM_StartParent`, `WM_StartScan`, `WM_StepDataSharing`
- **`MB_*` (`10`)**: `MB_CommGetChildUser`, `MB_CommIsBootable`, `MB_CommSetParentStateCallback`, `MB_DisconnectChild`, `MB_EndToIdle`, `MB_GetSegmentLength`, `MB_ReadMultiBootParentBssDesc`, `MB_RegisterFile`, `MB_SetParentCommParam`, `MB_StartParentFromIdle`

### 8. Core `ds_*` Runtime Helpers & CRT / Soft-Math (`17`)
- **`ds_*` (`8`)**: `ds_abort`, `ds_memcmp`, `ds_memcpy`, `ds_memset`, `ds_sprintf`, `ds_strcat`, `ds_strchr`, `ds_strcpy`
- **CRT / libc / ARM soft-math (`9`)**: `__stack_chk_fail`, `__stack_chk_guard`, `__strcpy_chk`, `_dflt`, `_dmul`, `_ll_udiv`, `_s32_div_f`, `memcpy`, `memset`
