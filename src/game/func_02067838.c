/* Converted from lsw2-cpp (func_02067838) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    ds_ptr f0;
    ds_ptr f4;} Elem;

void func_02067838(ds_ptr arg0, s32 arg1) {
    void *obj;
    s32 idx;
    void *(*fn)(void *, u8, u16);

    idx = arg1 - 1;
    if (DS_FIELD_R(ds_ptr, arg0, 0)[idx].f0 != 0) {
        return;
    }
    if (func_02096b0c(DS_ADDR(data_0210930c), DS_FIELD_R(u8, arg0, 4), arg1) != 0) {
        return;
    }
    if (func_020aaa08(func_020aaeb4(), DS_FIELD_R(u8, arg0, 4), arg1) != 0) {
        return;
    }
    obj = DS_FIELD_R(ds_ptr, arg0, 0)[idx].f4;
    fn  = ((void **) DS_ADDR(data_020ed5cc))[DS_FIELD_R(u8, obj, 6)];
    if (fn == 0) {
        return;
    }
    DS_FIELD_R(ds_ptr, arg0, 0)[idx].f0 = fn(obj, DS_FIELD_R(u8, arg0, 4), (u16) (idx + 1));
    if (DS_FIELD_R(ds_ptr, arg0, 0)[idx].f0 == 0) {
        return;
    }
    DS_FIELD_W(u8, DS_FIELD_R(ds_ptr, arg0, 0)[idx].f0, 0x88, DS_FIELD_R(u8, arg0, 4));
    DS_FIELD_W(u8, DS_FIELD_R(ds_ptr, arg0, 0)[idx].f0, 0x89, (u8) (idx + 1));
    if (DS_FIELD_R(u8, arg0, 6) != 0) {
        DS_FIELD_W(u8, arg0, 6, 1);
    }
}
