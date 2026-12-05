/* Converted from lsw2-cpp (func_02075018) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02075018 (76 bytes).
 * Names and types are inferred from the binary.
 */

typedef struct {
    ds_ptr items;
    s32 count;} List;

void func_02075018(ds_ptr arg0) {
    volatile u8 tmp;
    ds_ptr p   = DS_FIELD_R(ds_ptr, arg0, 0x00);
    s32 size   = DS_FIELD_R(s32, arg0, 0x04);
    ds_ptr end = (ds_ptr) ((u32) p + ((u32) size << 2));

    while (p != end) {
        func_0205e84c(DS_FIELD_R(s32, p, 0x00));
        p    = (ds_ptr) ((u32) p + 4u);
        size = DS_FIELD_R(s32, arg0, 0x04);
        end  = (ds_ptr) ((u32) DS_FIELD_R(ds_ptr, arg0, 0x00) + ((u32) size << 2));
    }
    tmp = 0;
    DS_FIELD_W(s32, arg0, 0x04, DS_FIELD_R(s32, arg0, 0x04) - size - tmp);
}
