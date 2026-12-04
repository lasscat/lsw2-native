/* Converted from lsw2-cpp (func_020bace0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020bace0 (200 bytes).
 * `arg` carries the 3-word struct: (u8)arg.x = kind, arg.y = first, arg.z = second.
 */

void func_020bace0(ds_ptr src_va, ds_vec3 arg) {
    u8 kind = (u8) arg.x;
    s32 second;
    u32 count;
    u32 size;
    ds_ptr sp_mark;
    ds_ptr frame_va;
    ds_ptr out_va;
    ds_ptr work_va;

    if (kind == 7u) {
        return;
    }

    sp_mark  = ds_stack_mark();
    frame_va = ds_stack_alloc(0x5cu);
    out_va   = frame_va;
    work_va  = frame_va + 0x30u;

    count = DS_FIELD_R(u32, src_va, 0xc);
    if (DS_FIELD_R(u8, src_va, 0x8) & 2u) {
        DS_FIELD_W(u8, out_va, 0x2c, 1u);
        size = count << 1;
    } else {
        DS_FIELD_W(u8, out_va, 0x2c, 0u);
        size = count << 2;
    }

    second = arg.z;
    DS_FIELD_W(u8, work_va, 0x0, kind);
    DS_FIELD_W(s32, work_va, 0x4, arg.y);
    DS_FIELD_W(s32, work_va, 0x8, second);
    if (kind >= 3u && kind < 7u && second == 0) {
        DS_FIELD_W(s32, work_va, 0x8, DS_FIELD_R(s32, src_va, 0x18));
    }

    DS_FIELD_W(s32, out_va, 0x4, 0);
    DS_FIELD_W(s32, out_va, 0x0, DS_FIELD_R(s32, src_va, 0x0));
    DS_FIELD_W(u32, out_va, 0x8, size);
    func_0205e624(out_va + 0xcu, 0u, 0x20u);
    func_020ba104(work_va);
    func_020ba4b8(work_va, out_va, size);
    ds_stack_restore(sp_mark);
}
