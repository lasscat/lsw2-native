/* Converted from lsw2-cpp (func_02030038) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered C++ classes to C11: every object/field lives in DS memory and is
 * reached through ds_ptr + DS_FIELD_* at the exact ARM byte offsets. */

typedef void (*FnEntUnknown24)(ds_ptr, s32, s32, s32, s32);

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32)(((s64)a * (s64)b + 0x800) >> 12);
}

void func_02030038(ds_ptr o_va) {
    ds_ptr mark;
    ds_ptr q_va;
    ds_ptr ent;
    ds_ptr anim;
    ds_ptr data;
    s32 base;
    s32 q;
    s32 saved;
    s32 t;
    s32 length;
    u16 state;
    u16 yaw;
    u16 nyaw;
    u8 c;

    mark = ds_stack_mark();
    q_va = ds_stack_alloc(sizeof(s32));

    ent  = DS_FIELD_R(ds_ptr, o_va, 4);
    base = fx_mul(DS_FIELD_R(s32, o_va, 0x14), DS_GLOBAL(s32, data_02101b70));
    state = DS_FIELD_R(u16, ent + 0x100, 0x82);

    if (state == 0x31) {
        if (DS_FIELD_R(u16, ent + 0x100, 0x86) & 4) {
            func_02007f24(q_va, 0.5);
            q     = DS_FIELD_R(s32, q_va, 0);
            saved = fx_mul(base, q);
            func_02007f24(q_va, 0.5);
            q = DS_FIELD_R(s32, q_va, 0);
        } else {
            func_02007f24(q_va, -0.5);
            q     = DS_FIELD_R(s32, q_va, 0);
            saved = fx_mul(base, q);
            func_02007f24(q_va, 0.5);
            q = DS_FIELD_R(s32, q_va, 0);
        }
        DS_FIELD_W(s32, o_va, 0x10, fx_mul(DS_FIELD_R(s32, o_va, 0x10), q) + saved);

        anim   = DS_FIELD_R(ds_ptr, ent, 0x148);
        t      = anim ? DS_FIELD_R(s32, anim, 0) : 0;
        data   = anim ? DS_FIELD_R(ds_ptr, anim, 8) : 0;
        length = data ? (s32)DS_FIELD_R(u16, data, 4) << 12 : 0;
        if (t >= length - 0x1000) {
            DS_FIELD_W(s32, o_va, 0x10, -DS_FIELD_R(s32, o_va, 0x10));
            c = DS_FIELD_R(u8, o_va, 0x1C);
            DS_FIELD_W(u8, o_va, 0x1C, c ? 0 : 1);

            yaw  = DS_FIELD_R(u16, ent, 0xCA);
            nyaw = (u16)(yaw + 0x8000);
            if (yaw != nyaw) {
                DS_FIELD_W(u16, ent, 0xCA, nyaw);
                DS_FIELD_W(u8, ent, 0xD0, 1);
            }
            DS_FIELD_W(u16, ent + 0x100, 0x86, DS_FIELD_R(u16, ent + 0x100, 0x86) & ~2);
            DS_VCALL(ent, 0x24, FnEntUnknown24, ent, 0x32, 0, 1, 0);
        }
    } else if (state == 0x32) {
        func_02007f24(q_va, 0.9);
        q    = DS_FIELD_R(s32, q_va, 0);
        base = fx_mul(base, q);

        func_02007f24(q_va, 0.1);
        q = DS_FIELD_R(s32, q_va, 0);
        if (DS_FIELD_R(s32, o_va, 0x10) > base) {
            DS_FIELD_W(s32, o_va, 0x10, DS_FIELD_R(s32, o_va, 0x10) - q);
            if (DS_FIELD_R(s32, o_va, 0x10) < base) {
                DS_FIELD_W(s32, o_va, 0x10, base);
            }
        } else if (DS_FIELD_R(s32, o_va, 0x10) < base) {
            DS_FIELD_W(s32, o_va, 0x10, DS_FIELD_R(s32, o_va, 0x10) + q);
            if (DS_FIELD_R(s32, o_va, 0x10) > base) {
                DS_FIELD_W(s32, o_va, 0x10, base);
            }
        }
        if ((DS_FIELD_R(u16, ent + 0x100, 0x4E) & 2) == 2) {
            DS_FIELD_W(u8, o_va, 0x1E, DS_FIELD_R(u8, o_va, 0x1E) & ~2);
            DS_FIELD_W(u16, ent + 0x100, 0x86, DS_FIELD_R(u16, ent + 0x100, 0x86) | 2);
            if (DS_FIELD_R(u16, ent, 0xC) == 1) {
                DS_FIELD_W(u16, ent + 0x100, 0xA8, DS_FIELD_R(u16, ent + 0x100, 0xA8) & ~0x10);
            }
        }
    } else {
        func_02007f24(q_va, 0.1);
        q = DS_FIELD_R(s32, q_va, 0);
        if (DS_FIELD_R(s32, o_va, 0x10) > base) {
            DS_FIELD_W(s32, o_va, 0x10, DS_FIELD_R(s32, o_va, 0x10) - q);
            if (DS_FIELD_R(s32, o_va, 0x10) < base) {
                DS_FIELD_W(s32, o_va, 0x10, base);
            }
        } else if (DS_FIELD_R(s32, o_va, 0x10) < base) {
            DS_FIELD_W(s32, o_va, 0x10, DS_FIELD_R(s32, o_va, 0x10) + q);
            if (DS_FIELD_R(s32, o_va, 0x10) > base) {
                DS_FIELD_W(s32, o_va, 0x10, base);
            }
        }
        func_02018210(ent, DS_FIELD_R(u16, o_va, 0x1A), 0x71Cu);
        DS_FIELD_W(u16, ent + 0x600, 0xB4, DS_FIELD_R(u16, ent, 0xCA));
        yaw = DS_FIELD_R(u16, ent, 0xCA);
        if (yaw == DS_FIELD_R(u16, o_va, 0x1A)) {
            DS_FIELD_W(u8, o_va, 0x1E, DS_FIELD_R(u8, o_va, 0x1E) & ~2);
            if (DS_FIELD_R(u16, ent, 0xC) == 1) {
                DS_FIELD_W(u16, ent + 0x100, 0xA8, DS_FIELD_R(u16, ent + 0x100, 0xA8) & ~0x10);
            }
        }
    }

    /* Inlined glide: move the entity along its yaw at current speed, keep height. */
    {
        ds_ptr i_ent   = DS_FIELD_R(ds_ptr, o_va, 4);
        s32 i_y        = DS_FIELD_R(s32, i_ent, 0x64);
        s32 i_yaw      = DS_FIELD_R(u16, i_ent, 0xCA);
        s32 i_speed    = DS_FIELD_R(s32, o_va, 0x10);
        s32 i_dx;
        s32 i_dz;
        s32 i_q;

        func_02007f24(q_va, 0.25);
        i_q  = DS_FIELD_R(s32, q_va, 0);
        i_dz = fx_mul(i_speed, DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)(i_yaw >> 4) * 4 + 2));
        i_dx = fx_mul(i_speed, DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)(i_yaw >> 4) * 4));
        i_dz = fx_mul(i_dz, i_q);
        i_dx = fx_mul(i_dx, i_q);

        func_02007f24(q_va, 0.75);
        i_q = DS_FIELD_R(s32, q_va, 0);
        DS_FIELD_W(s32, i_ent, 0x60, fx_mul(DS_FIELD_R(s32, i_ent, 0x60), i_q) + i_dx);
        DS_FIELD_W(s32, i_ent, 0x68, fx_mul(DS_FIELD_R(s32, i_ent, 0x68), i_q) + i_dz);
        DS_FIELD_W(s32, i_ent, 0x64, i_y);
    }

    func_02030d88(o_va);
    ds_stack_restore(mark);
}
