/* Converted from lsw2-cpp (func_020249a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

// One entry of the object's list of 8 byte slots at offset 0x220.
typedef struct Slot249A0 {
    u32 value;
    u32 unused;} Slot249A0;

// Layout of the leading part of the object, used to reach the slot list.
typedef struct Layout {
    u8 pad[0x220];
    Slot249A0 slots[256];} Layout;

void func_020249a0(ds_ptr obj) {
    if (DS_FIELD_R(u8, obj, 0x232) != 0) {
        if (DS_FIELD_R(u8, obj, 0x1bc) == 6) {
            return;
        }
        DS_FIELD_W(u8, obj, 0x1bc, 6);
        if (DS_FIELD_R(u16, obj, 0x212) == 43) {
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 88, 0, 1, 0);
        } else {
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 86, 0, 1, 0);
        }
        return;
    }

    u32 args[3];
    args[0] = DS_FIELD_R(u32, obj, 0xb0);
    args[1] = DS_FIELD_R(u32, obj, 0xb4);
    args[2] = DS_FIELD_R(u32, obj, 0xb8);
    s32 out;
    func_02093568(&out, DS_ADDR(data_0210930c), args, 0);

    if (DS_FIELD_R(u16, obj, 0x212) == 43) {
        if (out > 614400) {
            return;
        }
    } else {
        if (out > 307200) {
            return;
        }
    }

    u8 count    = DS_FIELD_R(u8, obj, 0x230);
    Layout *lay = (Layout *) obj;
    for (s32 i = 0; i < count; i++) {
        u32 v = lay->slots[i].value;
        // The original accepts a slot whose value is 0 or 4.
        if (v != 0) {
            v -= 4;
        }
        if (v != 0) {
            continue;
        }
        if (DS_FIELD_R(u8, obj, 0x231) == 0) {
            DS_FIELD_W(u8, obj, 0x1bc, 2);
            return;
        }
        if (DS_FIELD_R(u8, obj, 0x1bc) == 7) {
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 86, 0, 1, 1);
            DS_FIELD_W(u8, obj, 0x1bc, 5);
        }
        DS_FIELD_R(u8, obj, 0x231)--;
        return;
    }
}
