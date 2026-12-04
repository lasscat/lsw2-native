/* Converted from lsw2-cpp (func_0206b868) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad00[0xC];
    s32 field_0C[2];
    u16 field_14;
    u16 field_16;
    u8 pad18[8];} Slot;

void func_0206b868(ds_ptr slots_va, s32 index) {
    ds_ptr slot = slots_va + (u32) index * 0x20;
    u16 idx;
    s32 dst;

    idx = DS_FIELD_R(u16, slot, 0x16);
    func_02053c98((s32) (slot + 0xC), (s32) idx, 0);
    dst = func_02053b50(slot + 0xC);
    func_0205e6e0((s32) (dst + (s32) ((u16) (idx + 1) << 5)), func_0205ab58(0x1465), 0x6C0);
    func_02055b04(0x1466, (s32) (DS_FIELD_R(u16, slot, 0x14) << 4), 0x10, index);
    func_02055b04(0x1466, (s32) ((DS_FIELD_R(u16, slot, 0x14) + 1) << 4), 0x10, index);
    func_02055b24(0x8F9, 0x24, (s32) ((DS_FIELD_R(u16, slot, 0x14) << 4) + 1), 3, index);
}
