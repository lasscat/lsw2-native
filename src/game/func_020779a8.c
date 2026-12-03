/* Converted from lsw2-cpp (func_020779a8) for lsw2-native (32-bit NDS Virtual Arena). */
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
    u8 pad0[0xD0];
    u8 fD0;
    u8 padD1[0x23];
    ds_ptr objs[7];
    u8 pad110[0x2E];
    s8 ids[7];} Owner;

typedef struct {
    u8 b[6];} Entry6;

void func_020779a8(ds_ptr arg0_va) {
    Owner *arg0 = (arg0_va != 0u) ? DS_PTR(Owner, arg0_va) : NULL;
    Entry6 *tbl = DS_ADDR(data_020fed4c)[arg0->fD0];
    u32 i;
    u8 *pos = DS_ADDR(data_020ee580);

    for (i = 0; i < 7; i++) {
        func_0201c1e4(arg0->objs[i], *(s16 *) (pos + 0xA2), *(s16 *) (pos + 0xA4));
        if (func_0208671c(DS_ADDR(data_02104d90), arg0->ids[i]) != 0) {
            arg0->objs[i]->f14.nib = pos[0x53];
            clearDataAndInstructionCache(arg0->objs[i], &tbl[arg0->ids[i]]);
        } else {
            clearDataAndInstructionCache(arg0->objs[i], DS_ADDR(data_020ee464)[arg0->ids[i]]);
        }
        arg0->objs[i]->f8 &= ~8;
        pos += 12;
    }
}
