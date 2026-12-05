/* Converted from lsw2-cpp (func_02034054) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    SQRTCNT_64BIT   = 1,
    SQRTCNT_BUSY    = 0x8000,
    OBJ_FLAG_CLEAR  = 0x200,
    HANDLER_ARG     = 6,
};

/*
 * Clears flag 0x200 on self->obj, calls func_0201812c(obj, &self->target, 0),
 * then measures the horizontal (x/z, y = 0) distance from obj->pos to
 * self->target with the hardware 64-bit square root. If that distance exceeds
 * self->f2c: set obj's angle (0xca) to the heading of the offset toward the
 * target (byte 0xd0 set only when the angle changes), copy obj->pos into
 * self->saved, set self->f28 = min(vcall(obj,0x3c,obj,6 via hidden out), dist -
 * self->f2c), vcall(obj,0x24,obj,6,1,0,0), and set state 1. Otherwise state 4.
 */
void func_02034054(ds_ptr self) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr obj_va = DS_FIELD_R(ds_ptr, self, 4);
    s32 dx, dz, dist, root, w, limit;
    s64 dist_sq;
    ds_ptr hidden_va;

    DS_FIELD_W(u32, obj_va, 8, DS_FIELD_R(u32, obj_va, 8) & ~(u32) OBJ_FLAG_CLEAR);
    func_0201812c(obj_va, self + 0x10, 0);
    dx = DS_FIELD_R(s32, self, 0x10) - DS_FIELD_R(s32, obj_va, 0xb0);
    dz = DS_FIELD_R(s32, self, 0x18) - DS_FIELD_R(s32, obj_va, 0xb8);
    dist_sq = (s64) dx * dx;
    dist_sq += (s64) dz * dz;

    DS_MMIO_W16(DS_REG_SQRTCNT, SQRTCNT_64BIT);
    DS_MMIO_W32(DS_REG_SQRT_PARAM, (u32) ((u64) dist_sq << 2));
    DS_MMIO_W32(DS_REG_SQRT_PARAM + 4, (u32) (((u64) dist_sq << 2) >> 32));
    while ((DS_MMIO_R16(DS_REG_SQRTCNT) & SQRTCNT_BUSY) != 0) {
    }
    root = (s32) DS_MMIO_R32(DS_REG_SQRT_RESULT);
    dist = (root + 1) >> 1;

    limit = DS_FIELD_R(s32, self, 0x2c);
    if (dist > limit) {
        s16 angle = func_020985d8(dx, dz);
        if (DS_FIELD_R(u16, obj_va, 0xca) != (u16) angle) {
            DS_FIELD_W(u16, obj_va, 0xca, (u16) angle);
            DS_FIELD_W(u8, obj_va, 0xd0, 1);
        }
        if (self + 0x1c != obj_va + 0xb0) {
            DS_FIELD_W(s32, self, 0x1c, DS_FIELD_R(s32, obj_va, 0xb0));
            DS_FIELD_W(s32, self, 0x20, DS_FIELD_R(s32, obj_va, 0xb4));
            DS_FIELD_W(s32, self, 0x24, DS_FIELD_R(s32, obj_va, 0xb8));
        }
        hidden_va = ds_stack_alloc(sizeof(s32));
        DS_VCALL(obj_va, 0x3cu, void (*)(ds_ptr, ds_ptr, s32), hidden_va, obj_va, HANDLER_ARG);
        w = DS_FIELD_R(s32, hidden_va, 0);
        DS_FIELD_W(s32, self, 0x28, w);
        if (dist - limit < w) {
            DS_FIELD_W(s32, self, 0x28, dist - limit);
        }
        DS_VCALL(obj_va, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj_va, HANDLER_ARG, 1, 0, 0);
        DS_FIELD_W(u8, self, 0xd, 1);
        ds_stack_restore(mark);
        return;
    }
    DS_FIELD_W(u8, self, 0xd, 4);
    ds_stack_restore(mark);
}
