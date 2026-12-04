/* Converted from lsw2-cpp (func_02044ed0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x, y, z;
} Vec3;

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

/*
 * Per-frame update of a controller whose +4 field points at an object (obj).
 * Evidence: calls func_02004b78(obj, n) to request a state change (0xC, 0x12,
 * 0x15, 0x1D, or the value returned by func_0202cca0) and, when nothing
 * changes, finishes with func_0204a62c(obj + 0x5CE, obj). +0x10 is a
 * countdown (u16) re-armed with func_02062a7c(lo, hi); +0x12 is a flag that
 * is set when a state change is requested and cleared on the next call.
 */
void func_02044ed0(ds_ptr arg0) {
    s32 flag;
    ds_ptr obj;
    ds_ptr p;
    s32 r;
    u32 kind;
    u16 h;

    if (DS_FIELD_R(u8, arg0, 0x12) != 0u) {
        DS_FIELD_W(u8, arg0, 0x12, 0u);
        func_0202bd60(DS_FIELD_R(ds_ptr, arg0, 4) + 0x608u);
    }
    if (DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, arg0, 4), 0x40) == 0u) {
        func_02004b78(DS_FIELD_R(ds_ptr, arg0, 4), 0xC);
        func_020451c4(arg0);
        return;
    }
    if (func_0204fa30(DS_FIELD_R(ds_ptr, arg0, 4) + 0x40u) == 3u &&
        DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, arg0, 4), 0x6BB) != 0x12u) {
        func_02004b78(DS_FIELD_R(ds_ptr, arg0, 4), 0x12);
        return;
    }
    obj = DS_FIELD_R(ds_ptr, arg0, 4);
    flag = 0;
    if (DS_FIELD_R(u8, obj, 0x40) != 0u && DS_FIELD_R(u8, obj, 0x41) != 0u) {
        p = DS_FIELD_R(ds_ptr, obj, 0x54);
        if (p != 0u) {
            p -= 4u;
        }
        if (p != 0u) {
            flag = 1;
        }
    }
    if (flag == 0 && func_0204fa30(obj + 0x40u) != 5u) {
        Vec3 *src;
        Vec3 *dst;
        obj = DS_FIELD_R(ds_ptr, arg0, 4);
        src = DS_PTR(Vec3, obj + 0xB0u);
        dst = DS_PTR(Vec3, obj + 0x6A0u);
        vec_set(dst, src);
    }
    if (DS_FIELD_R(u16, arg0, 0x10) != 0u) {
        DS_FIELD_W(u16, arg0, 0x10, (u16)(DS_FIELD_R(u16, arg0, 0x10) - 1u));
        r = func_0202cb44(DS_FIELD_R(ds_ptr, arg0, 4) + 0x5E0u);
        if (r != 0) {
            obj = DS_FIELD_R(ds_ptr, arg0, 4);
            if (DS_FIELD_R(u8, obj, 0x5DB) == 0u) {
                ds_ptr sp_mark = ds_stack_mark();
                ds_ptr b_va = ds_stack_alloc(4u);
                func_0201811c(b_va, obj, (ds_ptr)r, 0);
                h = DS_FIELD_R(u16, b_va, 0);
                ds_stack_restore(sp_mark);
                DS_FIELD_W(u16, DS_FIELD_R(ds_ptr, arg0, 4) + 0x600u, 0xB4, h);
            }
        }
    } else if (func_0204a880(DS_FIELD_R(ds_ptr, arg0, 4) + 0x5CEu) == 0) {
        obj = DS_FIELD_R(ds_ptr, arg0, 4);
        if (DS_FIELD_R(s32, obj, 0x5FC) != 0 && DS_FIELD_R(u8, obj, 0x694) == 2u) {
            if (func_0202cb44(obj + 0x5E0u) != 0 &&
                func_0202cb7c(DS_FIELD_R(ds_ptr, arg0, 4) + 0x5E0u) >= 3u) {
                ds_ptr sp_mark = ds_stack_mark();
                ds_ptr spec_va = ds_stack_alloc(4u);
                s32 spec_val;
                ds_ptr o2;
                ds_ptr tab;
                tab = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x4C);
                o2 = DS_FIELD_R(ds_ptr, arg0, 4);
                func_02007f24(spec_va, 20.0);
                spec_val = DS_FIELD_R(s32, spec_va, 0);
                ds_stack_restore(sp_mark);
                if (func_0200aef8(o2 + 0xB0u, tab + 0xB0u, spec_val) != 0) {
                    kind = func_0202cca0(DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, arg0, 4), 0x5FC));
                    if (kind == 1u || kind == 3u) {
                        DS_FIELD_W(u16, arg0, 0x10, (u16)func_02062a7c(0x64, 0xC8));
                    } else if (kind == 2u) {
                        DS_FIELD_W(u16, arg0, 0x10, (u16)func_02062a7c(0xA, 0x28));
                    } else if (kind != 0u) {
                        DS_FIELD_W(u8, arg0, 0x12, 1u);
                        func_0202bd80(DS_FIELD_R(ds_ptr, arg0, 4) + 0x608u, 0);
                        if (func_020451dc(arg0, (s32)kind) != 0) {
                            kind = 0x15u;
                        }
                        func_02004b78(DS_FIELD_R(ds_ptr, arg0, 4), (s32)kind);
                        return;
                    }
                    goto done;
                }
            }
            obj = DS_FIELD_R(ds_ptr, arg0, 4);
            if (DS_FIELD_R(u16, obj, 0xC) == 1u && func_0202cb7c(obj + 0x5E0u) == 0u &&
                func_0202cb44(DS_FIELD_R(ds_ptr, arg0, 4) + 0x5E0u) == 0) {
                obj = DS_FIELD_R(ds_ptr, arg0, 4);
                if ((DS_FIELD_R(u8, obj, 0x6C4) & 7u) == 0u) {
                    func_02004b78(obj, 0x1D);
                    return;
                }
            }
        }
    }
done:
    func_0204a62c(DS_FIELD_R(ds_ptr, arg0, 4) + 0x5CEu, DS_FIELD_R(ds_ptr, arg0, 4));
}
