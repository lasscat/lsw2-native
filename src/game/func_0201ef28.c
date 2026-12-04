/* Converted from lsw2-cpp (func_0201ef28) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0201ef28(ds_ptr obj, u32 kind, u32 flags, ds_ptr transform) {
    func_02011384(obj, kind, flags, (s32)transform);
    DS_FIELD_W(ds_ptr, obj, 0x0, DS_ADDR(data_020fd400));
    if (kind == 0xb || kind == 0xc || kind == 0x24 || kind == 0xd || kind == 0x25 || kind - 0x189u <= 2u) {
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8a, 1, 1, 0);
        DS_FIELD_W(u8, obj, 0x1bc, 1u);
    }
    if (kind == 0xb || kind == 0xc || kind == 0xd || kind - 0x189u <= 2u) {
        DS_FIELD_R(u32, obj, 0x8) &= ~0x1000000u;
    }
    DS_FIELD_W(u32, obj, 0x218, 0x190u);
    DS_FIELD_W(u32, obj, 0x21c, 0u);
    return obj;
}
