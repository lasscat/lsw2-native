/* Converted from lsw2-cpp (func_020b8fa4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020b8fa4(s32 arg0, ds_vec3 arg1, s32 arg2) {
    u32 first = DS_FIELD_R(u16, DS_ADDR(data_02100a76), (u32)arg0 * 4u);
    u32 count = DS_FIELD_R(u16, DS_ADDR(data_02100a74), (u32)arg0 * 4u);
    u32 n;
    ds_ptr e_va;
    u8 kind;
    s32 ret;

    if (count > 1u) {
        n = func_02062b10((s32)(u16)(count - 1u));
    } else {
        n = 0u;
    }
    e_va = DS_ADDR(data_02100d98) + (first + n) * 4u;
    func_020b94e4();
    kind = (u8)((u32)arg1.x & 0xFFu);
    if (kind >= 3u && kind < 7u) {
        if (arg1.z == 0) {
            arg1.z = (s32)DS_FIELD_R(u16, e_va, 2u);
        }
    }
    ret = func_020bb4fc(
        DS_FIELD_R(u16, e_va, 0u),
        DS_FIELD_R(u16, e_va, 2u),
        0xFF,
        0xFF,
        arg1,
        arg2
    );
    func_020b94fc();
    return ret;
}
