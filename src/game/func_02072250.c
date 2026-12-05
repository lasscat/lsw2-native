/* Converted from lsw2-cpp (func_02072250) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    CACHE_SLOT_MASK  = 0x2,   /* u16 in DS_ADDR(data_02104d2c): mask the list was last built for */
    CACHE_SLOT_COUNT = 0x6,  /* u8 in DS_ADDR(data_02104d2c): slots listed by that build */
    SLOT_ARG_FIRST   = 0x141,  /* second func_02065be8 argument for slot 0 */
    SLOT_ARG_STEP    = 0x2d,    /* added per slot index */
    SLOT_NAME        = 0x51,        /* name buffer of slot 0 in *DS_GLOBAL(ds_ptr, data_02107860) */
    SLOT_STRIDE      = 0x18,      /* bytes between slot records */
};

/*
 * Rebuild the per-slot name list shown through the object at arg0 + 0x64, but only when the slot
 * bitmap changed. The bitmap comes from func_020b01cc(0); bit 0 (the local console) is always
 * forced on, and bit i selects slot i. The result is cached in DS_ADDR(data_02104d2c) (mask at +2, count at
 * +6); an unchanged mask returns the cached count without touching anything.
 *
 * For each listed slot the name is stored into the slot record (func_0209bd08 copies `len` bytes to
 * *DS_GLOBAL(ds_ptr, data_02107860) + 0x51 + slot * 0x18): slot 0 takes the console owner's name from OS_GetOwnerInfo,
 * other slots take the name of child `slot` from MB_CommGetChildUser. A slot whose stored name is
 * empty is not drawn and clears the cached mask, so the next call rebuilds the list again.
 * Otherwise the slot is passed to func_02065be8 with its s16 pair from DS_ADDR(data_020ee008) and a value
 * that steps by 0x2d per slot (role of that value and of the pair not established).
 * Returns the number of listed slots, drawn or not.
 *
 * Unknown: what func_02072404 does when only the local console is present, and what the setup
 * calls on arg0 + 0x28 / arg0 + 0x64 configure. The global pointer at data_02107860 holds the
 * DS address of the slot records, mirroring the original register assignment.
 */
u8 func_02072250(ds_ptr arg0) {
    u16 slot_arg;
    u8 count;
    s32 i;
    u32 mask;
    ds_ptr owner_mark;
    ds_ptr owner_va;
    u8 *owner;

    slot_arg = SLOT_ARG_FIRST;
    mask     = func_020b01cc(0) | 1;
    mask &= 0xffff;
    if (DS_FIELD_R(u16, DS_ADDR(data_02104d2c), CACHE_SLOT_MASK) == mask) {
        return DS_FIELD_R(u8, DS_ADDR(data_02104d2c), CACHE_SLOT_COUNT);
    }
    if (mask == 1) {
        func_02072404(arg0, 1);
    }
    DS_FIELD_W(u16, DS_ADDR(data_02104d2c), CACHE_SLOT_MASK, mask);
    func_02053c2c(arg0 + 0x28, 0, 4, 0x20, 0xD, 0);
    func_02065600(arg0 + 0x64, 3);
    func_0206574c(arg0 + 0x64, 9, -2);
    count = 0;
    owner_mark = ds_stack_mark();
    owner_va = ds_stack_alloc((u32)0x50);
    owner = DS_PTR(u8, owner_va);
    for (i = 0; i < func_02073044(); i++) {
        if (i == 0 || (mask & (1 << i))) {
            ds_ptr slots_va = DS_GLOBAL(ds_ptr, data_02107860);
            u8 *name;
            ds_ptr name_va;
            s16 slot;
            if (i == 0) {
                /* owner record: name at +4, its length (u16) at +0x18 */
                OS_GetOwnerInfo(owner_va);
                func_0209bd08((s32)slots_va, (u8) i, (s32)((u32)owner_va + (u32)4),
                              (u8) * (u16 *) (owner + 0x18));
            } else {
                /* child user record: length at +1, name at +2 */
                s32 user_va = MB_CommGetChildUser((u16) i);
                u8 *user = DS_PTR(u8, user_va);
                func_0209bd08((s32)slots_va, (u8) i, (s32)((u32)user_va + (u32)2), user[1]);
            }
            slot = (u8) i;
            name_va = (ds_ptr)((u32)slots_va + (u32)SLOT_NAME + (u32)slot * (u32)SLOT_STRIDE);
            name = DS_PTR(u8, name_va);
            if (*name != 0) {
                func_02065be8(arg0 + 0x64, slot_arg,
                              DS_FIELD_R(s16, DS_ADDR(data_020ee008), (u32)i * (u32)4),
                              DS_FIELD_R(s16, DS_ADDR(data_020ee008), (u32)i * (u32)4 + (u32)2),
                              name_va, 0);
            } else {
                DS_FIELD_W(u16, DS_ADDR(data_02104d2c), CACHE_SLOT_MASK, 0);
            }
            count++;
        }
        slot_arg = (u16) (slot_arg + SLOT_ARG_STEP);
    }
    DS_FIELD_W(u8, DS_ADDR(data_02104d2c), CACHE_SLOT_COUNT, count);
    ds_stack_restore(owner_mark);
    return count & 0xff;
}
