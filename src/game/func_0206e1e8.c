/* Converted from lsw2-cpp (func_0206e1e8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Initialize the 0x2C-byte object created by func_02087a54: install its
 * data-backed type pointer, copy the wrapper's object references and values,
 * derive a membership byte from the feature-bit table, then initialize and
 * enable its associated graphics resource. */
ds_ptr func_0206e1e8(ds_ptr node, s32 arg1, s32 arg2, s32 arg3, s32 feature_bit_index, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    DS_FIELD_W(ds_ptr, node, 0, DS_ADDR(data_020fe77c));
    DS_FIELD_W(s32, node, 4, arg1);
    DS_FIELD_W(s16, node, 8, 0);
    DS_FIELD_W(ds_ptr, node, 0, DS_ADDR(data_020fe938));
    DS_FIELD_W(s32, node, 0xC, arg3);
    DS_FIELD_W(s32, node, 0x10, arg2);
    DS_FIELD_W(s32, node, 0x14, feature_bit_index);
    DS_FIELD_W(s32, node, 0x18, arg5);
    DS_FIELD_W(s32, node, 0x1C, arg6);
    DS_FIELD_W(s32, node, 0x20, 0x8C);
    DS_FIELD_W(s8, node, 0x25, 0);
    DS_FIELD_W(s8, node, 0x29, (s8) arg7);
    DS_FIELD_W(s8, node, 0x2A, (s8) arg8);
    DS_FIELD_W(s8, node, 0x28, 3);
    DS_FIELD_W(s8, node, 0x24, func_02086f20(DS_ADDR(data_02104d90), DS_FIELD_R(s32, node, 0x14)));
    func_0206e2a0(node);
    func_020536a8(DS_FIELD_R(s32, node, 0x10), 1);
    return node;
}
