/* Converted from lsw2-cpp (func_0207e460) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Part {
    s32 pad0[2];
    u32 flags;
    u8 pad1[0xC];
    u8 mode_a;
    u8 mode_b;} Part;

typedef struct Pair {
    u8 pad[0x20];
    ds_ptr left;
    ds_ptr right;} Pair;

typedef struct Menu {
    s32 pad0[2];
    ds_ptr obj8;
    ds_ptr objC;
    ds_ptr obj10;
    ds_ptr pair;
    u8 pad1[0xF];
    u8 state;
    u8 pad2[0x10];
    ds_ptr extra;} Menu;

enum {
    PART_FLAG_ENABLE     = 0x1,
    PART_FLAG_HIDE_EXTRA = 0x2,
    PART_FLAG_LOCK       = 0x8,
    PART_MODE            = 3,
    MENU_STATE_READY     = 0xF,
};

/* Menu state setup: enables the two list entries (items 8 and 9), then sets up the
    0x8c,0x80 widget and the span from the DS_ADDR(data_02104d94) range. Names guessed from callers. */
void func_0207e460(ds_ptr menu_va) {
    s32 first;
    s32 last;
    ds_ptr l;
    ds_ptr r;
    ds_ptr pair_va;

    if (DS_FIELD_R(ds_ptr, menu_va, 0x38) != 0u) {
        ds_ptr extra_va = DS_FIELD_R(ds_ptr, menu_va, 0x38);
        DS_FIELD_W(u32, extra_va, 8, DS_FIELD_R(u32, extra_va, 8) | PART_FLAG_HIDE_EXTRA);
    }
    func_0205365c(DS_FIELD_R(ds_ptr, menu_va, 0x10), 0);
    func_0205ea38((s32)(menu_va + 0x14u), 0);
    pair_va = DS_FIELD_R(ds_ptr, menu_va, 0x14);
    l       = DS_FIELD_R(ds_ptr, pair_va, 0x20);
    DS_FIELD_W(u32, l, 8, DS_FIELD_R(u32, l, 8) | PART_FLAG_ENABLE);
    pair_va = DS_FIELD_R(ds_ptr, menu_va, 0x14);
    r       = DS_FIELD_R(ds_ptr, pair_va, 0x24);
    DS_FIELD_W(u32, r, 8, DS_FIELD_R(u32, r, 8) | PART_FLAG_ENABLE);
    pair_va = DS_FIELD_R(ds_ptr, menu_va, 0x14);
    l       = DS_FIELD_R(ds_ptr, pair_va, 0x20);
    DS_FIELD_W(u8, l, 0x18, PART_MODE);
    DS_FIELD_W(u8, l, 0x19, PART_MODE);
    pair_va = DS_FIELD_R(ds_ptr, menu_va, 0x14);
    r       = DS_FIELD_R(ds_ptr, pair_va, 0x24);
    DS_FIELD_W(u8, r, 0x18, PART_MODE);
    DS_FIELD_W(u8, r, 0x19, PART_MODE);
    pair_va = DS_FIELD_R(ds_ptr, menu_va, 0x14);
    l       = DS_FIELD_R(ds_ptr, pair_va, 0x20);
    DS_FIELD_W(u32, l, 8, DS_FIELD_R(u32, l, 8) | PART_FLAG_LOCK);
    pair_va = DS_FIELD_R(ds_ptr, menu_va, 0x14);
    r       = DS_FIELD_R(ds_ptr, pair_va, 0x24);
    DS_FIELD_W(u32, r, 8, DS_FIELD_R(u32, r, 8) | PART_FLAG_LOCK);
    func_0206574c(DS_FIELD_R(ds_ptr, menu_va, 0xC), 9, -2);
    func_02065be8(DS_FIELD_R(ds_ptr, menu_va, 0xC), 0x8C, 0x80, 0x3C, game_text_decode_string(0x156), 1);
    func_0206574c(DS_FIELD_R(ds_ptr, menu_va, 0x8), 6, -2);
    first = game_save_get_level_studs(DS_ADDR(data_02104d94));
    last  = game_save_get_studs(DS_ADDR(data_02104d94));
    func_0207ed20(menu_va, last - first, last);
    DS_FIELD_W(u8, menu_va, 0x27, MENU_STATE_READY);
}
