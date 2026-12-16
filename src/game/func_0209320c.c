/* Converted from lsw2-cpp (func_0209320c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0209320c (220 bytes).
 * Names and types are inferred from the binary.
 */
typedef struct {
    u16 value;
    u16 unk2;
    u32 data[3];} Entry;

typedef struct {
    u8 count;
    u8 unk1;
    u16 unk2;
    Entry entries[1];} Table;

typedef struct {
    u8 pad0[0x5C];
    ds_ptr table;
    u16 values[1];} Obj;

typedef struct {
    s32 unk0;
    s32 state;} State;

typedef struct {
    ds_ptr state;
    u8 pad4[0x84];} Manager;

static inline s32 GetManagerState(void) {
    ds_ptr st = *DS_PTR(ds_ptr, DS_ADDR(data_02102900));
    return st ? *DS_PTR(s32, st + 4u) : 0;
}

void func_0209320c(ds_ptr arg0) {
    s32 idx;
    u32 i;
    ds_ptr table;

    DS_FIELD_W(s32, arg0, 0x958, 0x1000);
    DS_FIELD_W(s32, arg0, 0x95C, 0x1000);
    DS_FIELD_W(s32, arg0, 0x960, 0);
    idx = game_world_get_level_id(arg0);
    if (idx >= 0x4A) {
        if (GetManagerState() == 0x11 || GetManagerState() == 0x33 || GetManagerState() == 9) {
            idx = 0x47;
        }
    }
    table = *DS_PTR(ds_ptr, DS_ADDR(data_020ff54c) + ((u32) idx << 2));
    DS_FIELD_W(ds_ptr, arg0, 0x5C, table);
    if (table != 0u) {
        u8 count = *DS_PTR(u8, table);
        for (i = 0; i < count; i++) {
            u16 value = *DS_PTR(u16, table + ((u32) i << 4) + 4u);
            DS_FIELD_W(u16, arg0, 0x60 + ((u32) i << 1), value);
        }
    }
}
