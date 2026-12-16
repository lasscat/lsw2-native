/* Converted from lsw2-cpp (func_0206b3e4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad0[0xC];
    ds_ptr gfx;
    s32 unk10;
    u8 pad14[4];
    s32 selected;
    s32 base;
    u8 pad20[4];
    u32 count;
    u8 entries[0x25];
    u8 done;} Menu;

/* Redraws the row list of a menu object. When `first` is nonzero the
 * graphics state is set up and the base handle (field 0x1C) allocated.
 * Row `selected` is passed mode 3, the others mode 0. The first
 * two rows also clear three 0x20-wide strips; each row is placed 0x1E units
 * below the previous one, starting at 0x28. Row entries (12 bytes each) are
 * filled once, guarded by the `done` flag at 0x4D. */
void func_0206b3e4(ds_ptr self_va, s32 first) {
    Menu *self = (self_va != 0u) ? DS_PTR(Menu, self_va) : NULL;
    u16 ids[3];
    s32 h;
    u32 i;
    u32 y;
    u8 *ent;
    s32 id;
    s32 v;
    s32 row;
    ds_ptr rect_va;
    ds_ptr mark;

    ids[0] = DS_FIELD_R(u16, DS_ADDR(data_020edea4), 8u);
    ids[1] = DS_FIELD_R(u16, DS_ADDR(data_020edea4), 10u);
    ids[2] = DS_FIELD_R(u16, DS_ADDR(data_020edea4), 12u);
    if (first != 0) {
        func_0206574c(self->gfx, 6, -2);
        self->base = func_02065be8(self->gfx, 1, 0x80, 8, game_text_decode_string(0x4D), 1);
    }
    MIi_CpuClearFast(0, func_02053b14(self->unk10) + 0x100, 0x3C0);
    h = self->base;
    i = 0;
    mark    = ds_stack_mark();
    rect_va = ds_stack_alloc(2u * (u32) sizeof(s16));
    if (i < self->count) {
        y   = 0x28;
        ent = self->entries;
        do {
            if (i == self->selected) {
                func_0206574c(self->gfx, 3, -2);
            } else {
                func_0206574c(self->gfx, 0, -2);
            }
            if (i <= 1) {
                v = DS_FIELD_R(u8, DS_ADDR(data_02104364), 10u);
                if (i == 1) {
                    v = DS_FIELD_R(u8, DS_ADDR(data_02104364), 9u);
                }
                func_020661b4(self->gfx, v);
                row = y >> 3;
                func_020660e4(self->gfx, 0, row, 0x20, 0);
                func_020660e4(self->gfx, 0, row + 1, 0x20, 0);
                func_020660e4(self->gfx, 0, row + 2, 0x20, 0);
            }
            id = ids[i];
            h  = func_02065be8(self->gfx, h, 0x80, y, game_text_decode_string(id), 1);
            if (self->done == 0) {
                DS_FIELD_W(s16, rect_va, 0u, 0x80);
                DS_FIELD_W(s16, rect_va, 2u, (s16) y);
                func_02064b3c(ds_host_to_va(ent), rect_va,
                              self->gfx, id, 1);
            }
            y += 0x1E;
            ent += 12;
            i++;
        } while (i < self->count);
    }
    self->done = 1;
    ds_stack_restore(mark);
}
