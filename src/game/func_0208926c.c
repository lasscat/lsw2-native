/* Converted from lsw2-cpp (func_0208926c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0208926c(ds_ptr self) {
    s32 idx;
    ds_ptr foo;
    ds_ptr node;
    ds_ptr bar;
    u16 count = 0;
    const u32 mask = 0x802u;

    DS_UNUSED(self);

    idx = DS_GLOBAL(s32, data_027e02a4);
    foo = DS_ADDR(data_021019f4) + (u32)idx * 0x38u;
    node = DS_FIELD_R(ds_ptr, foo, 4);
    if (node != 0) {
        do {
            ds_ptr obj = DS_FIELD_R(ds_ptr, node, 0);
            if (obj != 0) {
                if ((DS_FIELD_R(u16, obj, 0x0C) & 7u) != 0u &&
                    DS_FIELD_R(u8, obj, 0x89) != 0u) {
                    if ((DS_FIELD_R(u32, obj, 0x08) & mask) == 0u) {
                        count += 1u;
                    }
                }
            }
            node = DS_FIELD_R(ds_ptr, node, 4);
        } while (node != 0);
    }

    bar = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68);
    node = DS_FIELD_R(ds_ptr, bar, 0x394);
    if (node != 0) {
        do {
            ds_ptr obj = DS_FIELD_R(ds_ptr, node, 0);
            if (obj != 0) {
                if (DS_FIELD_R(u8, obj, 0x89) != 0u) {
                    if ((DS_FIELD_R(u32, obj, 0x08) & mask) == 0u) {
                        count += 1u;
                    }
                }
            }
            node = DS_FIELD_R(ds_ptr, node, 4);
        } while (node != 0);
    }

    return (s32)count;
}
