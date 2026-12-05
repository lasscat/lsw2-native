/* Converted from lsw2-cpp (func_0200ec08) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} HalfVal;

typedef struct {
    s32 v;} UnkVal;

typedef struct {
    u8 pad0[0xc];
    u16 kind;
    u8 pad1[0x84 - 0xe];
    s32 f84;
    u8 pad2[0xb0 - 0x88];
    s32 pos[3];} Obj;

typedef struct {
    ds_ptr obj;
    s32 dist;} Entry;

typedef struct {
    u8 pad0[0xb0];
    s32 pos[3];
    u8 pad1[0x6f8 - 0xbc];
    Entry ents[(0x7fc - 0x6f8) / 8];
    u32 pad2;
    u32 count;} Ctx;

ds_ptr func_0200ec08(ds_ptr a0_va, u16 a1, u16 a2, s32 a3, s32 a4) {
    Ctx *a0 = (a0_va != 0u) ? DS_PTR(Ctx, a0_va) : NULL;
    u32 i;
    u32 n = a0->count;
    ds_ptr ang_mark = ds_stack_mark();
    ds_ptr ang_va = ds_stack_alloc((u32)4);
    u16 *ang = DS_PTR(u16, ang_va);
    for (i = 0; i < n; i++) {
        Obj *obj = DS_PTR(Obj, a0->ents[i].obj);
        s32 sq   = (s32) (((s64) a3 * a3 + 0x800) >> 12);
        s32 dist = a0->ents[i].dist;
        if ((obj->kind == 4 && obj->f84 == 0x10) || obj->kind != 1) {
            if (a0->ents[i].dist < sq) {
                s32 z1 = obj->pos[1];
                s32 z0 = a0->pos[1];
                if (z0 - z1 < a4 && z1 - z0 < a4) {
                    s32 df;
                    func_0201807c((s32)ang_va, (s32)a0_va,
                                  (ds_ptr)((u32)a0->ents[i].obj + (u32)0xb0), 0);
                    df = (s16) (u16) (*ang - a1);
                    if (df < 0) {
                        df = -df;
                    }
                    if ((u16) df < a2) {
                        ds_stack_restore(ang_mark);
                        return a0->ents[i].obj;
                    }
                }
            }
        }
        if (sq > dist) {
            break;
        }
    }
    ds_stack_restore(ang_mark);
    return 0;
}
