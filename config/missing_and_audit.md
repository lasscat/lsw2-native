# Missing Sources & Audit List

Generated from `lsw2-cpp` (`d810d585`). Total ARM9 game functions: **3691** (`806,440` B); SDK functions routed to HLE: **1072**.

## Coverage by Source Tier
- `head` (matched in `lsw2-cpp/src/auto/`): **3593** fns (`704,972` B)
- `branch` (matched on `origin/main` or `fork/exc/*`): **18** fns (`24,440` B)
- `job` (C/C++ in `worker-records/jobs/`): **60** fns (`75,740` B)
- `missing` (needs M2 rewrite or HLE SWI): **20** fns (`1,288` B)

## Missing C Source (M2 / HLE)
| Addr | Size | Name | Action |
|---|---:|---|---|
| `0x01ff8000` | 1192 B | `func_01ff8000` | ITCM hand-written ARM asm -> M2 C rewrite |
| `0x02001070` | 20 B | `func_02001070` | tiny stub -> M2 C rewrite |
| `0x0200036e` | 6 B | `VBlankIntrWait` | BIOS SWI stub -> implement in src/hle/ |
| `0x020006a2` | 6 B | `Mod` | BIOS SWI stub -> implement in src/hle/ |
| `0x02000080` | 4 B | `LZ77UnCompReadByCallbackWrite16bit` | BIOS SWI stub -> implement in src/hle/ |
| `0x020000f8` | 4 B | `LZ77UnCompReadNormalWrite8bit` | BIOS SWI stub -> implement in src/hle/ |
| `0x02000168` | 4 B | `Sqrt` | BIOS SWI stub -> implement in src/hle/ |
| `0x020001ba` | 4 B | `SoftReset` | BIOS SWI stub -> implement in src/hle/ |
| `0x0200023a` | 4 B | `RLUnCompReadByCallbackWrite16bit` | BIOS SWI stub -> implement in src/hle/ |
| `0x020002a6` | 4 B | `Halt` | BIOS SWI stub -> implement in src/hle/ |
| `0x020002fe` | 4 B | `IsDebugger` | BIOS SWI stub -> implement in src/hle/ |
| `0x020003e6` | 4 B | `CpuFastSet` | BIOS SWI stub -> implement in src/hle/ |
| `0x02000444` | 4 B | `IntrWait` | BIOS SWI stub -> implement in src/hle/ |
| `0x020004aa` | 4 B | `GetCRC16` | BIOS SWI stub -> implement in src/hle/ |
| `0x0200050a` | 4 B | `Div` | BIOS SWI stub -> implement in src/hle/ |
| `0x02000570` | 4 B | `BitUnPack` | BIOS SWI stub -> implement in src/hle/ |
| `0x020005d4` | 4 B | `CpuSet` | BIOS SWI stub -> implement in src/hle/ |
| `0x02000646` | 4 B | `HuffUnCompReadByCallback` | BIOS SWI stub -> implement in src/hle/ |
| `0x0200071e` | 4 B | `WaitByLoop` | BIOS SWI stub -> implement in src/hle/ |
| `0x02000798` | 4 B | `RLUnCompReadNormalWrite8bit` | BIOS SWI stub -> implement in src/hle/ |

## Branch-Matched Functions (`branch` tier)
| Addr | Size | Name | Ref |
|---|---:|---|---|
| `0x020a6f80` | 4756 B | `func_020a6f80` | `fork/exc/steering-20261124:src/auto/func_020a6f80.c` |
| `0x020a5d88` | 3216 B | `func_020a5d88` | `origin/main:src/auto/func_020a5d88.c` |
| `0x0202b4ec` | 2164 B | `func_0202b4ec` | `fork/exc/steering-20261124:src/auto/func_0202b4ec.cpp` |
| `0x0200a6c4` | 1688 B | `func_0200a6c4` | `fork/exc/steering-20261124:src/auto/func_0200a6c4.c` |
| `0x01ff9188` | 1596 B | `func_01ff9188` | `fork/exc/steering-20261124:src/auto/func_01ff9188.c` |
| `0x02011974` | 1520 B | `func_02011974` | `origin/main:src/auto/func_02011974.cpp` |
| `0x0204e66c` | 1448 B | `func_0204e66c` | `fork/exc/steering-20261202:src/auto/func_0204e66c.c` |
| `0x0206c8e8` | 1236 B | `func_0206c8e8` | `fork/exc/steering-20261124:src/auto/func_0206c8e8.c` |
| `0x02048294` | 1204 B | `func_02048294` | `fork/exc/steering-20261124:src/auto/func_02048294.c` |
| `0x0204ec14` | 1024 B | `func_0204ec14` | `origin/main:src/auto/func_0204ec14.c` |
| `0x0203b0a8` | 968 B | `func_0203b0a8` | `fork/exc/steering-20261202:src/auto/func_0203b0a8.cpp` |
| `0x02049cf4` | 824 B | `func_02049cf4` | `fork/exc/steering-20261124:src/auto/func_02049cf4.c` |
| `0x02023c80` | 504 B | `func_02023c80` | `origin/main:src/auto/func_02023c80.cpp` |
| `0x02033b30` | 500 B | `func_02033b30` | `origin/main:src/auto/func_02033b30.cpp` |
| `0x01ffa520` | 472 B | `func_01ffa520` | `origin/main:src/auto/func_01ffa520.c` |
| `0x02089c88` | 472 B | `func_02089c88` | `fork/exc/steering-20261124:src/auto/func_02089c88.c` |
| `0x020bf838` | 440 B | `func_020bf838` | `fork/exc/steering-20261124:src/auto/func_020bf838.cpp` |
| `0x0209ecc0` | 408 B | `func_0209ecc0` | `origin/main:src/auto/func_0209ecc0.c` |

## Job-Directory Functions (`job` tier, sorted by size)
| Addr | Size | Name | Best Score / Shape | Notes |
|---|---:|---|---|---|
| `0x0203c17c` | 15548 B | `func_0203c17c` | 0 / s0 | from func-0203c17c-iceman30retry-20261027 (candidate-match) |
| `0x0204045c` | 6184 B | `func_0204045c` | 0 / s0 | from func-0204045c-iceman30retry-20261027 (candidate-match) |
| `0x02043448` | 5700 B | `func_02043448` | 0 / s0 | from func-02043448-iceman30retry-20261027 (candidate-match) |
| `0x02038c64` | 4588 B | `func_02038c64` | 0 / s0 | from func-02038c64-iceman30retry-20261027 (candidate-match) |
| `0x02042008` | 2972 B | `func_02042008` | 0 / s0 | from func-02042008-20261116b-cpp (candidate-match) |
| `0x020a2530` | 1900 B | `func_020a2530` | 1 / s0 | from func-020a2530-20261130h |
| `0x0209d150` | 1776 B | `func_0209d150` | 0 / s0 | from func-0209d150-20261110a (candidate-match) |
| `0x0201dc58` | 1636 B | `func_0201dc58` | 0 / s0 | from func-0201dc58-20261113e-opus (candidate-match) |
| `0x02031214` | 1528 B | `func_02031214` | 49 / s23 | from func-02031214-20261116b |
| `0x02045cf0` | 1480 B | `func_02045cf0` | 33 / s1 | from func-02045cf0-20261115a-opus |
| `0x020265e4` | 1380 B | `func_020265e4` | 0 / s0 | from func-020265e4-iceman20c-20261027 (candidate-match) |
| `0x02030038` | 1288 B | `func_02030038` | 0 / s0 | from func-02030038-20261113g-cpp (candidate-match) |
| `0x0200b328` | 1228 B | `func_0200b328` | 0 / s0 | from func-0200b328-iceman30retry-20261027 (candidate-match) |
| `0x01ff97c4` | 1220 B | `func_01ff97c4` | 0 / s0 | from func-01ff97c4-20261103d-opus (candidate-match) |
| `0x0208f14c` | 1216 B | `func_0208f14c` | 1 / sNone | from func-0208f14c-20261031a-cpp |
| `0x02031fb8` | 1200 B | `func_02031fb8` | 0 / s0 | from func-02031fb8-20261116d-cpp (candidate-match) |
| `0x02035274` | 1196 B | `func_02035274` | 0 / s0 | from func-02035274-20261114c-cpp (candidate-match) |
| `0x02049854` | 1184 B | `func_02049854` | 2 / s0 | from func-02049854-20261114b-opus |
| `0x020166c8` | 1180 B | `func_020166c8` | 0 / s0 | from func-020166c8-iceman30retry-20261027 (candidate-match) |
| `0x02030d88` | 1164 B | `func_02030d88` | 0 / s0 | from func-02030d88-iceman30r2-20261027 (candidate-match) |
| `0x02048ac8` | 1148 B | `func_02048ac8` | 0 / s0 | from func-02048ac8-iceman20c-20261027 (candidate-match) |
| `0x0203095c` | 1068 B | `func_0203095c` | 0 / s0 | from func-0203095c-iceman30retry-20261027 (candidate-match) |
| `0x0202118c` | 1044 B | `func_0202118c` | 0 / s0 | from func-0202118c-20261105b-opus-cpp (candidate-match) |
| `0x020465ec` | 932 B | `func_020465ec` | 11 / s1 | from func-020465ec-20261114d-cpp |
| `0x0208dd40` | 908 B | `func_0208dd40` | 5 / s0 | from func-0208dd40-20261114d-cpp |
| `0x02045990` | 864 B | `func_02045990` | 0 / s0 | from func-02045990-20261113h-opus (candidate-match) |
| `0x020a16ac` | 864 B | `func_020a16ac` | 0 / s0 | from func-020a16ac-20261113i-opus (candidate-match) |
| `0x02095548` | 780 B | `func_02095548` | 0 / s0 | from func-02095548-20261102d-cpp (candidate-match) |
| `0x02069f00` | 756 B | `func_02069f00` | 1 / sNone | from func-02069f00-20261102k-xh |
| `0x02030670` | 748 B | `func_02030670` | 0 / s0 | from func-02030670-20261114b-opus (candidate-match) |
| `0x020bfc4c` | 748 B | `func_020bfc4c` | 0 / s0 | from func-020bfc4c-20261114a-opus (candidate-match) |
| `0x0200a3fc` | 712 B | `func_0200a3fc` | 0 / s0 | from func-0200a3fc-20261115a-opus (candidate-match) |
| `0x0200d214` | 692 B | `func_0200d214` | 0 / s0 | from func-0200d214-20261116c-cpp (candidate-match) |
| `0x02047d8c` | 684 B | `func_02047d8c` | 0 / s0 | from func-02047d8c-20261110b-cpp (candidate-match) |
| `0x02074490` | 628 B | `func_02074490` | 1 / s1 | from func-02074490-20261116d |
| `0x0200d6f4` | 608 B | `func_0200d6f4` | 0 / s0 | from func-0200d6f4-20261115e-opus (candidate-match) |
| `0x020bf9f0` | 604 B | `func_020bf9f0` | 0 / s0 | from func-020bf9f0-20261113e-opus (candidate-match) |
| `0x020190b4` | 548 B | `func_020190b4` | 11 / sNone | from func-020190b4-20261101h-cpp |
| `0x02054e78` | 548 B | `func_02054e78` | 14 / s4 | from func-02054e78-20261124b |
| `0x020a0c9c` | 532 B | `func_020a0c9c` | 23 / s1 | from func-020a0c9c-20261113f-opus |
| `0x02012458` | 504 B | `func_02012458` | 3 / s0 | from func-02012458-20261202e |
| `0x0204f7dc` | 480 B | `func_0204f7dc` | 38 / s15 | from func-0204f7dc-20261116c |
| `0x0207a590` | 436 B | `func_0207a590` | 0 / s0 | from func-0207a590-20261116c (candidate-match) |
| `0x0203bad0` | 360 B | `func_0203bad0` | 0 / s0 | from func-0203bad0-20261114d-cpp (candidate-match) |
| `0x0206a96c` | 360 B | `func_0206a96c` | 0 / s0 | from func-0206a96c-20261115e-opus (candidate-match) |
| `0x01ffd324` | 356 B | `func_01ffd324` | 81 / sNone | from func-01ffd324-20261030a-opus |
| `0x0204d904` | 348 B | `func_0204d904` | 8 / s0 | from func-0204d904-20261116c-cpp |
| `0x020a1a0c` | 344 B | `func_020a1a0c` | 0 / s0 | from func-020a1a0c-20261113d-opus (candidate-match) |
| `0x02067dd8` | 304 B | `func_02067dd8` | 4 / s2 | from func-02067dd8-20261116b |
| `0x0206ff64` | 268 B | `func_0206ff64` | 0 / s0 | from func-0206ff64-20261031e-xh (candidate-match) |
| `0x0202ff38` | 256 B | `func_0202ff38` | 8 / s3 | from func-0202ff38-20261112d-opus |
| `0x01ffc45c` | 216 B | `NNS_G3dGeBufferOP_N` | 0 / s0 | from func-01ffc45c-20261030c-opus (candidate-match) |
| `0x01ff9c88` | 196 B | `func_01ff9c88` | 0 / s0 | from func-01ff9c88-20261129a (candidate-match) |
| `0x02029488` | 152 B | `func_02029488` | 0 / s0 | from func-02029488-20261101f-cpp (candidate-match) |
| `0x01ffd2c8` | 92 B | `func_01ffd2c8` | 26 / sNone | from func-01ffd2c8-20261030a-opus |
| `0x02000e0c` | 20 B | `func_02000e0c` | 4 / sNone | from func-02000e0c-20261108d |
| `0x02069da8` | 16 B | `func_02069da8` | 3 / sNone | from func-02069da8-20261108d |
| `0x0207c438` | 16 B | `func_0207c438` | ? | from func-0207c438-20261108d |
| `0x02084bf4` | 16 B | `func_02084bf4` | 3 / sNone | from func-02084bf4-20261108d |
| `0x0208f0b8` | 16 B | `func_0208f0b8` | 3 / sNone | from func-0208f0b8-20261108d |
