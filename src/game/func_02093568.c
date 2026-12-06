/* Converted from lsw2-cpp (func_02093568) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02093568 (144 bytes).
 * Names and types are inferred from the binary.
 */

/* Looks for the closest entry of the table at arg1 and stores the distance in
 * *arg0; the entry found is stored in *arg3 when arg3 is not NULL.
 * The table entries are 4 bytes apart and the pointer of entry i is at byte
 * offset 0x4C + 4 * i. The number of entries is DS_GLOBAL(s32, data_021027f8)[0x29]. */
void func_02093568(ds_ptr arg0_va, s32 arg1, ds_ptr arg2, ds_ptr arg3_va) {
    s32 *arg0 = (arg0_va != 0u) ? DS_PTR(s32, arg0_va) : NULL;
    s32 *arg3 = (arg3_va != 0u) ? DS_PTR(s32, arg3_va) : NULL;
    ds_ptr mark     = ds_stack_mark();
    ds_ptr local_va = ds_stack_alloc((u32) sizeof(u32));
    u32 i;
    u32 count = DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x29);

    *DS_PTR(u32, local_va) = 0u;
    *arg0 = 0;
    if (arg3 != 0) {
        *arg3 = 0;
    }
    for (i = 0; i < count; i++) {
        ds_ptr entry = (ds_ptr)((u32)arg1 + ((u32)i << 2));
        ds_ptr v = DS_FIELD_R(ds_ptr, entry, 0x4C);
        if (v != 0) {
            func_02007eb4(local_va, arg2, (ds_ptr)((u32)v + 0xB0U));
            *arg0 = (s32)*DS_PTR(u32, local_va);
            if (arg3 != 0) {
                *arg3 = (s32)DS_FIELD_R(ds_ptr, entry, 0x4C);
            }
        }
    }
    ds_stack_restore(mark);
}
