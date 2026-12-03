/* Converted from lsw2-cpp (func_02030d88) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct { s32 x,y,z; } Vec3;

void func_02030d88(ds_ptr arg0) {
    void *sp0 = *(void **)((char *)arg0 + 4);
    void *r4_c0 = *(void **)((char *)sp0 + 0xC0);
    u32 idxv = (*(u8 *)((char *)sp0 + 0x6bb)) * 0xC;
    u8 r1b = DS_ADDR(data_020fec70)[idxv];
    s32 r3v = (s32)r1b << 12;
    s32 r4v = *(s32 *)((char *)r4_c0 + 4);
    s64 tmp = ((s64)r3v * (s64)r4v) + 0x800;
    s32 r6 = (s32)(((u32)(tmp >> 12)) | ((u32)(tmp >> 32) << 20));
    if (func_020917b4(arg0) == 0x47 || func_020917b4(arg0) == 0x48) {
        if (r6 < 0xA000) r6 = 0xA000;
    }
    void *r0_05c = *(void **)((char *)arg0 + 4);
    void *r4_064_obj = *(void **)((char *)r0_05c + 0x20);
    s32 sp90[13];
    sp90[0] = (s32)DS_GLOBAL(s32, data_020fcd18);
    sp90[1] = *(s32 *)((char *)r4_064_obj + 4);
    sp90[2] = *(s32 *)((char *)r4_064_obj + 8);
    sp90[3] = *(s32 *)((char *)r4_064_obj + 0xC);
    sp90[4] = 0; sp90[5] = 0; sp90[6] = 0; sp90[7] = 0; sp90[8] = 0;
}
