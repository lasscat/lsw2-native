/* Converted from lsw2-cpp (func_020872b4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020872b4 (220 bytes).
 * Names and types are inferred from the binary.
 */
/* Initializes the factory-created type 0x30 object, its embedded records,
 * and the nested component at offset 0xE8. */
ds_ptr func_020872b4(ds_ptr object, s32 type_id, s32 arg2, s32 arg3, s32 arg4) {
    DS_FIELD_W(ds_ptr, object, 0, DS_ADDR(data_020fe6d0));
    DS_FIELD_W(s32, object, 4, type_id);
    DS_FIELD_W(s32, object, 8, arg2);
    DS_FIELD_W(s32, object, 0xC, arg3);
    DS_FIELD_W(s32, object, 0x10, arg4);
    DS_FIELD_W(s32, object, 0x14, 0);
    DS_FIELD_W(s32, object, 0x18, 0);
    DS_FIELD_W(s32, object, 0x1C, 0);
    DS_FIELD_W(s32, object, 0x20, 0);
    DS_FIELD_W(s32, object, 0x24, 0);
    DS_FIELD_W(ds_ptr, object, 0, DS_ADDR(data_020ff414));
    func_020534e0(object + 0x28);
    func_020534e0(object + 0x30);
    func_0206549c(object + 0x38);
    func_0206549c(object + 0x68);
    func_0206d4d0(object + 0x98, 1, 3, 2, 1);
    DS_FIELD_W(s32, object, 0xC4, 0);
    DS_FIELD_W(s8, object, 0xC8, 0);
    DS_FIELD_W(s8, object, 0xC9, 0);
    DS_FIELD_W(s8, object, 0xCA, 0);
    DS_FIELD_W(s8, object, 0xCB, 0);
    DS_FIELD_W(s8, object, 0xCC, 0);
    DS_FIELD_W(s8, object, 0xCD, 0);
    DS_FIELD_W(s8, object, 0xCE, 0);
    DS_FIELD_W(u8, object, 0xCF, 0xFF);
    DS_FIELD_W(s32, object, 0xD0, 0);
    DS_FIELD_W(s32, object, 0xD4, 0);
    DS_FIELD_W(s32, object, 0xD8, 0);
    DS_FIELD_W(s32, object, 0xDC, 0);
    DS_FIELD_W(s32, object, 0xE0, 0);
    DS_FIELD_W(s32, object, 0xE4, 1);
    func_020882bc(object + 0xE8);
    return object;
}
