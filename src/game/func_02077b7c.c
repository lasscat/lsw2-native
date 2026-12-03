/* Converted from lsw2-cpp (func_02077b7c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad0[8];
    u32 f8;
    u8 padc[8];
    struct {
        u32 low : 12;
        u32 nib : 4;
        u32 high : 16;
    } f14;
} Obj;

typedef struct {
    u8 pad0[0xF4];
    ds_ptr objs[7];
    ds_ptr objs2[7];
    u8 pad12c[0xB];
    s8 ids[7];} Owner;

enum {
    ENTRY_COUNT   = 7,
    ID_LIMIT      = 100,
    STRIDE_SIZE   = 24,
    STRIDE_OFFSET = 8,
};

static inline void set_on(Obj *o, s32 on) {
    if (on) {
        o->f8 |= 1;
    } else {
        o->f8 &= ~1;
    }
}

void func_02077b7c(ds_ptr arg0_va) {
    Owner *arg0 = (arg0_va != 0u) ? DS_PTR(Owner, arg0_va) : NULL;
    u32 i;
    s32 id;
    u8 *pos = DS_ADDR(data_020ee580);
    s32 flag;

    for (i = 0; i < ENTRY_COUNT; i++) {
        id   = arg0->ids[i];
        flag = 0;

        func_0201c1e4(arg0->objs[i], *(s16 *) (pos + 0x4E), *(s16 *) (pos + 0x50));
        if ((u32) id < ID_LIMIT) {
            arg0->objs[i]->f14.nib = pos[0x53];
            if (func_02086534(DS_ADDR(data_02104d90), id) != 0) {
                clearDataAndInstructionCache(arg0->objs[i], DS_ADDR(data_020ef57c) + id * STRIDE_SIZE + STRIDE_OFFSET);
                arg0->objs2[i]->f14.nib = 0;
            } else if (func_02086588(DS_ADDR(data_02104d90), id) == 0) {
                clearDataAndInstructionCache(arg0->objs[i], DS_ADDR(data_020ee294) + 6);
                arg0->objs2[i]->f14.nib = 1;
            } else {
                clearDataAndInstructionCache(arg0->objs[i], DS_ADDR(data_020ef57c) + id * STRIDE_SIZE + STRIDE_OFFSET);
                arg0->objs2[i]->f14.nib = 1;
            }
            flag = 1;
        }
        set_on(arg0->objs[i], flag);
        set_on(arg0->objs2[i], flag);
        func_0201b318(arg0->objs2[i], 0);
        pos += 12;
    }
}
