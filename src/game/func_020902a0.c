/* Converted from lsw2-cpp (func_020902a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Frozen ARM authority (jobs/func_020902a0/arm.txt), 0x020902a0 size 0x124:
 *   r9 = arg0 (sl), r10 = arg1 (sb), r8 = arg2 (flag).
 *   r5 = word [sb+4] (first node); node: [+0]=obj (word), [+4]=next (word).
 *   obj: [+8]=word with bit 2 tested, [+0xc]=halfword must be 4,
 *        [+0xe]=byte index (0xff skipped), [+0x1a8]=halfword |= 0x200.
 *   sl: [+0x3cc]=bit mask; embedded actor at sl+0x390 (vtable at +0).
 *   Literal pool (verified rtype-2 relocations):
 *     020903b8 -> data_02101a64 (0x02101a64), 020903bc -> data_021019f4 (0x021019f4)
 *     020903c0 -> data_021094ac (0x021094ac).
 *   bit set / flag==0: vcall slot 8 on DS_ADDR(data_021019f4) with arg obj;
 *       if (word[obj+8]&4)==4: vcall slot 8 on DS_ADDR(data_02101a64);
 *       word[obj+0x1a8] |= 0x200; func_0205d4c8(sb, node).
 *   bit clear / flag!=0: vcall slot 8 on (sl+0x390) with arg obj;
 *       if (word[obj+8]&4)==4: vcall slot 12 on DS_ADDR(data_02101a64);
 *       func_0205d4c8(sb, node); func_02055210(DS_ADDR(data_021094ac), obj).
 *   Link r6=[node+4] read before the body; node=r6 drives the loop tail.
 * No local buffer whose address is passed to a callee -> no scratch stack needed.
 */
void func_020902a0(ds_ptr sl, ds_ptr sb, s32 flag) {
    ds_ptr node;
    ds_ptr next;
    ds_ptr obj;
    ds_ptr actor;
    u32 mask;
    u8 idx;
    u16 attr;

    node = DS_FIELD_R(ds_ptr, sb, 0x4u);
    /* No extra early return: the frozen baseline enters the while loop directly
     * and the loop condition performs the null test (return count unchanged). */
    actor = DS_ADDR(data_02101a64);

    while (node != 0) {
        obj  = DS_FIELD_R(ds_ptr, node, 0x0u);
        next = DS_FIELD_R(ds_ptr, node, 0x4u);
        if (DS_FIELD_R(u16, obj, 0xcu) == 4) {
            idx = DS_FIELD_R(u8, obj, 0xeu);
            if (idx != 0xffu) {
                mask = DS_FIELD_R(u32, sl, 0x3ccu);
                if ((mask & (1u << idx)) != 0) {
                    if (flag == 0) {
                        DS_VCALL(DS_ADDR(data_021019f4), 0x8u,
                                 void (*)(ds_ptr, ds_ptr),
                                 DS_ADDR(data_021019f4), obj);
                        if ((DS_FIELD_R(u32, obj, 0x8u) & 4u) == 4u) {
                            DS_VCALL(actor, 0x8u, void (*)(ds_ptr, ds_ptr), actor, obj);
                        }
                        attr = DS_FIELD_R(u16, obj + 0x100u, 0xa8u);
                        DS_FIELD_W(u16, obj + 0x100u, 0xa8u, (u16)(attr | 0x200u));
                        func_0205d4c8(sb, node);
                    }
                } else {
                    if (flag != 0) {
                        ds_ptr embedded = sl + 0x390u;
                        DS_VCALL(embedded, 0x8u, void (*)(ds_ptr, ds_ptr), embedded, obj);
                        if ((DS_FIELD_R(u32, obj, 0x8u) & 4u) == 4u) {
                            DS_VCALL(actor, 0xcu, void (*)(ds_ptr, ds_ptr), actor, obj);
                        }
                        func_0205d4c8(sb, node);
                        func_02055210(DS_ADDR(data_021094ac), obj);
                    }
                }
            }
        }
        node = next;
    }
}
