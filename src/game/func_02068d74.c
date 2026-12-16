/* Converted from lsw2-cpp (func_02068d74) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02068d74 (192 bytes). */
typedef struct Item {
    u8 pad0[8];
    u32 flags;} Item;

typedef struct Group {
    u8 pad0[8];
    ds_ptr items[8];} Group;

typedef struct Screen {
    u8 pad0[0xC];
    ds_ptr group;
    u8 pad10[4];
    ds_ptr f14;
    ds_ptr f18;
    u8 pad1C[4];
    ds_ptr f20;
    u8 pad24[0x11];
    u8 f35;
    u8 f36;} Screen;

void func_02068d74(ds_ptr self_va) {
    Screen *self = (self_va != 0u) ? DS_PTR(Screen, self_va) : NULL;
    u32 i;
    s32 id;

    func_0205365c(self->f18, 0);
    func_020536a8(self->f18, 0);
    func_0206574c(self->f14, 9, 0);
    id = (s32) self->f20 + 0x231;
    if (self->f35 != 0) {
        id = 0x23F;
    }
    func_02065be8(self->f14, 0x8C, 0x80, 0x1E, game_text_decode_string(id), 1);
    self->f36 = 0xFF;
    for (i = 0; i < 8; i++) {
        DS_PTR(Item, DS_PTR(Group, self->group)->items[i])->flags &= ~1;
    }
    func_02068fbc(self_va);
    func_020536a8(self->f18, 1);
}
