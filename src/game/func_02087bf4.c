/* Converted from lsw2-cpp (func_02087bf4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02087bf4(ds_ptr p) {
    s32 scale;
    s32 v;
    s32 w;

    if (DS_FIELD_R(u8, p, 0xca) != 0u) {
        return;
    }
    if (DS_FIELD_R(u8, p, 0xcc) != 0u) {
        DS_FIELD_W(u8, p, 0xcc, 0u);
        func_02087ce4(p, 5, 1);
    }
    if ((DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, p, 0xd4), 8) & 1u) == 1u) {
        s32 den = (s32)((u32)DS_FIELD_R(s32, p, 0xe0) << 12);
        s32 num = (s32)((u32)game_save_get_level_studs(DS_ADDR(data_02104d94)) << 12);
        s32 q   = FX_Div(num, den);
        scale   = 100 << 12;
        v       = ((s32)(((s64)q * (s64)scale + 0x800) >> 12)) >> 12;
        if (v < 100) {
            DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, p, 0xd4), 8) &= ~1u;
        }
    }
    if ((DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, p, 0xd4), 8) & 1u) == 1u) {
        return;
    }
    w = game_save_get_level_studs(DS_ADDR(data_02104d94));
    if (w == DS_FIELD_R(s32, p, 0xdc)) {
        return;
    }
    DS_FIELD_W(s32, p, 0xdc, w);
    func_02087e14(p);
}
