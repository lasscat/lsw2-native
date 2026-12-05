/* Converted from lsw2-cpp (func_0209ce9c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* The ctor func_0209cc5c installs vtable data_020ffb04, whose slot 0x00 is
 * func_0209ce58: that method calls this function for every slot 0..3 whose
 * DS_ADDR(data_02109358) entry is set. */
typedef struct Tracker {
    ds_ptr vtable;
    u8 pad[0x20];
    s32 dist[4];
    struct { s32 x, y, z; } pos[4];
} Tracker;

/* Adds the distance slot idx's target moved since the last call to
 * dist[idx], then stores its current position as the new previous one. */
void func_0209ce9c(ds_ptr t, u8 idx) {
    ds_ptr target = DS_FIELD_R(ds_ptr, DS_ADDR(data_02109358), (u32)idx * 4u);
    u32 pos_off = 0x34u + (u32)idx * 12u;
    s32 dx, dy, dz;
    s64 d2;
    u32 root;

    dx = DS_FIELD_R(s32, target, 0xb0u) - DS_FIELD_R(s32, t, pos_off + 0u);
    dy = DS_FIELD_R(s32, target, 0xb4u) - DS_FIELD_R(s32, t, pos_off + 4u);
    dz = DS_FIELD_R(s32, target, 0xb8u) - DS_FIELD_R(s32, t, pos_off + 8u);

    /* Vec3::operator= self-assignment guard: &t->pos[idx] vs &target->pos. */
    if (DS_FIELD_PTR(s32, t, pos_off) != DS_FIELD_PTR(s32, target, 0xb0u)) {
        DS_FIELD_W(s32, t, pos_off + 0u, DS_FIELD_R(s32, target, 0xb0u));
        DS_FIELD_W(s32, t, pos_off + 4u, DS_FIELD_R(s32, target, 0xb4u));
        DS_FIELD_W(s32, t, pos_off + 8u, DS_FIELD_R(s32, target, 0xb8u));
    }

    /* Length of d: ds_hw_sqrt64(4 * |d|^2) is twice the length, so
     * (root + 1) >> 1 gives the length rounded to nearest. */
    d2 = (s64)dx * dx;
    d2 += (s64)dy * dy;
    d2 += (s64)dz * dz;
    d2 <<= 2;
    root = ds_hw_sqrt64((u64)d2);
    DS_FIELD_W(s32, t, 0x24u + (u32)idx * 4u,
               DS_FIELD_R(s32, t, 0x24u + (u32)idx * 4u) + ((s32)(root + 1u) >> 1));
}
