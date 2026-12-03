/* Converted from lsw2-cpp (func_020462b8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Obj to DS_VCALL */

typedef struct Entry {
    u8 b;
    u8 pad[0x23];} Entry;

s32 func_020462b8(ds_ptr arg0, s32 arg1, s32 arg2) {
    void *sub;
    s8 *part;
    s8 *link;
    u8 kind;
    u8 idx;
    ds_ptr obj;

    if (arg1 == 0xB) {
        obj  = DS_FIELD_R(ds_ptr, arg0, 4);
        kind = DS_FIELD_R(u8, obj, 0x6BB);
        idx  = DS_FIELD_R(u8, obj, 0x6C3);
        if (kind >= 0x54 && kind <= 0x63) {
            link = DS_FIELD_R(ds_ptr, arg0, 0x14);
            if (link != NULL) {
                link -= 4;
            }
            part = DS_FIELD_R(ds_ptr, obj, 0x30);
            if (part != NULL) {
                sub = part + 4;
            } else {
                sub = (s8 *) obj + 0xB0;
            }
            func_02010c6c(DS_FIELD_R(ds_ptr, arg0, 4), DS_ADDR(data_020f6bac)[idx].b, 0, DS_VCALL(obj, 0x44u, s32 (*)(ds_ptr), obj), DS_FIELD_R(u8, obj, 0x5DA),
                          sub, link, 0);
        } else {
            link = DS_FIELD_R(ds_ptr, arg0, 0x14);
            if (link != NULL) {
                link -= 4;
            }
            func_02005854(obj, DS_ADDR(data_020f6bac)[idx].b, 0, arg2, link);
        }
        return 1;
    }
    return 0;
}
