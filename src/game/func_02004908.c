/* Converted from lsw2-cpp (func_02004908) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Node4908 to DS_VCALL */

typedef struct Level4908 {
    u8 pad00[0x270];
    ds_ptr node270; /* 0x270 */
    u8 pad274[0x24];
    ds_ptr node298; /* 0x298 */
    u8 pad29c[0x428];
    u8 flags;       /* 0x6c4 */
} Level4908;

void func_02004908(ds_ptr self_va, s32 arg1) {
    Level4908 *self = DS_PTR(Level4908, self_va);
    u8 flags        = self->flags;
    if (flags & 1) {
        return;
    }
    if (flags & 2) {
        return;
    }
    self->flags = flags | 2;
    u32 id      = 0;
    if (arg1 == 0) {
        func_02005654(self_va, 1);
        id = func_02010c54(DS_FIELD_R(u16, self->node298, 0xac), 0xd);
    }
    if (id != 0) {
        DS_VCALL(self->node298, 0x08u, void (*)(ds_ptr, u32, u32, u32, u32), self->node298, id, 0, 0, 0);
        if (self->node270 != 0u) {
            DS_VCALL(self->node270, 0x08u, void (*)(ds_ptr, u32, u32, u32, u32), self->node270, id, 0, 0, 0);
        }
        return;
    }
    game_actor_clear_slot_flag(self_va, 5);
    game_actor_clear_slot_flag(self_va, 4);
    func_020045c8(self_va);
}
