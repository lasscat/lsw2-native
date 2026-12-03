/* Converted from lsw2-cpp (func_0207e8ac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad[6];
    s16 f6;
    s16 f8;
    u8 pad2[2];} EffEntry;

void func_0207e8ac(ds_ptr arg0) {
    s32 acc;
    u32 i;
    s32 k;
    EffEntry *p;
    u32 v;
    s32 flag;
    void *obj;

    p   = (EffEntry *) DS_ADDR(data_020eff10);
    acc = 1;
    k   = 5;
    for (i = 0; i < 8; i++) {
        flag = 0;
        v    = (DS_ADDR(data_02104d5c))[i + 2];
        if (v < 100) {
            u16 kk = (u16) k;
            k++;
            acc += func_02068e34(acc, p->f6, p->f8, kk, DS_FIELD_R(ds_ptr, arg0, 0x10),
                                 (void *) (DS_ADDR(data_020ef57c) + v * 0x18 + 8), 0);
            obj                         = ((void **) DS_FIELD_R(ds_ptr, arg0, 0x14))[i];
            flag                        = 1;
            DS_FIELD_W(u32, obj, 0x14, (DS_FIELD_R(u32, obj, 0x14) & ~0xF000u) | 0xF000u);
        }
        obj                      = ((void **) DS_FIELD_R(ds_ptr, arg0, 0x14))[i];
        DS_FIELD_W(u32, obj, 8, flag ? (DS_FIELD_R(u32, obj, 8) | 1) : (DS_FIELD_R(u32, obj, 8) & ~1u));
        p++;
    }
}
