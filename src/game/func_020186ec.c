/* Converted from lsw2-cpp (func_020186ec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    u8 pad00[0x24];
    Vec3 pos;
    u8 pad30[0x0e];
    u16 angle;
    u8 pad40[0x04];
    u8 flag44;
    u8 flag45;
    u8 pad46[0x356];
    u8 flag39c;} State;

typedef struct {
    ds_ptr state;
    s16 field04;
    u8 index;
    u8 field07;
    u8 field08;} MapEntry;

typedef struct {
    u8 field00;
    u8 field01;
    u16 field02;
    u16 field04;} Record;

static inline s32 vec_ne(const Vec3 *a, const Vec3 *b) {
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        return 1;
    }
    return 0;
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

void func_020186ec(ds_ptr self_va, ds_ptr pos, u16 ang) {
    MapEntry *self = (self_va != 0u) ? DS_PTR(MapEntry, self_va) : NULL;
    State *st = DS_PTR(State, self->state);
    const Vec3 *posp = DS_PTR(const Vec3, pos);
    u8 table_byte;

    if (vec_ne(&st->pos, posp)) {
        vec_set(&st->pos, posp);
        st->flag45 = 1;
    }
    st = DS_PTR(State, self->state);
    if (st->angle != ang) {
        st->angle  = ang;
        st->flag44 = 1;
    }
    table_byte = DS_FIELD_R(u8, (ds_ptr)((u32)DS_ADDR(data_020e5d08) + 1),
                            (u32)self->index * 6);
    if (table_byte != 0) {
        DS_PTR(State, self->state)->flag39c = 1;
        self->field07 = table_byte;
    } else {
        func_020bc4cc(self->state, 1);
    }
}
