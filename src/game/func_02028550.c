/* Converted from lsw2-cpp (func_02028550) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02028550 (396 bytes).
 *
 * Removes an object from a linked list and updates its state. All fields live
 * in the DS arena; the link points at offset +4 of the previous object, so the
 * object base is the link minus 4.
 *
 * The node layout:
 *   +0x000  link    pointer to the "next" field of the previous list entry
 *   +0x004  next    next list entry
 *   +0x008  state   counter / flag word (bit 0x800 selects the removal path)
 *   +0x14e  flags   bit field, bit 1 decides whether the entry is really removed
 *   +0x180  type    compared against 17
 *   +0x5d6  state2  byte cleared when the entry is removed
 */
void func_02028550(ds_ptr arg0_va) {
    ds_ptr link;
    ds_ptr cur;
    ds_ptr var_r2;

    {
        ds_ptr base = DS_FIELD_R(ds_ptr, arg0_va, 0);
        if (DS_FIELD_R(ds_ptr, arg0_va, 0) != 0) {
            base = base - 4;
        }
        if (base == 0) {
            goto L_A;
        }
    }
    {
        ds_ptr base = DS_FIELD_R(ds_ptr, arg0_va, 0);
        if (DS_FIELD_R(ds_ptr, arg0_va, 0) != 0) {
            base = base - 4;
        }
        if ((DS_FIELD_R(u32, base, 8) & 0x800) == 0x800) {
        L_A:
            if (DS_FIELD_R(ds_ptr, arg0_va, 0) != 0) {
                var_r2 = 0;
                link   = DS_FIELD_R(ds_ptr, arg0_va, 0);
                cur    = DS_FIELD_R(ds_ptr, link, 0);
                if (cur != arg0_va) {
                    do {
                        link = cur + 4;
                        cur  = DS_FIELD_R(ds_ptr, cur, 4);
                    } while (cur != arg0_va);
                }
                DS_FIELD_W(ds_ptr, link, 0, DS_FIELD_R(ds_ptr, arg0_va, 4));
            } else {
                var_r2 = 0;
            }
            if (var_r2 != 0) {
                DS_FIELD_W(ds_ptr, arg0_va, 0, var_r2);
                DS_FIELD_W(ds_ptr, arg0_va, 4, DS_FIELD_R(ds_ptr, var_r2, 0));
                DS_FIELD_W(ds_ptr, var_r2, 0, arg0_va);
            } else {
                DS_FIELD_W(ds_ptr, arg0_va, 0, 0);
                DS_FIELD_W(ds_ptr, arg0_va, 4, 0);
            }
            return;
        } else {
            ds_ptr base2 = DS_FIELD_R(ds_ptr, arg0_va, 0);
            if (DS_FIELD_R(ds_ptr, arg0_va, 0) != 0) {
                base2 = base2 - 4;
            }
            if (((u32)(DS_FIELD_R(u16, base2, 0x14E) << 30) >> 31) == 1) {
                func_020286dc(arg0_va, 0);
                {
                    ds_ptr b2 = DS_FIELD_R(ds_ptr, arg0_va, 0);
                    if (DS_FIELD_R(ds_ptr, arg0_va, 0) != 0) {
                        b2 = b2 - 4;
                    }
                    func_02029468((s32)b2);
                }
                {
                    ds_ptr b3 = DS_FIELD_R(ds_ptr, arg0_va, 0);
                    if (DS_FIELD_R(ds_ptr, arg0_va, 0) != 0) {
                        b3 = b3 - 4;
                    }
                    DS_FIELD_W(u8, b3, 0x5D6, 0);
                }
                {
                    link = DS_FIELD_R(ds_ptr, arg0_va, 0);
                    if (link != 0) {
                        var_r2 = 0;
                        cur    = DS_FIELD_R(ds_ptr, link, 0);
                        if (cur != arg0_va) {
                            do {
                                link = cur + 4;
                                cur  = DS_FIELD_R(ds_ptr, cur, 4);
                            } while (cur != arg0_va);
                        }
                        DS_FIELD_W(ds_ptr, link, 0, DS_FIELD_R(ds_ptr, arg0_va, 4));
                    } else {
                        var_r2 = 0;
                    }
                }
                if (var_r2 != 0) {
                    DS_FIELD_W(ds_ptr, arg0_va, 0, var_r2);
                    DS_FIELD_W(ds_ptr, arg0_va, 4, DS_FIELD_R(ds_ptr, var_r2, 0));
                    DS_FIELD_W(ds_ptr, var_r2, 0, arg0_va);
                } else {
                    DS_FIELD_W(ds_ptr, arg0_va, 0, 0);
                    DS_FIELD_W(ds_ptr, arg0_va, 4, 0);
                }
            } else {
                DS_FIELD_W(s32, arg0_va, 8, DS_FIELD_R(s32, arg0_va, 8) - 1);
                if (DS_FIELD_R(s32, arg0_va, 8) > 0) {
                    return;
                }
                DS_FIELD_W(s32, arg0_va, 8, 2);
                {
                    ds_ptr b4 = DS_FIELD_R(ds_ptr, arg0_va, 0);
                    if (DS_FIELD_R(ds_ptr, arg0_va, 0) != 0) {
                        b4 = b4 - 4;
                    }
                    func_020286dc(arg0_va, DS_FIELD_R(u16, b4, 0x180) != 17);
                }
            }
        }
    }
}
