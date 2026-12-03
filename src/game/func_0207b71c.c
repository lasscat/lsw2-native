/* Converted from lsw2-cpp (func_0207b71c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Initializes a factory-created object for type 0xB or 0xC, including its
 * embedded records; the type selects the byte at offset 0xDD. */
ds_ptr func_0207b71c(ds_ptr object, s32 type_id, s32 arg2, s32 arg3, s32 arg4) {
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
    func_0206d0d8(object + 0x28, 1);
    DS_FIELD_W(ds_ptr, object, 0, DS_ADDR(data_020ff144));
    DS_FIELD_W(ds_ptr, object, 0x28, DS_ADDR(data_020ff168));
    func_020534e0(object + 0x30);
    func_0206549c(object + 0x38);
    func_0206549c(object + 0x68);
    func_0206d4d0(object + 0x98, 1, 1, 2, 3);
    DS_FIELD_W(s8, object, 0xDC, 4);
    DS_FIELD_W(s8, object, 0xDD, 2);
    DS_FIELD_W(s8, object, 0xDE, 2);
    DS_FIELD_W(s8, object, 0xDF, 2);
    DS_FIELD_W(s8, object, 0xE0, 0xA);
    if (type_id == 0xB) {
        DS_FIELD_W(s8, object, 0xDD, 0);
    } else if (type_id == 0xC) {
        DS_FIELD_W(s8, object, 0xDD, 1);
    }
    return object;
}
