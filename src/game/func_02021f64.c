/* Converted from lsw2-cpp (func_02021f64) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_02021f64(ds_ptr obj, s32 arg) {
    u16 v;

    switch (arg) {
        case 0:
            break;
        case 1:
            if (((u32) (DS_FIELD_R(u16, obj, 0x14E) << 0x1E) >> 0x1F) != 1) {
                break;
            }
            v = DS_FIELD_R(u16, obj, 0x212);
            if (v == 129) {
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x58, 0, 1, 0);
                DS_FIELD_W(u8, obj, 0x1BC, 2);
                break;
            }
            if (v == 130) {
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x58, 0, 1, 0);
                DS_FIELD_W(u8, obj, 0x1BC, 2);
                break;
            }
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x5C, 0, 1, 0);
            DS_FIELD_W(u8, obj, 0x1BC, 2);
            break;
        case 2:
            v = DS_FIELD_R(u16, obj, 0x212);
            if (v == 129) {
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x58, 0, 1, 0);
                DS_FIELD_W(u8, obj, 0x1BC, 2);
                break;
            }
            if (v == 130) {
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x58, 0, 1, 0);
                DS_FIELD_W(u8, obj, 0x1BC, 2);
                break;
            }
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x5C, 0, 1, 0);
            DS_FIELD_W(u8, obj, 0x1BC, 2);
            break;
        case 3:
            break;
        case 4:
            v = DS_FIELD_R(u16, obj, 0x212);
            if (v == 129) {
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x5C, 0, 1, 0);
                DS_FIELD_W(u8, obj, 0x1BC, 4);
                break;
            }
            if (v == 130) {
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x5C, 0, 1, 0);
                DS_FIELD_W(u8, obj, 0x1BC, 4);
                break;
            }
            break;
    }
}
