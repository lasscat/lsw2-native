/* Converted from lsw2-cpp (func_02028398) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable classes Entity/Node to DS_VCALL (slots 0x24/0x44/0x2c). */

void func_02028398(ds_ptr arg0, ds_ptr arg1, ds_ptr arg2) {
    ds_ptr link_va;
    ds_ptr cur;
    ds_ptr var_r2;
    ds_ptr base;

    if ((arg2 == 0) || ((DS_FIELD_R(s32, arg2, 0x8) & 0x800) == 0x800)) {
        link_va = DS_FIELD_R(ds_ptr, arg0, 0x0);
        if (link_va != 0) {
            var_r2 = 0;
            cur = DS_FIELD_R(ds_ptr, link_va, 0x0);
            if (cur != arg0) {
                do {
                    link_va = cur + 0x4;
                    cur = DS_FIELD_R(ds_ptr, cur, 0x4);
                } while (cur != arg0);
            }
            DS_FIELD_W(ds_ptr, link_va, 0x0, DS_FIELD_R(ds_ptr, arg0, 0x4));
        } else {
            var_r2 = 0;
        }
        if (var_r2 != 0) {
            DS_FIELD_W(ds_ptr, arg0, 0x0, var_r2);
            DS_FIELD_W(ds_ptr, arg0, 0x4, DS_FIELD_R(ds_ptr, var_r2, 0x0));
            DS_FIELD_W(ds_ptr, var_r2, 0x0, arg0);
        } else {
            DS_FIELD_W(ds_ptr, arg0, 0x0, 0);
            DS_FIELD_W(ds_ptr, arg0, 0x4, 0);
        }
        return;
    }

    var_r2 = (arg2 != 0) ? arg2 + 0x4 : 0;
    link_va = DS_FIELD_R(ds_ptr, arg0, 0x0);
    if (link_va != 0) {
        cur = DS_FIELD_R(ds_ptr, link_va, 0x0);
        if (cur != arg0) {
            do {
                link_va = cur + 0x4;
                cur = DS_FIELD_R(ds_ptr, cur, 0x4);
            } while (cur != arg0);
        }
        DS_FIELD_W(ds_ptr, link_va, 0x0, DS_FIELD_R(ds_ptr, arg0, 0x4));
    }
    if (var_r2 != 0) {
        DS_FIELD_W(ds_ptr, arg0, 0x0, var_r2);
        DS_FIELD_W(ds_ptr, arg0, 0x4, DS_FIELD_R(ds_ptr, var_r2, 0x0));
        DS_FIELD_W(ds_ptr, var_r2, 0x0, arg0);
    } else {
        DS_FIELD_W(ds_ptr, arg0, 0x0, 0);
        DS_FIELD_W(ds_ptr, arg0, 0x4, 0);
    }

    /* base = [arg0+0]; if non-zero, base -= 4 (recomputed at every ARM site). */
    base = DS_FIELD_R(ds_ptr, arg0, 0x0);
    if (base != 0) {
        base -= 0x4;
    }
    func_02029428((s32) base);

    base = DS_FIELD_R(ds_ptr, arg0, 0x0);
    if (base != 0) {
        base -= 0x4;
    }
    DS_FIELD_W(u8, base, 0x5d6, 1);

    base = DS_FIELD_R(ds_ptr, arg0, 0x0);
    if (base != 0) {
        base -= 0x4;
    }
    DS_VCALL(base, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), base, 25, 0, 1, 0);

    {
        s32 v = (arg1 != 0) ? DS_VCALL(arg1, 0x44u, s32 (*)(ds_ptr), arg1) : 1;
        base = DS_FIELD_R(ds_ptr, arg0, 0x0);
        if (base != 0) {
            base -= 0x4;
        }
        DS_VCALL(base, 0x2cu, void (*)(ds_ptr, ds_ptr, s32, s32), base, arg1, v, 0);
    }

    base = DS_FIELD_R(ds_ptr, arg0, 0x0);
    if (base != 0) {
        base -= 0x4;
    }
    func_02029488(base, 6);

    base = DS_FIELD_R(ds_ptr, arg0, 0x0);
    if (base != 0) {
        base -= 0x4;
    }
    DS_FIELD_W(u32, arg0, 0xc, (u32)DS_FIELD_R(u16, base + 0x100, 0x80));
    DS_FIELD_W(s32, arg0, 0x8, 2);
}
