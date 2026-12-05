/* Converted from lsw2-cpp (func_020347fc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020347fc(ds_ptr this_va) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr sp_va = ds_stack_alloc(12);   /* Vec3 sp at ARM sp+0 */
    ds_ptr f48 = DS_FIELD_R(ds_ptr, this_va, 0x48);
    ds_ptr f4c = DS_FIELD_R(ds_ptr, this_va, 0x4C);
    s32 ret;

    if (f4c != 0) {
        if (f48 != 0 && (DS_FIELD_R(u32, f48, 0x8) & 0x802u) != 0) {
            DS_FIELD_W(ds_ptr, this_va, 0x48, 0);
            f48 = 0;
        }
        if (((DS_FIELD_R(u16, f4c, 0x14E) >> 1) & 1u) == 1) {
            ds_ptr f50;
            DS_FIELD_W(u8, this_va, 0x1F, 0x5A);
            DS_FIELD_W(u32, f4c, 0x8, DS_FIELD_R(u32, f4c, 0x8) | 2u);
            DS_FIELD_W(ds_ptr, this_va, 0x4C, 0);
            f50 = DS_FIELD_R(ds_ptr, this_va, 0x50);
            if (f50 != 0) {
                func_020b973c(f50);
                DS_FIELD_W(ds_ptr, this_va, 0x50, 0);
            }
            func_0202fbbc(this_va, (s32) DS_FIELD_R(ds_ptr, this_va, 0x48), 8);
            ds_stack_restore(mark);
            return 0;
        } else {
            ds_ptr f4  = DS_FIELD_R(ds_ptr, this_va, 0x4);
            ds_ptr own = DS_FIELD_R(ds_ptr, f4, 0x30);
            ds_ptr t   = f4c;

            DS_FIELD_W(s32, sp_va, 0, DS_FIELD_R(s32, f4, 0xB0));
            DS_FIELD_W(s32, sp_va, 4, DS_FIELD_R(s32, f4, 0xB4));
            DS_FIELD_W(s32, sp_va, 8, DS_FIELD_R(s32, f4, 0xB8));
            if (own != 0 && sp_va != own + 4) {
                DS_FIELD_W(s32, sp_va, 0, DS_FIELD_R(s32, own, 4));
                DS_FIELD_W(s32, sp_va, 4, DS_FIELD_R(s32, own, 8));
                DS_FIELD_W(s32, sp_va, 8, DS_FIELD_R(s32, own, 0xC));
            }
            if (DS_FIELD_R(s32, t, 0xB0) != DS_FIELD_R(s32, sp_va, 0) ||
                DS_FIELD_R(s32, t, 0xB4) != DS_FIELD_R(s32, sp_va, 4) ||
                DS_FIELD_R(s32, t, 0xB8) != DS_FIELD_R(s32, sp_va, 8)) {
                if (t + 0xB0 != sp_va) {
                    DS_FIELD_W(s32, t, 0xB0, DS_FIELD_R(s32, sp_va, 0));
                    DS_FIELD_W(s32, t, 0xB4, DS_FIELD_R(s32, sp_va, 4));
                    DS_FIELD_W(s32, t, 0xB8, DS_FIELD_R(s32, sp_va, 8));
                }
                DS_FIELD_W(u8, t, 0xD1, 1);
            }
            ret = (DS_FIELD_R(ds_ptr, this_va, 0x48) != 0) ? 1 : 0;
            ds_stack_restore(mark);
            return ret;
        }
    }
    ds_stack_restore(mark);
    return 0;
}
