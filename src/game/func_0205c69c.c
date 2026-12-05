/* Converted from lsw2-cpp (func_0205c69c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Byte offsets on the DS-address arguments (all fields read/written with DS_FIELD_*):
 * Controller (self):  offset Vec3 @ +0x1C, count u16 @ +0x2A,
 *                     current u16 @ +0x2C, active u8 @ +0x2F.
 * Actor:              buffer ds_ptr @ +0x20, sub @ +0x2C, origin Vec3 @ +0xB0.
 * Input:              scale Vec3 @ +0x30, flag_a u8 @ +0x44, flag_b u8 @ +0x45.
 * PosBuffer:          pos Vec3 @ +4.
 */
s32 func_0205c69c(ds_ptr self_va, ds_ptr actor_va, ds_ptr input_va, s32 index) {
    ds_ptr buffer;
    s32 moved = 0;
    s32 x, y, z;

    if (index >= (s32)DS_FIELD_R(u16, self_va, 0x2A)) {
        index = (s32)DS_FIELD_R(u16, self_va, 0x2A) - 1;
    }
    func_0205ccd4((ds_ptr)((u32)actor_va + 0x2C));
    if ((DS_FIELD_R(u8, self_va, 0x2F) != 0) &&
        ((DS_FIELD_R(u8, input_va, 0x44) | DS_FIELD_R(u8, input_va, 0x45)) != 0)) {
        buffer = DS_FIELD_R(ds_ptr, actor_va, 0x20);
        if (buffer != 0) {
            ds_ptr mark = ds_stack_mark();
            /* ARM 0x18-byte frame: sp+0 delta Vec3, sp+0xC pos Vec3. */
            ds_ptr frame = ds_stack_alloc(0x18);
            ds_ptr delta_va = frame;
            ds_ptr pos_va = frame + 0xC;
            func_0204a124(delta_va,
                          (ds_ptr)((u32)self_va + 0x1C),
                          (ds_ptr)((u32)input_va + 0x30));
            z = DS_FIELD_R(s32, actor_va, 0xB8) + DS_FIELD_R(s32, delta_va, 8);
            y = DS_FIELD_R(s32, actor_va, 0xB4) + DS_FIELD_R(s32, delta_va, 4);
            x = DS_FIELD_R(s32, actor_va, 0xB0) + DS_FIELD_R(s32, delta_va, 0);
            DS_FIELD_W(s32, pos_va, 0, x);
            DS_FIELD_W(s32, pos_va, 4, y);
            DS_FIELD_W(s32, pos_va, 8, z);
            /* ARM SetVec self-copy guard: buffer->pos (+4) vs &pos. */
            if ((buffer + 4u) != pos_va) {
                DS_FIELD_W(s32, buffer, 4, x);
                DS_FIELD_W(s32, buffer, 8, y);
                DS_FIELD_W(s32, buffer, 0xC, z);
            }
            moved = 1;
            ds_stack_restore(mark);
        }
    }
    moved = (moved | func_0205c774(self_va, actor_va, input_va, index)) != 0;
    DS_FIELD_W(u16, self_va, 0x2C, (u16)index);
    return moved;
}
