/* Converted from lsw2-cpp (func_0200b174) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Initializes the object, initializes three embedded 8-byte reference/list
 * entries through the two supplied callbacks, and stores five caller-provided
 * bytes at +0xF2..+0xF6. */
ds_ptr func_0200b174(ds_ptr object, s32 init_value, s8 byte_f3, s8 byte_f5, s32 value_f2, s32 value_f4, u8 byte_f6) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr initial_config = ds_stack_alloc(0x48);

    DS_FIELD_W(s32, initial_config, 0x24, 0);
    DS_FIELD_W(s32, initial_config, 0x28, 0);
    DS_FIELD_W(s32, initial_config, 0x2C, 0);
    DS_FIELD_W(s32, initial_config, 0x30, 0x1000);
    DS_FIELD_W(s32, initial_config, 0x34, 0x1000);
    DS_FIELD_W(s32, initial_config, 0x38, 0x1000);
    DS_FIELD_W(u16, initial_config, 0x3C, 0);
    DS_FIELD_W(u16, initial_config, 0x3E, 0);
    DS_FIELD_W(u16, initial_config, 0x40, 0);
    DS_FIELD_W(s8, initial_config, 0x44, 1);
    DS_FIELD_W(s8, initial_config, 0x45, 1);
    func_02017908(object, 0x80, init_value, (s32)initial_config);
    DS_FIELD_W(ds_ptr, object, 0, DS_ADDR(data_020fcd70));
    DS_FIELD_W(s32, object, 0xD4, 0);
    func_020e46bc(object + 0xD8, 3, 8, DS_ADDR(func_0200b23c), DS_ADDR(func_0200b24c));
    DS_FIELD_W(s16, object, 0xF0, 0);
    DS_FIELD_W(s8, object, 0xF2, (s8) value_f2);
    DS_FIELD_W(s8, object, 0xF3, byte_f3);
    DS_FIELD_W(s8, object, 0xF4, (s8) value_f4);
    DS_FIELD_W(s8, object, 0xF5, byte_f5);
    DS_FIELD_W(u8, object, 0xF6, byte_f6);
    ds_stack_restore(mark);
    return object;
}
