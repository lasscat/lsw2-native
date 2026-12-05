/* Converted from lsw2-cpp (func_0209eadc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* The vtable of the class destroyed here lives in the ROM data; only its
 * address point is referenced (DS_ADDR(data_020ffb64)); no vtable is emitted.
 * The five children at +0x18 and the child at +0x14 are released through the
 * second vtable slot (0x04) of their own class. */
/* Lowered decl-only C++ vtable classes Child / Owner9EADC to DS_VCALL */

ds_ptr func_0209eadc(ds_ptr obj) {
    ds_ptr mark = ds_stack_mark();
    u32 i;

    DS_FIELD_W(ds_ptr, obj, 0x0, DS_ADDR(data_020ffb64));

    for (i = 0; i < 5; i++) {
        ds_ptr child = DS_FIELD_R(ds_ptr, (ds_ptr)((u32)obj + (u32)i * 4u), 0x18);
        if (child != 0) {
            DS_VCALL(child, 0x4u, void (*)(ds_ptr), child);
        }
    }

    ds_ptr child14 = DS_FIELD_R(ds_ptr, obj, 0x14);
    if (child14 != 0) {
        DS_VCALL(child14, 0x4u, void (*)(ds_ptr), child14);
    }

    func_02053f24(DS_ADDR(data_02101b98), 0);
    func_020536a8(DS_FIELD_R(ds_ptr, obj, 0xc), 0);

    /* strh field_10 into a 4-byte scratch slot, then reload it with a word
       load before passing it to func_0205353c (its u16 param takes the low half). */
    ds_ptr tmp = ds_stack_alloc(4);
    DS_FIELD_W(u16, tmp, 0, DS_FIELD_R(u16, obj, 0x10));
    func_0205353c(DS_FIELD_R(ds_ptr, obj, 0xc), (u16)DS_FIELD_R(u32, tmp, 0));

    func_02053ff8(DS_ADDR(data_02101b98), 1, 1);
    func_02054080(DS_ADDR(data_02101b98), 0, 0);
    func_02088198(DS_FIELD_R(ds_ptr, obj, 0x4));
    func_0205e84c((s32)obj);

    ds_stack_restore(mark);
    return obj;
}
