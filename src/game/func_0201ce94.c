/* Converted from lsw2-cpp (func_0201ce94) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Pool at DS_ADDR(data_021019f4): 0x38-byte objects; DS_GLOBAL(s32,
 * data_027e02a4) is the current index. The argument is an array of 8 ds_ptr
 * slots. Partial interface: only the virtuals at slots 0x08 and 0x04 are
 * observed; their vtables live in ROM. */

void func_0201ce94(ds_ptr arr) {
    for (u32 i = 0; i < 8; i++) {
        ds_ptr elem = DS_FIELD_R(ds_ptr, arr, i * 0x4u);
        if (elem != 0) {
            s32 idx = DS_GLOBAL(s32, data_027e02a4);
            ds_ptr ent = DS_ADDR(data_021019f4) + (u32) idx * 0x38u;
            DS_VCALL(ent, 0x08u, void (*)(ds_ptr, ds_ptr), ent, elem);
            elem = DS_FIELD_R(ds_ptr, arr, i * 0x4u);
            if (elem != 0) {
                DS_VCALL(elem, 0x04u, void (*)(ds_ptr), elem);
            }
            DS_FIELD_W(ds_ptr, arr, i * 0x4u, 0);
        }
    }
}
