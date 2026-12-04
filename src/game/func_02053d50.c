/* Converted from lsw2-cpp (func_02053d50) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 data[0xE0];} Elem;
void func_02053d50(ds_ptr arg0_va) {
    s32 *arg0 = (arg0_va != 0u) ? DS_PTR(s32, arg0_va) : NULL;
    s32 i;
    for (i = 0; i < 4; i++) {
        func_020531fc(DS_ADDR(data_02101bb8)
                      + (u32)(*arg0) * (u32)sizeof(Elem)
                      + (u32)i * 0x38u);
    }
}
