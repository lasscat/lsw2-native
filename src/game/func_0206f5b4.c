/* Converted from lsw2-cpp (func_0206f5b4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable classes to DS_VCALL at slots 0x18 and 0x4c.
 * ARM frame: sub sp,#0x40 with the 10-byte buffer at sp+0x24 and the event at
 * sp+0x08 (value half at +0x04, tag byte at +0x06). */

void func_0206f5b4(ds_ptr arg0) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr frame = ds_stack_alloc(0x40u);
    ds_ptr buf_va = frame + 0x24u;
    ds_ptr ev_va = frame + 0x8u;
    u32 state = DS_FIELD_R(u32, arg0, 0x8cu);

    switch (state) {
        case 0:
            func_0206f848(arg0);
            break;
        case 1:
        case 2:
        case 3:
            break;
        case 5: {
            u8 tag = DS_FIELD_R(u8, arg0, 0x90u);
            if ((tag != 0u) && (tag != 1u) && (tag != 2u)) {
            } else {
                if (tag == 2u) {
                    u32 i = 0;
                    ds_ptr p = buf_va;
                    do {
                        u32 word = DS_FIELD_R(u32, DS_ADDR(data_020ffa00), (u32) i * 4u);
                        if (game_save_is_character_unlocked((s32) DS_ADDR(data_02104d90), (s32) word) != 0) {
                            DS_FIELD_W(u8, p, 0u, (u8) word);
                        } else {
                            DS_FIELD_W(u8, p, 0u, 100u);
                        }
                        i++;
                        p = p + 1u;
                    } while (i < 10u);
                    func_020b04f0(DS_ADDR(data_0210794c), 0x43u, buf_va, 0xffu);
                }
                DS_FIELD_W(u16, ev_va, 0x4u, (u16) func_02062ae4(0x1388));
                DS_FIELD_W(u8, ev_va, 0x6u, tag);
                func_020b04f0(DS_ADDR(data_0210794c), 0xau, ev_va, 0xffu);
                {
                    ds_ptr obj = DS_GLOBAL(ds_ptr, data_021092f4);
                    DS_VCALL(obj, 0x18u, void (*)(ds_ptr, s32), obj, 0);
                }
                {
                    ds_ptr obj = DS_GLOBAL(ds_ptr, data_0210b348);
                    DS_VCALL(obj, 0x4cu, void (*)(ds_ptr, s32), obj, 0);
                }
                DS_FIELD_W(u32, arg0, 0x8cu, 6u);
            }
            break;
        }
        case 4:
            game_state_request_transition((s32) DS_ADDR(data_02102900), 0x20, 1, 0, 1, 0);
            break;
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            break;
        default:
            break;
    }
    func_02072f94();
    ds_stack_restore(mark);
}
