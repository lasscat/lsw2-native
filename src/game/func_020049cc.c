/* Converted from lsw2-cpp (func_020049cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface for the two objects reached through the owner at 0x270
// and 0x298: the only observed virtual is slot 0x08, which takes four
// arguments.  Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Target49CC to DS_VCALL */

typedef struct Owner49CC {
    u8 pad000[0x270];
    ds_ptr target270; // 0x270.
    u8 pad274[0x24];
    ds_ptr target298; // 0x298.
    u8 pad29c[0x428];
    u8 flags; // 0x6c4.
} Owner49CC;

void func_020049cc(ds_ptr obj, s32 flag) {
    u8 flags = DS_FIELD_R(u8, obj, 0x6c4);
    if (flags & 1) {
        return;
    }
    if ((flags & 2) == 0) {
        return;
    }
    DS_FIELD_W(u8, obj, 0x6c4, flags & ~2);
    func_0200c848(obj, 5);
    if (func_020047d4(obj) != 0) {
        func_0200c848(obj, 4);
    }
    s32 result = func_02010c54(DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, obj, 0x298), 0xac), 0xc);
    if (result != 0) {
        ds_ptr target = DS_FIELD_R(ds_ptr, obj, 0x298);
        DS_VCALL(target, 0x08u, void (*)(ds_ptr, s32, s32, s32, s32), target, result, 0, 0, 0);
        if (flag != 0) {
            func_0209f9d8(DS_FIELD_R(ds_ptr, obj, 0x298));
        }
        if (func_020047d4(obj) != 0) {
            s32 result2 = func_02010c54(DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, obj, 0x270), 0xac), 0xc);
            ds_ptr target2 = DS_FIELD_R(ds_ptr, obj, 0x270);
            DS_VCALL(target2, 0x08u, void (*)(ds_ptr, s32, s32, s32, s32), target2, result2, 0, 0,
                     0);
            if (flag != 0) {
                func_0209f9d8(DS_FIELD_R(ds_ptr, obj, 0x270));
            }
        }
    }
    if (flag == 0) {
        func_02005654(obj, 0);
    }
    func_020045c8(obj);
}
