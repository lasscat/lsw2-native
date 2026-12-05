/* Converted from lsw2-cpp (func_020b95f4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020b95f4 (248 bytes).
 * Names and types are inferred from the binary.
 */
/* Initialize and register a 0x1C-byte keyed record, sourcing its three-word
 * payload from the optional source or owner+0xB0. */
ds_ptr func_020b95f4(ds_ptr record, ds_ptr optionalWordSource, u16 catalogIndex, ds_ptr owner) {
    ds_ptr ownerWordSource;

    DS_FIELD_W(s32, record, 0, 0);
    DS_FIELD_W(s32, record, 4, 0);
    DS_FIELD_W(s32, record, 8, 0);
    if ((u32) DS_GLOBAL(u8, data_0210db20) > 0x19U) {
        return record;
    }
    DS_FIELD_W(u16, record, 0x18, catalogIndex);
    DS_FIELD_W(u8, record, 0x1A, 0U);
    DS_FIELD_W(s8, record, 0x1B, 0);
    DS_FIELD_W(s32, record, 0x14, -1);
    DS_FIELD_W(ds_ptr, record, 0xC, owner);
    DS_FIELD_W(s32, record, 0x10, 0);
    if (optionalWordSource != 0u) {
        if (record != optionalWordSource) {
            DS_FIELD_W(s32, record, 0, (s32) DS_FIELD_R(s32, optionalWordSource, 0));
            DS_FIELD_W(s32, record, 4, (s32) DS_FIELD_R(s32, optionalWordSource, 4));
            DS_FIELD_W(s32, record, 8, (s32) DS_FIELD_R(s32, optionalWordSource, 8));
        }
    } else {
        ownerWordSource = owner + 0xB0;
        if (record != ownerWordSource) {
            DS_FIELD_W(s32, record, 0, (s32) DS_FIELD_R(s32, ownerWordSource, 0));
            DS_FIELD_W(s32, record, 4, (s32) DS_FIELD_R(s32, ownerWordSource, 4));
            DS_FIELD_W(s32, record, 8, (s32) DS_FIELD_R(s32, ownerWordSource, 8));
        }
    }
    if (func_020b9360(catalogIndex) != 0) {
        DS_FIELD_W(u8, record, 0x1A, (u8) (DS_FIELD_R(u8, record, 0x1A) | 2));
        func_020b938c(DS_FIELD_R(u16, record, 0x18));
        DS_FIELD_W(u8, record, 0x1A, (u8) (DS_FIELD_R(u8, record, 0x1A) | 4));
    }
    DS_VCALL(DS_ADDR(data_0210db30), 0x08u, void (*)(ds_ptr, ds_ptr), DS_ADDR(data_0210db30), record);
    DS_GLOBAL(u8, data_0210db20) += 1;
    return record;
}
