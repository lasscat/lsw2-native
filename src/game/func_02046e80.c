/* Converted from lsw2-cpp (func_02046e80) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad0[0x64];
    s32 val64;
    u8 pad68[0x11a];
    u16 state;
    u8 pad184[0x44a];
    u16 flags5ce;
    u8 pad5d0[0xa];
    u8 slot;} Inner;

typedef struct {
    s32 unk0;
    ds_ptr in;
    u8 pad8[0xc];
    u16 f14;
    u8 pad16[2];
    u8 f18;
    u8 pad19[2];
    u8 f1b;
    u8 pad1c[4];
    ds_ptr f20;} Obj;

typedef struct {
    u8 pad0[0x10];
    s32 f10;} Mgr;

void func_02046e80(ds_ptr obj_va, s32 flag) {
    Obj *obj = (obj_va != 0u) ? DS_PTR(Obj, obj_va) : NULL;
    ds_ptr mark = ds_stack_mark();
    ds_ptr scratch = ds_stack_alloc(12);
    s32 *pa = DS_PTR(s32, scratch + 4);
    s32 *pb = DS_PTR(s32, scratch + 8);
    s32 *pc = DS_PTR(s32, scratch);
    if (flag != 0) {
        obj->f18 = 1;
        obj->f1b = 0;
        func_020b95bc(0xb0, obj->in);
        func_02007f24(scratch + 4, 1.4);
        func_02007f24(scratch + 8, 1.55);
        if (pb) { // FAKE: always-true null test keeps the b pointer in a register
            DS_PTR(Inner, obj->in)->val64 = (s32) (((s64) *pb * *pa + 0x800) >> 12);
        }
        obj->f14 = 0;
        {
            s32 p = DS_PTR(Mgr, DS_PTR(ds_ptr, DS_ADDR(data_02106d90) + 0xad0)[0])->f10;
            if (p != 0) {
                u32 i = DS_PTR(Inner, obj->in)->slot;
                if (i < 4) {
                    func_0209d0fc(p, i);
                }
            }
        }
    }
    if (DS_PTR(Inner, obj->in)->state != 0x69) {
        ds_stack_restore(mark);
        return;
    }
    if (obj->f20 == 0) {
        obj->f20 = func_020b95bc(0x4d, obj->in);
    }
    if (obj->f18 != 0) {
        obj->f14 = obj->f14 + 1;
        func_02007f24(scratch, 0.115);
        if (pc) { // FAKE: always-true null test keeps the c pointer in a register
            s32 n          = *pc;
            n              = -n;
            DS_PTR(Inner, obj->in)->val64 = (s32) (((s64) n * 0x2000 + 0x800) >> 12);
        }
    }
    if ((DS_PTR(Inner, obj->in)->flags5ce & 2) == 0 && obj->f14 < 0x28) {
        ds_stack_restore(mark);
        return;
    }
    obj->f18 = 0;
    ds_stack_restore(mark);
}
