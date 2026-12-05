/* Converted from lsw2-cpp (func_0201b48c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0201b48c (392 bytes).
 *
 * arg0 is a game object; the fields used here are a u32 flag word at +0x8,
 * a u32 at +0x10, a u16 at +0x40, a u16 at +0x42, a u8 at +0x45 and a u8
 * index at +0x46.  DS_ADDR(data_02101b1c) holds 12-byte blocks, one per player
 * slot, selected by the word at data_027e02a4 with a 4-byte pointer stride.
 *
 * HOLD REPAIR: the prior attempt introduced a `block_ptr()` helper that was
 * called seven times, adding a non-ARM call to the game call set. It is
 * inlined as one local `ds_ptr b` read at the frozen ARM offsets.
 */
void func_0201b48c(ds_ptr arg0) {
    if (DS_FIELD_R(u8, arg0, 0x45) & 3u) {
        if (DS_FIELD_R(u16, arg0, 0x42) == 0xffffu) {
            return;
        }
        {
            u8 idx = DS_FIELD_R(u8, arg0, 0x46);
            u32 off = (u32)idx * 12u;
            ds_ptr b = DS_FIELD_R(ds_ptr, DS_ADDR(data_02101b1c),
                                  (u32)DS_GLOBAL(s32, data_027e02a4) * 4u);
            u8 v = (u8)(DS_FIELD_R(u8, b, off + 10u) - 1u);
            DS_FIELD_W(u8, b, off + 10u, v);
            if (DS_FIELD_R(u8, b, off + 10u) == 0u) {
                s32 flag;
                if ((DS_GLOBAL(s32, data_027e02a8) & 0x200u) != 0u) {
                    flag = 0;
                } else if ((DS_FIELD_R(u32, arg0, 0x8) & 0x80000000u) != 0u) {
                    flag = 0;
                } else {
                    flag = 1;
                }
                func_02064cac(DS_FIELD_R(u16, arg0, 0x42),
                              DS_FIELD_R(u16, arg0, 0x40),
                              (u8)((DS_FIELD_R(u32, arg0, 0x10) << 18) >> 31),
                              flag);
                DS_FIELD_W(u16, b, off + 8u, 0xffffu);
                DS_FIELD_W(u32, b, off, 0u);
                DS_FIELD_W(u16, b, off + 4u, 0xffffu);
                DS_FIELD_W(u16, b, off + 6u, 0xffffu);
                DS_FIELD_W(u8, b, off + 0xbu, 0u);
            }
        }
        DS_FIELD_W(u16, arg0, 0x42, 0xffffu);
        DS_FIELD_W(u16, arg0, 0x40, 0u);
    } else {
        if (DS_FIELD_R(u16, arg0, 0x42) == 0xffffu) {
            return;
        }
        {
            s32 flag;
            if ((DS_GLOBAL(s32, data_027e02a8) & 0x200u) != 0u) {
                flag = 0;
            } else if ((DS_FIELD_R(u32, arg0, 0x8) & 0x80000000u) != 0u) {
                flag = 0;
            } else {
                flag = 1;
            }
            func_02064cac(DS_FIELD_R(u16, arg0, 0x42),
                          DS_FIELD_R(u16, arg0, 0x40),
                          (u8)((DS_FIELD_R(u32, arg0, 0x10) << 18) >> 31),
                          flag);
        }
        DS_FIELD_W(u16, arg0, 0x42, 0xffffu);
        DS_FIELD_W(u16, arg0, 0x40, 0u);
    }
}
