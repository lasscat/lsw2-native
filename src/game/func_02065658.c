/* Converted from lsw2-cpp (func_02065658) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} H;

static inline H getH(ds_ptr p) {
    H result;
    result.v = (u16) func_02053a9c(p);
    return result;
}

void func_02065658(ds_ptr arg0, ds_ptr arg1) {
    H value0;
    H value1;
    H value2;
    s32 index;
    DS_FIELD_W(s32, arg0, 0x1C, func_02053b14(arg1));
    DS_FIELD_W(s32, arg0, 0x20, func_02053b50(arg1));
    if (func_02053964(arg1)) {
        value0                       = getH(arg1);
        index                        = ((u32) value0.v << 16) >> 30;
        DS_FIELD_W(s32, arg0, 0x24, 0x10 << index);
        DS_FIELD_W(s32, arg0, 0x28, 0x40);
        DS_FIELD_W(s32, arg0, 0x2C, 1);
    } else {
        DS_FIELD_W(s32, arg0, 0x24, 0x20);
        value1                       = getH(arg1);
        index                        = ((u32) value1.v << 24) >> 31;
        DS_FIELD_W(s32, arg0, 0x28, (index + 1) << 5);
        value2                       = getH(arg1);
        DS_FIELD_W(s32, arg0, 0x2C, ((u32) value2.v << 24) >> 31);
    }
}
