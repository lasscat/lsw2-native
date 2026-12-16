/* Converted from lsw2-cpp (func_020718d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class SceneManager to DS_VCALL */

typedef struct Buf {
    u32 field00;
    u16 field04;
    u8 field06;
    u8 field07;
    u8 field08[0x14];
} Buf;

void func_020718d4(ds_ptr self) {
    switch (DS_FIELD_R(s32, self, 0xa0)) {
        case 0:
            func_02071b9c(self);
            break;
        case 1:
            break;
        case 2:
            break;
        case 3:
            break;
        case 5: {
            u8 v = DS_FIELD_R(u8, self, 0xb6);
            ds_ptr mark, buf_va;
            Buf *buf;

            if (v != 0 && v != 1 && v != 2) {
                return;
            }
            mark = ds_stack_mark();
            buf_va = ds_stack_alloc((u32) sizeof(Buf));
            buf = DS_PTR(Buf, buf_va);
            buf->field04 = (u16) func_02062ae4(0x1388);
            buf->field06 = DS_FIELD_R(u8, self, 0xb6);
            func_020b04f0(DS_ADDR(data_0210794c), 0xa, buf_va, 0xff);
            {
                ds_ptr g = DS_GLOBAL(ds_ptr, data_021092f4);
                DS_VCALL(g, 0x18u, void (*)(ds_ptr, s32), g, 0);
            }
            DS_FIELD_W(s32, self, 0xa0, 6);
            ds_stack_restore(mark);
            return;
        }
        case 4:
            game_state_request_transition((s32) DS_ADDR(data_02102900), 0x20, 1, 0, 1, 0);
            break;
        case 6:
            break;
    }
}
