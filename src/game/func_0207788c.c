/* Converted from lsw2-cpp (func_0207788c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Sprite {
    u8 pad0[8];
    u32 flags;
    u8 padC[8];
    u32 pad14 : 12;
    u32 palette : 4;
    u32 pad14b : 16;
    u8 b18;
    u8 b19;} Sprite;

typedef struct Obj {
    u8 pad0[0xD0];
    u8 tableIdx;
    u8 padD1[0x23];
    ds_ptr sprites[7];
    u8 padG[0x130 - 0x110];
    s8 ids[7];} Obj;

typedef struct Ent {
    u8 pad0[0x53];
    u8 pal;
    u8 pad54[0x4E];
    s16 x;
    s16 y;} Ent;

void func_0207788c(ds_ptr arg0_va) {
    Obj *arg0 = (arg0_va != 0u) ? DS_PTR(Obj, arg0_va) : NULL;
    u8 *table;
    u32 i;
    s32 n;
    Ent *e;
    Sprite *spr;

    n     = 3;
    table = (u8 *) DS_ADDR(data_020fed4c)[arg0->tableIdx];
    e     = (Ent *) DS_ADDR(data_020ee580);
    for (i = 0; i < 7; i++, e = (Ent *) ((u8 *) e + 12)) {
        func_0201c1e4(arg0->sprites[i], e->x, e->y);
        if (func_0208671c(DS_ADDR(data_02104d90), arg0->ids[i] + 0x16)) {
            arg0->sprites[i]->palette = e->pal;
            clearDataAndInstructionCache(arg0->sprites[i], DS_ADDR(data_020ee2c8) + 6);
            arg0->sprites[i]->flags |= 8;
            spr      = arg0->sprites[i];
            spr->b19 = spr->b18 = n;
        } else {
            arg0->sprites[i]->palette = e->pal;
            clearDataAndInstructionCache(arg0->sprites[i], table + arg0->ids[i] * 6);
            arg0->sprites[i]->flags &= ~8;
        }
    }
}
