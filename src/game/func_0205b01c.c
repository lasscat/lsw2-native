/* Converted from lsw2-cpp (func_0205b01c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* The 32 bit word at offset 8 of the payload object is a packed field:
 *   bits 0..15  key
 *   bits 16..22 counter
 *   bit  23     flag A
 *   bit  24     flag B
 *   bits 25..31 unused
 */
typedef struct {
    u32 key : 16;
    u32 cnt : 7;
    u32 flagA : 1;
    u32 flagB : 1;
    u32 rest : 7;} Packed;

/* func_0205b01c (0x0205b01c, 204 bytes)
 *
 * Looks the key up in the tree rooted at a0 with func_0205af6c, which
 * returns the matching node or a0 + 4 when the key is absent.  When the key
 * is already present the function returns without doing anything, otherwise
 * it allocates a 12 byte payload, fills it in and links it into the tree.
 */
void func_0205b01c(s32 a0, u16 a1, s32 a2, s32 a3, s32 a4) {
    ds_ptr mark;
    ds_ptr found_slot;
    ds_ptr a1_slot;
    ds_ptr found;
    ds_ptr p;
    ds_ptr holder;
    Packed *w;
    u16 key;

    mark      = ds_stack_mark();
    found_slot = ds_stack_alloc(4);
    a1_slot   = ds_stack_alloc(4);
    DS_FIELD_W(u16, a1_slot, 0, a1);
    func_0205af6c(found_slot, (ds_ptr)a0, a1_slot);
    found = DS_FIELD_R(ds_ptr, found_slot, 0);
    if (found != (ds_ptr)((u32)a0 + 4)) {
        ds_stack_restore(mark);
        return;
    }
    p                      = func_0205e80c(0xc, 0, 4);
    w                      = DS_PTR(Packed, p + 8);
    key                    = DS_FIELD_R(u16, a1_slot, 0);
    w->key                 = key;
    w->flagA               = a2;
    w->flagB               = a3;
    DS_FIELD_W(u32, p, 0, a4);
    DS_FIELD_W(u32, p, 4, 0);
    if (a2 != 0) {
        w->cnt = 1;
    } else {
        w->cnt = 10;
    }
    holder = func_0205b0e8(a0, a1_slot);
    DS_FIELD_W(ds_ptr, holder, 4, p);
    ds_stack_restore(mark);
}
