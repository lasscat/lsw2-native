/* Converted from lsw2-cpp (func_0202600c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

ds_ptr func_0202600c(ds_ptr obj, s32 a1, s32 a2, s32 a3) {
    func_02011384(obj, a1, a2, a3);
    *(void **) obj = (void *) DS_ADDR(data_020fdae8);
    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8a, 1, 1, 0);
    DS_FIELD_W(u8, obj, 0x1bc, 0);
    DS_FIELD_W(u8, obj, 0x217, 1);
    DS_FIELD_W(s8, obj, 0x216, -1);
    DS_FIELD_W(s8, obj, 0x218, -1);
    if (a1 == 0x162) {
        if (func_02062ae4(1) == 1) {
            DS_FIELD_W(u8, obj, 0x219, 1);
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8b, 1, 1, 0);
        } else {
            DS_FIELD_W(u8, obj, 0x219, 0);
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8a, 1, 1, 0);
        }
    } else if (DS_FIELD_R(u16, obj, 0x212) == 0xed) {
        DS_FIELD_W(s32, obj, 0x84, 0x1b);
        DS_FIELD_W(ds_ptr, obj, 0x18, (void (*)()) func_02026364);
    }
    DS_FIELD_W(u8, obj, 0x21a, 0);
    return obj;
}
