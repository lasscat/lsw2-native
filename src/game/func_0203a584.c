/* Converted from lsw2-cpp (func_0203a584) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity3A584 to DS_VCALL */

#define SUB(o) (*(ds_ptr *) ((s8 *) (o) + 4))
#define OTH(o) (*(ds_ptr *) ((s8 *) (o) + 0x10))

void func_0203a584(ds_ptr obj) {
    func_0203a6e8(obj);
    switch (DS_FIELD_R(u8, obj, 0xd)) {
        case 0:
            if ((DS_FIELD_R(u32, SUB(obj), 0x1b8) & 0x100000) && (DS_FIELD_R(ds_ptr, obj, 0x10) != 0)) {
                SUB(obj)->action(0x1b, 1, 1, 0);
                ds_ptr oth = OTH(obj);
                DS_FIELD_R(u32, oth, 8) &= ~0x200;
                DS_VCALL(oth, 0x38u, void (*)(ds_ptr, ds_ptr), oth, SUB(obj));
                func_02006e88(SUB(obj), OTH(obj));
                DS_FIELD_W(u8, obj, 0xd, 1);
            } else {
                DS_FIELD_W(u8, SUB(obj), 0x6ba, 0);
                DS_FIELD_R(u8, obj, 0xc) |= 1;
            }
            break;
        case 1:
            break;
        case 4:
            DS_FIELD_R(u32, SUB(obj), 8) |= 0x200;
            DS_FIELD_R(u32, OTH(obj), 8) |= 0x200;
            DS_FIELD_W(u8, SUB(obj), 0x6ba, 0);
            SUB(obj)->action(0, 1, 1, 0);
            DS_FIELD_R(u8, obj, 0xc) |= 1;
            break;
    }
}
