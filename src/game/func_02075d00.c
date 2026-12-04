/* Converted from lsw2-cpp (func_02075d00) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02075d00 (176 bytes).
 *
 * Constructor-style initialiser: installs the base vtable, the link and a
 * zeroed header, then replaces the vtable with the derived one and creates
 * four child objects through func_0201ad50().
 */
typedef struct {
    s32 v;} UnkVal;

typedef struct {
    u8 b[6];} Six;

typedef struct {
    u8 a;
    u8 b;} BytePair;

typedef struct {
    ds_ptr vptr;
    s32 link;
    s16 f08;
    ds_ptr child[4];
    s32 f1c;
    s32 f20;
    u8 f24;} Self;

ds_ptr func_02075d00(ds_ptr self_va, s32 link) {
    Self *self = (self_va != 0u) ? DS_PTR(Self, self_va) : NULL;
    UnkVal x;
    UnkVal y;
    int i;

    self->vptr = DS_ADDR(data_020fe77c);
    self->link = link;
    self->f08  = 0;
    self->vptr = DS_ADDR(data_020fed00);
    self->f1c  = 0;
    self->f20  = 0;
    self->f24  = 0;
    for (i = 0; i < 4; i++) {
        BytePair *pairs = DS_PTR(BytePair, DS_ADDR(data_020ee238));
        y.v = (s32)pairs[i].b << 12;
        x.v = (s32)pairs[i].a << 12;
        func_0201ad50(self_va + 0xc + (u32)i * 4, i + 0xc,
                      DS_ADDR(data_020ee240) + (u32)i * 6,
                      x.v, y.v, 0, 1);
    }
    return self_va;
}
