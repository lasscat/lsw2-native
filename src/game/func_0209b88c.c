/* Converted from lsw2-cpp (func_0209b88c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
// Lowered decl-only C++ vtable classes Entity9B88C/Target9B88C to DS_VCALL.

/* Object updated by this function. */
typedef struct {
    u8 pad00[0x0c];
    u8 f0c;
    u8 pad10[0x1f];
    u8 flags[4];
    u8 order[4];
    u8 pad34[0x04];
    s32 f38;
    s32 f3c;
    u8 pad40[0x10];
    u8 f50;
    u8 pad51[0x61];
    u16 f0b2;} Obj9B88C;

void func_0209b88c(ds_ptr self_va) {
    Obj9B88C *self = (self_va != 0u) ? DS_PTR(Obj9B88C, self_va) : NULL;
    ds_ptr mark;
    ds_ptr arr_va;
    s32 *arr;
    ds_ptr mgr;
    mark = ds_stack_mark();
    self->f0c = 0;
    if (self->f50 != 0) {
        u8 i;
        arr_va = ds_stack_alloc(14u * 4u);
        arr = DS_PTR(s32, arr_va);
        for (i = 0; i < 4; i++) {
            u8 j;
            for (j = i + 1; j < 4; j++) {
                if (self->flags[self->order[i]] == 100) {
                    continue;
                }
                if (self->flags[self->order[j]] == 100) {
                    continue;
                }
                if (func_0209bc04(self_va, self->order[i]) < func_0209bc04(self_va, self->order[j])) {
                    u8 tmp         = self->order[i];
                    self->order[i] = self->order[j];
                    self->order[j] = tmp;
                }
            }
        }
        mgr = DS_GLOBAL(ds_ptr, data_021092f4);
        if (mgr == 0) {
            self->f50 = 0;
            ds_stack_restore(mark);
            return;
        }
        /* ldr r1,[r0,#0] / ldr r1,[r1,#0x1c] / blx r1 -> vtable slot 0x1c. */
        if (DS_VCALL(mgr, 0x1cu, s32 (*)(ds_ptr), mgr) != 0) {
            ds_stack_restore(mark);
            return;
        }
        if (self->f0b2 != 0) {
            /* ldr r2,[r0,#0] / ldr r2,[r2,#0] / blx r2 -> vtable slot 0x00. */
            ds_ptr obj = DS_VCALL(mgr, 0x0u, ds_ptr (*)(ds_ptr, s32), mgr, 0);
            if (self->f0b2 != DS_FIELD_R(u16, obj, 0x66)) {
                func_02072cd0();
                self->f50 = 0;
                game_state_request_transition(DS_ADDR(data_02102900), 0xf, 0, 0, 0, 0);
                game_state_request_transition(DS_ADDR(data_02102900), 0x26, 1, 0, 0, 0);
                DS_FIELD_W(s32, DS_ADDR(data_02102900), 0x84, 1);
                DS_FIELD_W(s32, DS_ADDR(data_02102900), 0x64, 1);
                ds_stack_restore(mark);
                return;
            }
        }
        {
            ds_ptr obj = DS_VCALL(mgr, 0x0u, ds_ptr (*)(ds_ptr, s32), mgr, 0);
            s32 diff;
            self->f0b2 = DS_FIELD_R(u16, obj, 0x66);
            diff       = (s32) ((s64) ((u32) self->f38 + (u32) self->f3c) - (s64) DS_FIELD_R(s32, DS_ADDR(data_02108d90), 0x4c8));
            if (diff == 0x3c) {
                if (func_02060198(DS_ADDR(data_02102900)) == 0) {
                    arr[7] = 0;
                    func_020b04f0(DS_ADDR(data_0210794c), 0x35, arr_va + 28u, 0xff);
                }
            }
            if (diff == 0x1e) {
                if (func_02060198(DS_ADDR(data_02102900)) == 0) {
                    arr[0] = 1;
                    func_020b04f0(DS_ADDR(data_0210794c), 0x35, arr_va + 0u, 0xff);
                }
            }
            if (diff > 0) {
                ds_stack_restore(mark);
                return;
            }
            func_020b04f0(DS_ADDR(data_0210794c), 0x12, 0, 0xff);
        }
    }
    ds_stack_restore(mark);
}
