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
        for (i = 0; i < count; i++) {
            if ((list->items[i]->f8 & 1) == 1) {
                u16 by = list->items[i]->f50 >> 12;
                if (x >= list->items[i]->f4c_x && x < (s32) (list->items[i]->f4c_x + w) && y >= by && y < by + h) {
                    return i;
                }
            }
        }
    }
    return -1;
}
