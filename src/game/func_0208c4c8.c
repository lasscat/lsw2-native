/* Converted from lsw2-cpp (func_0208c4c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} UnkVal;

s32 func_0208c4c8(ds_ptr arg0_va, s32 arg1) {
    u8 *arg0 = (arg0_va != 0u) ? DS_PTR(u8, arg0_va) : NULL;
    UnkVal md;
    s32 result;
    u32 i;
    ds_ptr tbl;

    result = 0;
    for (i = 0; i < 2; i++) {
        if (arg0[i * 4 + 0xC] == 0) {
            continue;
        }
        if (i == 0 && arg0[i * 4 + 0xD] != 0) {
            md.v = 0xE000;
            tbl = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c) + ((u32)DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A) << 2), 0x4C);
            if (func_0201eec4(tbl + 0xB0, arg0_va, md.v) != 0) {
                arg0[i * 4 + 0xD] = 10;
            }
        }
        arg0[i * 4 + 0xD]--;
        if (arg0[i * 4 + 0xD] == 0) {
            if (i == 0) {
                result = 1;
            }
            func_0208c588(arg0_va, i, arg1);
        }
    }
    return result;
}
