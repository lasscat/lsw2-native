/* Converted from lsw2-cpp (func_0205807c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0205807c (384 bytes).
 * r0=obj, r1=arg.  A 0x2c-byte stack frame holds a 12.12 vector at sp+0x20.
 * scene==0 returns early; scene flags [scene+0xc]&3 select the alternative
 * func_0202d934 path.  Otherwise a 0x40-byte node is allocated and populated.
 */
void func_0205807c(ds_ptr obj, ds_ptr arg) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr frame = ds_stack_alloc(0x2cu);
    ds_ptr v = frame + 0x20u;
    ds_ptr scene = (ds_ptr) func_02067080((s32) obj,
                                          (u32) DS_FIELD_R(u8, arg, 0x06),
                                          (u32) DS_FIELD_R(u8, arg, 0x07));

    DS_FIELD_W(u32, v, 0x00, (u32) ((u32) DS_FIELD_R(s16, arg, 0x00) << 12u));
    DS_FIELD_W(u32, v, 0x04, (u32) ((u32) DS_FIELD_R(s16, arg, 0x02) << 12u));
    DS_FIELD_W(u32, v, 0x08, (u32) ((u32) DS_FIELD_R(s16, arg, 0x04) << 12u));

    if (scene == 0) {
        ds_stack_restore(mark);
        return;
    }

    if ((DS_FIELD_R(u16, scene, 0x0c) & 3u) != 0) {
        DS_FIELD_W(s32, frame, 0x1c, -4096);
        func_0202d934((s32) scene, (s32) v,
                      (s32) DS_FIELD_R(u8, arg, 0x08),
                      (s32) DS_FIELD_R(u8, arg, 0x09), -4096);
        ds_stack_restore(mark);
        return;
    }

    ds_ptr node = func_0205e80c(0x40u, 3u, 4);
    if (node != 0) {
        DS_FIELD_W(ds_ptr, node, 0x00, DS_ADDR(data_020ff2a0));
        DS_FIELD_W(u32, node, 0x10, 0);
        DS_FIELD_W(u32, node, 0x28, 0);
        DS_FIELD_W(u32, node, 0x2c, 0);
        DS_FIELD_W(u32, node, 0x30, 0);
        DS_FIELD_W(u32, node, 0x34, 0);
        DS_FIELD_W(u32, node, 0x38, 0);
        DS_FIELD_W(u32, node, 0x3c, 0);
    }

    DS_VCALL(node, 0x04u, void (*)(ds_ptr), node);

    DS_FIELD_W(s32, frame, 0x18, 0x1000);
    func_0207f6b8(node, (s32) scene, -1, 1, -1, 0x1000, 0, 0, 0,
                  (s32) DS_FIELD_R(u8, arg, 0x09));

    if ((node + 0x28u) != v) {
        DS_FIELD_W(u32, node, 0x28, DS_FIELD_R(u32, v, 0x00));
        DS_FIELD_W(u32, node, 0x2c, DS_FIELD_R(u32, v, 0x04));
        DS_FIELD_W(u32, node, 0x30, DS_FIELD_R(u32, v, 0x08));
    }

    func_0207f56c(DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xad8), node);

    /* ARM: tst r0,#0x100000 / addeq sp / popeq -> guard-clause early return. */
    if ((DS_FIELD_R(u32, scene, 0x08) & 0x100000u) == 0) {
        ds_stack_restore(mark);
        return;
    }

    DS_VCALL(scene, 0x24u, void (*)(ds_ptr, u8, s32, s32, s32),
             scene, DS_FIELD_R(u8, arg, 0x08), 1, 1, 0);
    ds_stack_restore(mark);
}
