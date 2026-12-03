/* Converted from lsw2-cpp (func_020b938c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 value;
    u16 pad;} Entry;

void func_020b938c(s32 a0) {
    u32 i     = 0;
    u32 count = *(u16 *) (DS_ADDR(data_02100a74) + a0 * 4);
    u32 off   = *(u16 *) (DS_ADDR(data_02100a76) + a0 * 4);
    while (i < count) {
        func_020ba8d0(DS_ADDR(data_02100d98)[off + i].value);
        i++;
    }
}
