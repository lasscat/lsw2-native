/* Converted from lsw2-cpp (func_02027590) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02027590(ds_ptr out_va, ds_ptr ent_va, ds_ptr pos_va) {
    ds_ptr mark;
    ds_ptr dist_va;
    s32 qx;
    s32 qz;
    s32 dx;
    s32 dy;
    s32 dz;
    u16 h;
    u16 yaw;

    mark    = ds_stack_mark();
    dist_va = ds_stack_alloc(4u);
    func_0202732c(out_va);
    dx = DS_FIELD_R(s32, pos_va, 0x0) - DS_FIELD_R(s32, ent_va, 0xB0);
    dy = DS_FIELD_R(s32, pos_va, 0x4) - DS_FIELD_R(s32, ent_va, 0xB4);
    dz = DS_FIELD_R(s32, pos_va, 0x8) - DS_FIELD_R(s32, ent_va, 0xB8);
    (void) dy;
    qz = dz;
    qx = dx;
    yaw = func_020985d8(qx, qz);
    h = DS_FIELD_R(u16, ent_va, 0xCA);
    DS_FIELD_W(s32, dist_va, 0u, 0);
    DS_FIELD_W(u16, out_va, 0x0, (u16) (yaw - h));
    DS_FIELD_W(u8, out_va, 0x5, 100);
    if (func_0200f5d0(ent_va + 0xB0, pos_va, 0x14000, dist_va) != 0) {
        if (DS_FIELD_R(s32, dist_va, 0u) < 0xE1000) {
            DS_FIELD_W(u8, out_va, 0x2, 0);
        } else {
            DS_FIELD_W(u8, out_va, 0x5, 0);
        }
    } else {
        DS_FIELD_W(u8, out_va, 0x2, 1);
    }
    DS_FIELD_W(u8, out_va, 0x4, 100);
    ds_stack_restore(mark);
}
