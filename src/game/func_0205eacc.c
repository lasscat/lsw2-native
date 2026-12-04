/* Converted from lsw2-cpp (func_0205eacc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
    u8 pad[0x29];
    u16 f2a;
    u16 f2c;} Data;

typedef struct {
    u8 pad00[8];
    u32 f8;
    u8 pad0c[0x40];
    u32 f4c_lo : 12;
    u32 f4c_x : 16;
    u32 f4c_hi : 4;
    s32 f50;} Item;

typedef struct {
    ds_ptr items;} List;

s32 func_0205eacc(ds_ptr list_va, u32 count, s32 w, s32 h) {
    List *list = (list_va != 0u) ? DS_PTR(List, list_va) : NULL;
    u32 i;
    if (DS_GLOBAL(Data, data_021044a4).b4) {
        u16 x = DS_GLOBAL(Data, data_021044a4).f2a;
        u16 y = DS_GLOBAL(Data, data_021044a4).f2c;
        ds_ptr items_base = list->items;
        for (i = 0; i < count; i++) {
            ds_ptr item = DS_FIELD_R(ds_ptr, items_base, (u32)i * 4U);
            if ((DS_FIELD_R(u32, item, 8) & 1) == 1) {
                ds_ptr item2 = DS_FIELD_R(ds_ptr, items_base, (u32)i * 4U);
                u16 by = (u16)(DS_FIELD_R(s32, item2, 0x50) >> 12);
                u32 ix = DS_FIELD_R(u32, item2, 0x4C) >> 12;
                if (x >= ix && x < (s32)(ix + (u32)w) && y >= by && y < by + h) {
                    return (s32)i;
                }
            }
        }
    }
    return -1;
}
