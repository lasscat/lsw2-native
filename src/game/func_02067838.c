/* Converted from lsw2-cpp (func_02067838) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    ds_ptr f0;
    ds_ptr f4;} Elem;

typedef ds_ptr (*Fn)(ds_ptr, u8, u16);

void func_02067838(ds_ptr arg0, s32 arg1) {
    Elem *elem;
    ds_ptr obj;
    ds_ptr result;
    ds_ptr fn_va;
    s32 idx;

    idx  = arg1 - 1;
    elem = DS_PTR(Elem, DS_FIELD_R(ds_ptr, arg0, 0) + (u32) idx * 8u);
    if (elem->f0 != 0u) {
        return;
    }
    if (func_02096b0c(DS_ADDR(data_0210930c), DS_FIELD_R(u8, arg0, 4), arg1 & 0xff) != 0) {
        return;
    }
    if (func_020aaa08(game_camera_get(), DS_FIELD_R(u8, arg0, 4), arg1 & 0xff) != 0) {
        return;
    }
    obj = elem->f4;
    fn_va = DS_FIELD_R(ds_ptr, DS_ADDR(data_020ed5cc), (u32) DS_FIELD_R(u8, obj, 6) * 4u);
    /* ARM: cmp r3,#0 ; popeq - null check the function-pointer address. */
    if (fn_va == 0u) {
        return;
    }
    /* ARM: blx r3 - indirect call through a ds_ptr function pointer. */
    result = DS_ICALL(fn_va, Fn, obj, DS_FIELD_R(u8, arg0, 4), (u16) (idx + 1));
    elem->f0 = result;
    if (result == 0u) {
        return;
    }
    /* ARM: ldr r2,[r0,r4,lsl#3] (the blx result), then strb [r2,#0x88]. */
    DS_FIELD_W(u8, result, 0x88, DS_FIELD_R(u8, arg0, 4));
    DS_FIELD_W(u8, result, 0x89, (u8) (idx + 1));
    if (DS_FIELD_R(u8, arg0, 6) != 0) {
        DS_FIELD_W(u8, arg0, 6, 1);
    }
}
