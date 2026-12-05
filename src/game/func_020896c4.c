/* Converted from lsw2-cpp (func_020896c4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Frozen ARM authority (jobs/func_020896c4/arm.txt), 0x020896c4 size 0x134:
 *   r0 = entries base (entries_va), r1 = count pointer (count_va), r2 = obj (obj_va).
 *   movs r4,r2 -> early return if obj==0.
 *   kind = halfword [obj+0xc]; skip if (kind&7)==0 or byte[obj+0x89]==0.
 *   flags = word [obj+8]; literal 020897f4 = 0x802 (plain constant, no relocation);
 *       skip if (flags & 0x802) != 0.
 *   idx = halfword [count_va+0]; entry = entries_va + idx*0x18 (mla, stride 0x18).
 *   entry.f10 = byte [obj+0x88]; entry.f11 = byte [obj+0x89]; entry.f12 = 0.
 *   Vec3 copy: three word loads [obj+0xb0 + {0,4,8}] -> [entry + {0,4,8}],
 *       skipped when entry == obj+0xb0 (self-assignment guard in the ARM).
 *   vcall slot 0x8  on obj: result word -> entry.ref (+0xc).
 *   entry.f14 (+0x14) = low byte of kind.
 *   if kind==4: vcall slot 0x5c on obj -> byte -> entry.f13 (+0x13).
 *   else if kind==2: sub = word [obj+0x5fc]; if sub==0 -> entry.f13=11,
 *       else entry.f13 = byte [sub+8].
 *   *count_va = halfword + 1.
 * No literal DS addresses or relocations; no local buffers passed as ds_ptr.
 */
void func_020896c4(ds_ptr entries_va, ds_ptr count_va, ds_ptr obj_va) {
    ds_ptr obj = obj_va;
    ds_ptr entry;
    ds_ptr src;
    ds_ptr sub;
    u16 kind;
    u16 idx;
    u8 ret8;

    if (obj == 0) {
        return;
    }
    kind = DS_FIELD_R(u16, obj, 0xcu);
    if ((kind & 7u) == 0 || DS_FIELD_R(u8, obj, 0x89u) == 0) {
        return;
    }
    if ((DS_FIELD_R(u32, obj, 0x8u) & 0x802u) != 0) {
        return;
    }

    idx = DS_FIELD_R(u16, count_va, 0x0u);
    entry = entries_va + (u32)idx * 0x18u;
    DS_FIELD_W(u8, entry, 0x10u, DS_FIELD_R(u8, obj, 0x88u));
    DS_FIELD_W(u8, entry, 0x11u, DS_FIELD_R(u8, obj, 0x89u));

    idx = DS_FIELD_R(u16, count_va, 0x0u);
    entry = entries_va + (u32)idx * 0x18u;
    DS_FIELD_W(u8, entry, 0x12u, 0);

    idx = DS_FIELD_R(u16, count_va, 0x0u);
    entry = entries_va + (u32)idx * 0x18u;
    src = obj + 0xb0u;
    if (entry != src) {
        DS_FIELD_W(u32, entry, 0x0u, DS_FIELD_R(u32, src, 0x0u));
        DS_FIELD_W(u32, entry, 0x4u, DS_FIELD_R(u32, src, 0x4u));
        DS_FIELD_W(u32, entry, 0x8u, DS_FIELD_R(u32, src, 0x8u));
    }

    DS_FIELD_W(u32, entry, 0xcu,
               DS_VCALL(obj, 0x8u, ds_ptr (*)(ds_ptr), obj));

    idx = DS_FIELD_R(u16, count_va, 0x0u);
    entry = entries_va + (u32)idx * 0x18u;
    DS_FIELD_W(u8, entry, 0x14u, (u8)DS_FIELD_R(u16, obj, 0xcu));

    if (DS_FIELD_R(u16, obj, 0xcu) == 4u) {
        ret8 = DS_VCALL(obj, 0x5cu, u8 (*)(ds_ptr), obj);
        idx = DS_FIELD_R(u16, count_va, 0x0u);
        entry = entries_va + (u32)idx * 0x18u;
        DS_FIELD_W(u8, entry, 0x13u, ret8);
    } else if (DS_FIELD_R(u16, obj, 0xcu) == 2u) {
        sub = DS_FIELD_R(ds_ptr, obj, 0x5fcu);
        if (sub == 0) {
            idx = DS_FIELD_R(u16, count_va, 0x0u);
            entry = entries_va + (u32)idx * 0x18u;
            DS_FIELD_W(u8, entry, 0x13u, 0xb);
        } else {
            ret8 = DS_FIELD_R(u8, sub, 0x8u);
            idx = DS_FIELD_R(u16, count_va, 0x0u);
            entry = entries_va + (u32)idx * 0x18u;
            DS_FIELD_W(u8, entry, 0x13u, ret8);
        }
    }

    DS_FIELD_W(u16, count_va, 0x0u, (u16)(DS_FIELD_R(u16, count_va, 0x0u) + 1u));
}
