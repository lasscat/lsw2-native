/* Converted from lsw2-cpp (func_0207a590) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Builds 20 sprites from the 12-byte entries of DS_ADDR(data_020ee580), then the object in slot 20 through func_0201ad50.
 * The flag select is the natural ternary on two enum constants (it keeps movne before moveq at -O4,p).
 * The tail sits behind a goto pair so its block ends in a branch while it is scheduled (the branch to the next
 * instruction is removed afterwards); as a plain exit block the literal load of DS_GLOBAL(s32, data_027e02a4) is hoisted. */

typedef struct {
    u8 pad0[6];
    s16 x;
    s16 y;
    u8 padA;
    u8 kind;} Entry;

typedef struct {
    u8 pad0[8];
    u32 flags;
    u8 padC[8];
    u32 attr;
    u8 b18;
    u8 b19;
    u8 pad1a[0x80 - 0x1a];} Sprite;

typedef struct {
    s32 v;} UnkVal;

typedef enum { VIS_OFF, VIS_ON } Vis;

typedef struct {
    u8 pad0[0xdc];
    ds_ptr obj[21];} Menu;

void func_0207a590(ds_ptr self_va) {
    Menu *self = (self_va != 0u) ? DS_PTR(Menu, self_va) : NULL;
    const Entry *e;
    int i;
    Sprite *s;
    u32 f;
    u32 k;
    UnkVal c;
    UnkVal d;
    Sprite *p4;
    Sprite *p5;

    e = DS_ADDR(data_020ee580);
    for (i = 0; i < 20; e++, i++) {
        s = (Sprite *) func_0205e80c(0x80, 0, 4);
        if (s != 0) {
            s = func_0201abbc(s, 1);
        }
        self->obj[i] = s;
        f = s->flags;
        k = e->kind;
        func_02060cd0(s, k, (f & 0x80000000) ? VIS_OFF : VIS_ON);
        clearDataAndInstructionCache(self->obj[i], DS_ADDR(data_020ee580)[i]);
        self->obj[i]->flags &= ~1;
        self->obj[i]->attr = (self->obj[i]->attr & ~0xc00) | 0x800;
        func_0201c1e4(self->obj[i], e->x, e->y);
    }
    goto tail; // FAKE: tail block must end in a branch during scheduling
done:
    return;
tail:
    d.v = 0x97000;
    c.v = 0x6c000;
    func_0201ad50(&self->obj[20], 15, DS_ADDR(data_020ee2a0), c, d, 1, (void *) DS_GLOBAL(s32, data_027e02a4));
    self->obj[20]->flags &= ~1;
    self->obj[4]->flags |= 8;
    self->obj[5]->flags |= 8;
    p4 = self->obj[4];
    p4->b18 = 3;
    p4->b19 = 3;
    p5 = self->obj[5];
    p5->b18 = 3;
    p5->b19 = 3;
    self->obj[2]->attr &= ~0xc00;
    self->obj[3]->attr &= ~0xc00;
    self->obj[0]->attr = (self->obj[0]->attr & ~0xc00) | 0x400;
    self->obj[1]->attr = (self->obj[1]->attr & ~0xc00) | 0xc00;
    self->obj[0]->flags |= 1;
    goto done; // FAKE: removed after scheduling; keeps the arg stores in target order
}
