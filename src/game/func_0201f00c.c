/* Converted from lsw2-cpp (func_0201f00c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity1F00C to DS_VCALL */

/* Four byte aggregate, passed by value. */
typedef struct {
    s32 v;} UnkVal;

void func_0201f00c(ds_ptr obj, ds_ptr arg1) {
    u32 v = DS_FIELD_R(u16, obj, 0x212);
    if (v == 0x165 && (DS_FIELD_R(u32, arg1, 0x1b8) & 0x600) != 0) {
        func_0201214c(obj, arg1);
        return;
    }
    u8 b6bb   = DS_FIELD_R(u8, arg1, 0x6bb);
    s32 found = 0;
    switch (v) {
        case 11: {
            u16 t = DS_FIELD_R(u16, arg1, 0x6e8);
            if (t != 250) {
                u32 p = func_0208dad8(t);
                if (DS_FIELD_R(u8, p, 0x20) == DS_FIELD_R(u8, DS_ADDR(data_020f03b2), DS_FIELD_R(u16, obj, 0x212) * 16)) {
                    found = 1;
                }
            } else {
                if (b6bb == 9 || b6bb == 32) {
                    found = 1;
                }
            }
            break;
        }
        case 12:
        case 13:
        case 98:
        case 0x165: {
            u16 t = DS_FIELD_R(u16, arg1, 0x6ee);
            if (t != 250) {
                u32 p = func_0208dad8(t);
                if (DS_FIELD_R(u8, p, 0x26) == DS_FIELD_R(u8, DS_ADDR(data_020f03b2), DS_FIELD_R(u16, obj, 0x212) * 16)) {
                    found = 1;
                }
            }
            break;
        }
        case 36:
        case 0x189: {
            if ((DS_FIELD_R(u32, arg1, 0x1b8) & 0x80000) != 0) {
                found = 1;
            }
            break;
        }
        case 0x18a: {
            if ((DS_FIELD_R(u32, arg1, 0x1b8) & 0x10000000) != 0) {
                found = 1;
            }
            break;
        }
        case 0x18b: {
            if ((DS_FIELD_R(u32, arg1, 0x1b8) & 0x8000000) != 0) {
                found = 1;
            }
            break;
        }
        case 37: {
            if ((DS_FIELD_R(u32, arg1, 0x1b8) & 0x40000) != 0) {
                found = 1;
            }
            break;
        }
        case 0x111:
        case 288:
            found = 1;
            break;
        default:
            break;
    }
    if (found == 0) {
        return;
    }
    u8 state = DS_FIELD_R(u8, obj, 0x1bc);
    if (!(state == 1 || state == 2 || state == 0 || state == 5)) {
        return;
    }
    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x56, 0, 1, 0);
    u32 p148 = DS_FIELD_R(u32, obj, 0x148);
    UnkVal val;
    val.v = 4096;
    if (val.v >= (p148 != 0 ? (s32) (DS_FIELD_R(u16, DS_FIELD_R(u32, p148, 8), 4) << 12) : 0)) {
        val.v = (p148 != 0 ? (s32) (DS_FIELD_R(u16, DS_FIELD_R(u32, p148, 8), 4) << 12) : 0) - 4096;
    }
    func_0209f948(obj + 212, val);
    DS_FIELD_W(u16, obj, 0x14e, DS_FIELD_R(u16, obj, 0x14e) & ~1);
    if (DS_FIELD_R(u16, obj, 0x212) == 0x165) {
        func_0201f58c(obj, 0);
        DS_FIELD_W(u8, obj, 0x1bc, 0);
        return;
    }
    ds_ptr e               = func_02017800(obj, 0);
    DS_FIELD_W(u32, obj, 0x21c, (u32) e);
    if (e != 0) {
        DS_VCALL(e, 0x50u, void (*)(ds_ptr), e);
    }
    DS_FIELD_W(u8, obj, 0x1bc, 3);
    u8 flag                     = DS_FIELD_R(u8, obj, 0x1d9);
    if (flag == 0) {
        return;
    }
    void *g = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x38c), 4);
    func_020675d8((void *) ((u8 *) g + 0x28), flag);
    DS_FIELD_W(u8, obj, 0x1bc, 6);
    DS_FIELD_W(u32, obj, 0x194, 0);
}
