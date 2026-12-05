/* Converted from lsw2-cpp (func_0202765c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} UnkVal;

typedef struct {
    u16 f0;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;} OutVec;

void func_0202765c(ds_ptr arg0, ds_ptr arg1, s32 arg2, ds_ptr arg3_va, s32 arg4, u8 arg5, u8 arg6, ds_ptr arg7_va) {
    u8 *arg3 = (arg3_va != 0u) ? DS_PTR(u8, arg3_va) : NULL;
    u8 *arg7 = (arg7_va != 0u) ? DS_PTR(u8, arg7_va) : NULL;
    ds_ptr locals_mark = ds_stack_mark();
    u8 *basep = DS_PTR(u8, ds_stack_alloc(0x18));
    OutVec *out = (OutVec *) (basep + 0x0);
    s32 *v = (s32 *) (basep + 0xc);
    UnkVal md;
    ds_ptr base;
    ds_ptr node;
    ds_ptr pv;
    s32 a, b, c;
    u8 changed;

    base = DS_FIELD_R(ds_ptr,
                      DS_FIELD_R(ds_ptr,
                                 DS_FIELD_R(ds_ptr,
                                            DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68),
                                            0x38C),
                                 4),
                      0x34);
    md.v = 0xf000;
    node = base + ((u32) arg2 << 3);
    pv   = (ds_ptr) func_02067b0c(node, *arg3);
    c    = DS_FIELD_R(s16, pv, 4) << 12;
    b    = DS_FIELD_R(s16, pv, 2) << 12;
    a    = DS_FIELD_R(s16, pv, 0) << 12;
    v[0] = a;
    v[1] = b;
    v[2] = c;
    func_0202732c(arg0);
    changed = 0;
    if (arg7) {
        *arg7 = 0;
    }
    if (arg6 == 0) {
        if (func_0200aef8(ds_host_to_va(v), arg1 + 0xB0, md.v)) {
            goto do_switch;
        }
    }
    if (arg6 != 0) {
        if (func_0201eec4(ds_host_to_va(v), arg1 + 0xB0, md.v)) {
            goto do_switch;
        }
    }
    goto end;
do_switch:
    switch (arg4) {
        case 0:
        case 3:
            if (arg5) {
                u32 max;
                *arg3 = *arg3 + 1;
                max   = func_02067b18(node);
                if (*arg3 >= max) {
                    *arg3 = 0;
                }
            } else {
                *arg3 = *arg3 - 1;
                if (*arg3 == 0) {
                    *arg3 = func_02067b18(node) - 1;
                }
            }
            break;
        case 1:
        case 4:
            if (arg5) {
                u32 max = func_02067b18(node);
                if (*arg3 >= max - 1) {
                    if (arg7) {
                        *arg7 = 1;
                    }
                    ds_stack_restore(locals_mark);
                    return;
                }
                *arg3 = *arg3 + 1;
            } else {
                if (*arg3 == 0) {
                    if (arg7) {
                        *arg7 = 1;
                    }
                    ds_stack_restore(locals_mark);
                    return;
                }
                *arg3 = *arg3 - 1;
            }
            break;
        case 2:
        case 5:
            if (arg5) {
                u32 max = func_02067b18(node);
                if (*arg3 < max - 1) {
                    *arg3 = *arg3 + 1;
                } else {
                    *arg3   = *arg3 - 1;
                    changed = 1;
                }
            } else {
                if (*arg3 == 0) {
                    *arg3   = *arg3 + 1;
                    changed = 1;
                    break;
                }
                *arg3 = *arg3 - 1;
            }
            break;
    }
end:
    func_020274e8(ds_host_to_va(out), arg1, ds_host_to_va(v));
    func_02027348(arg0, ds_host_to_va(out));
    if (changed == 1) {
        DS_FIELD_W(u8, arg0, 3, 1);
    }
    ds_stack_restore(locals_mark);
}
