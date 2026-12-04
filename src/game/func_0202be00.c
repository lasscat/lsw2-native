/* Converted from lsw2-cpp (func_0202be00) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 unk_0;
    s32 unk_4;
    u8 unk_8[4];
    u8 unk_c;
    u8 unk_d;
    u8 unk_e;
    u8 unk_f;} Object;

void func_0202be00(ds_ptr obj_va) {
    Object *obj = (obj_va != 0u) ? DS_PTR(Object, obj_va) : NULL;
    ds_ptr row = DS_FIELD_R(ds_ptr, DS_ADDR(data_020ece94), (u32)obj->unk_e << 2);
    u8 value = DS_FIELD_R(u8, row, obj->unk_f);

    if (value == 5) {
        obj->unk_c |= 1;
    } else {
        func_02004b78(obj->unk_4, value);
        obj->unk_f++;
    }
}
