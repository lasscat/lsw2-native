/* Converted from lsw2-cpp (func_02003b5c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef void (*ListenerFn)(ds_ptr, ds_ptr, s32, s32, s32);

/* Scans the 5 voice ids of an object for a position source (kind 0) and a
 * target (kind 3), then sends the position message to the target's listener
 * (virtual slot 2). */
void func_02003b5c(ds_ptr arg0_va) {
    u16 v0 = DS_FIELD_R(u16, DS_ADDR(data_020e5c9c), 0x1a);
    u16 v2 = DS_FIELD_R(u16, DS_ADDR(data_020e5c9c), 0x1e);
    u16 v3 = DS_FIELD_R(u16, DS_ADDR(data_020e5c9c), 0x20);
    u16 v4 = DS_FIELD_R(u16, DS_ADDR(data_020e5c9c), 0x22);
    ds_ptr target = 0;
    u16 x = 0xffffu;
    u16 y = 0xffffu;
    u8 i;
    ds_ptr mark = ds_stack_mark();
    ds_ptr buf_va = ds_stack_alloc(0xau); /* 5 halfwords at sp+0x1a in ARM */

    for (i = 0; i < 5; i++) {
        /* arg0 + (i<<1) + 0x600 + 0xe8 = arg0 + (i<<1) + 0x6e8 */
        u32 id = DS_FIELD_R(u16, (ds_ptr)((u32)arg0_va + ((u32)i << 1) + 0x600u), 0xe8);
        if (id != 0xfau) {
            ds_ptr voice = func_0208dad8(id);
            u8 kind = DS_FIELD_R(u8, voice, 0x8);
            if (kind == 0u) {
                x = DS_FIELD_R(u16, voice, 0x22);
                y = DS_FIELD_R(u16, voice, 0x24);
            } else if (kind == 3u) {
                target = voice;
            }
        }

        /* ARM: two sequential beq branches to the loop increment. */
        if (x == 0xffffu && y == 0xffffu) {
            continue;
        }
        if (target == 0u) {
            continue;
        }
        {
            u8 mode = DS_FIELD_R(u8, target, 0x27);
            u8 slot = DS_FIELD_R(u8, target, 0x9);
            ds_ptr sink;

            DS_FIELD_W(u16, buf_va, 0x0, v0);
            DS_FIELD_W(u16, buf_va, 0x2, x);
            DS_FIELD_W(u16, buf_va, 0x4, v2);
            DS_FIELD_W(u16, buf_va, 0x6, v3);
            DS_FIELD_W(u16, buf_va, 0x8, v4);
            if (mode == 2u || mode == 0u) {
                DS_FIELD_W(u16, buf_va, 0x2, x);
            } else if (mode == 1u) {
                DS_FIELD_W(u16, buf_va, 0x0, 0x65u);
                DS_FIELD_W(u16, buf_va, 0x2, y);
            }

            sink = DS_FIELD_R(u32, (ds_ptr)((u32)arg0_va + (u32)slot * 0x28u), 0x1d0);
            if (sink != 0u) {
                DS_VCALL(sink, 0x8, ListenerFn, sink, buf_va, 0, 1, 0);
                DS_FIELD_W(u8, (ds_ptr)((u32)arg0_va + (u32)slot * 0x28u), 0x1de, 1u);
            }
        }
    }
    ds_stack_restore(mark);
}
