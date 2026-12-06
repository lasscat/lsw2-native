/* Converted from lsw2-cpp (func_020265e4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Verified against ARM (0x020265e4): receives (self, arg1, ...) and forwards arg1 to func_02012744. */
void func_020265e4(ds_ptr arg0, s32 arg1, ...) {
    ds_ptr sl = arg0;
    ds_ptr d5 = DS_ADDR(data_021027f8);
    ds_ptr d6 = DS_ADDR(data_0210930c);
    u16 h212;
    ds_ptr mark;
    ds_ptr slot92;
    ds_ptr slot96;
    u8 count;
    u32 idx;
    ds_ptr bestp;
    s32 bestv;
    u32 in_range;
    s16 ctr;
    u16 state;

    h212 = DS_FIELD_R(u16, (ds_ptr) (sl + 0x200u), 18u);
    if ((h212 == 0x5eu || h212 == 0x67u) && DS_FIELD_R(u8, sl, 0x226u) == 0u) {
        func_02012744(sl, arg1);
        return;
    }

    mark   = ds_stack_mark();
    slot92 = ds_stack_alloc(4u);
    slot96 = ds_stack_alloc(40u);

    count = DS_FIELD_R(u8, d5, 41u);
    idx   = 0u;
    bestp = 0u;
    bestv = 0x42000;
    while (idx < (u32) count) {
        ds_ptr ent  = (ds_ptr) (d6 + (idx << 2));
        ds_ptr cand = DS_FIELD_R(ds_ptr, ent, 76u);
        if (cand != 0u && (DS_FIELD_R(u32, cand, 8u) & 0x802u) == 0u) {
            u16 hh = DS_FIELD_R(u16, (ds_ptr) (sl + 0x200u), 18u);
            if (!((hh == 0x5eu || hh == 0x67u) &&
                  DS_FIELD_R(u32, sl, 552u) == (u32) DS_FIELD_R(u8, cand, 1498u))) {
                s32 got;
                func_02007eb4(slot92, (ds_ptr) (sl + 0xb0u), (ds_ptr) (cand + 0xb0u));
                got = DS_FIELD_R(s32, slot92, 0u);
                if (got < bestv) {
                    ds_ptr ent2 = (ds_ptr) (d6 + (idx << 2));
                    bestp = DS_FIELD_R(ds_ptr, ent2, 76u);
                    bestv = got;
                }
            }
        }
        idx = idx + 1u;
    }

    in_range = 0u;
    if (bestp != 0u) {
        if (func_0200aef8((ds_ptr) (bestp + 0xb0u), (ds_ptr) (sl + 0xb0u), 0x41000) != 0) {
            in_range = 1u;
        }
    }

    if (in_range != 0u) {
        s32 dz = DS_FIELD_R(s32, bestp, 184u) - DS_FIELD_R(s32, sl, 184u);
        s32 dx = DS_FIELD_R(s32, bestp, 176u) - DS_FIELD_R(s32, sl, 176u);
        u16 ang = (u16) func_020985d8(dx, dz);
        u16 yaw_off = DS_FIELD_R(u16, (ds_ptr) (sl + 0x200u), 32u);
        u16 yaw = DS_FIELD_R(u16, sl, 202u);
        u16 diff = (u16) ((u16) (yaw + yaw_off) - ang);
        u32 sector = 1u;

        if ((u32) 0x2aaau <= (u32) diff) {
            u16 neg_lim = (u16) (-0x2aaa);
            if ((u32) diff <= (u32) neg_lim) {
                sector = 0u;
            }
        }
        if (sector != 0u) {
            DS_FIELD_W(u8, sl, 551u, 2u);
        } else if (DS_FIELD_R(u8, sl, 551u) == 2u) {
            DS_FIELD_W(u8, sl, 551u, (diff > 0xc000u) ? 1u : 0u);
            DS_FIELD_W(u16, (ds_ptr) (sl + 0x200u), 34u, 0u);
        }
    } else {
        if (DS_FIELD_R(u8, sl, 551u) == 2u) {
            DS_FIELD_W(u8, sl, 551u, 0u);
            DS_FIELD_W(u16, (ds_ptr) (sl + 0x200u), 34u, 0u);
        }
    }

    {
        u8 mode = DS_FIELD_R(u8, sl, 551u);
        u16 step = 0x0444u;
        if (mode == 0u) {
            u16 cur = (u16) (DS_FIELD_R(u16, (ds_ptr) (sl + 0x200u), 32u) + step);
            DS_FIELD_W(u16, (ds_ptr) (sl + 0x200u), 32u, cur);
            if ((s16) cur > 0x4000) {
                DS_FIELD_W(u8, sl, 551u, 1u);
            }
        } else if (mode == 1u) {
            u16 cur = (u16) (DS_FIELD_R(u16, (ds_ptr) (sl + 0x200u), 32u) - step);
            DS_FIELD_W(u16, (ds_ptr) (sl + 0x200u), 32u, cur);
            if ((s16) cur < -0x4000) {
                DS_FIELD_W(u8, sl, 551u, 0u);
            }
        } else if (mode == 2u) {
            s32 dz = DS_FIELD_R(s32, bestp, 184u) - DS_FIELD_R(s32, sl, 184u);
            s32 dx = DS_FIELD_R(s32, bestp, 176u) - DS_FIELD_R(s32, sl, 176u);
            u16 ang = (u16) func_020985d8(dx, dz);
            u16 yaw = DS_FIELD_R(u16, sl, 202u);
            u16 target_rel = (u16) (ang - yaw);
            u16 cur_rel = DS_FIELD_R(u16, (ds_ptr) (sl + 0x200u), 32u);
            u16 delta = (u16) (cur_rel - target_rel);

            if ((s16) delta < 0) {
                if ((s16) (u16) (delta + step) > 0) {
                    DS_FIELD_W(u16, (ds_ptr) (sl + 0x200u), 32u, target_rel);
                } else {
                    DS_FIELD_W(u16, (ds_ptr) (sl + 0x200u), 32u, (u16) (cur_rel + step));
                }
            } else if ((s16) delta > 0) {
                if ((s16) (u16) (delta - step) < 0) {
                    DS_FIELD_W(u16, (ds_ptr) (sl + 0x200u), 32u, target_rel);
                } else {
                    DS_FIELD_W(u16, (ds_ptr) (sl + 0x200u), 32u, (u16) (cur_rel - step));
                }
            }
            ctr = DS_FIELD_R(s16, (ds_ptr) (sl + 0x100u), 190u);
            DS_FIELD_W(u16, (ds_ptr) (sl + 0x100u), 190u, (u16) (ctr - 1));
            if (ctr == 0) {
                DS_FIELD_W(u16, (ds_ptr) (sl + 0x100u), 190u, 12u);
                func_02026b48(sl, (s32) bestp);
            }
        }
    }

    state = DS_FIELD_R(u16, (ds_ptr) (sl + 0x200u), 18u);
    if (state == 46u || state == 47u) {
        u16 src32 = DS_FIELD_R(u16, (ds_ptr) (sl + 0x200u), 32u);
        s32 sh = (s32) src32 >> 4;
        u32 t2 = (u32) sh << 1;
        u32 t1 = t2 + 1u;
        s16 iv1 = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), t2 << 1);
        s16 iv2 = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), t1 << 1);
        ds_ptr out96 = slot96;
        ds_ptr p536;
        ds_ptr p540;
        func_020c8244(out96, iv1, iv2);
        p536 = DS_FIELD_R(ds_ptr, sl, 536u);
        DS_FIELD_W(u16, p536, 2u, (u16) DS_FIELD_R(s32, out96, 0u));
        p540 = DS_FIELD_R(ds_ptr, sl, 540u);
        DS_FIELD_W(u16, p540, 0u, (u16) DS_FIELD_R(s32, out96, 4u));
        p540 = DS_FIELD_R(ds_ptr, sl, 540u);
        DS_FIELD_W(u16, p540, 2u, (u16) DS_FIELD_R(s32, out96, 8u));
        p540 = DS_FIELD_R(ds_ptr, sl, 540u);
        DS_FIELD_W(u16, p540, 4u, (u16) DS_FIELD_R(s32, out96, 12u));
        p540 = DS_FIELD_R(ds_ptr, sl, 540u);
        DS_FIELD_W(u16, p540, 6u, (u16) DS_FIELD_R(s32, out96, 16u));
        p540 = DS_FIELD_R(ds_ptr, sl, 540u);
        DS_FIELD_W(u16, p540, 8u, (u16) DS_FIELD_R(s32, out96, 20u));
        p540 = DS_FIELD_R(ds_ptr, sl, 540u);
        DS_FIELD_W(u16, p540, 10u, (u16) DS_FIELD_R(s32, out96, 24u));
        p540 = DS_FIELD_R(ds_ptr, sl, 540u);
        DS_FIELD_W(u16, p540, 12u, (u16) DS_FIELD_R(s32, out96, 28u));
        p540 = DS_FIELD_R(ds_ptr, sl, 540u);
        DS_FIELD_W(u16, p540, 14u, (u16) DS_FIELD_R(s32, out96, 32u));
    }

    ds_stack_restore(mark);
    func_02012744(sl, arg1);
}
