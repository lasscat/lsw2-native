/* Converted from lsw2-cpp (func_0201b48c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0201b48c (392 bytes).
 *
 * arg0 is a game object; the fields used here are a u32 flag word at +0x8,
 * a u32 at +0x10, a u16 at +0x40, a u16 at +0x42, a u8 at +0x45 and a u8
 * index at +0x46.  DS_ADDR(data_02101b1c) holds 12-byte blocks, one per player slot.
 */
void func_0201b48c(ds_ptr arg0) {
    if (DS_FIELD_R(u8, arg0, 0x45) & 3) {
        if (DS_FIELD_R(u16, arg0, 0x42) == 0xffff) {
            return;
        }
        {
            s16 idx = DS_FIELD_R(u8, arg0, 0x46);
            *(u8 *) (DS_ADDR(data_02101b1c)[DS_GLOBAL(s32, data_027e02a4)] + 0xa + idx * 12) =
                *(u8 *) (DS_ADDR(data_02101b1c)[DS_GLOBAL(s32, data_027e02a4)] + 0xa + idx * 12) - 1;
            if (*(u8 *) (DS_ADDR(data_02101b1c)[DS_GLOBAL(s32, data_027e02a4)] + 0xa + idx * 12) == 0) {
                s32 flag;
                if (DS_GLOBAL(s32, data_027e02a8) & 0x200) {
                    flag = 0;
                } else if (DS_FIELD_R(u32, arg0, 8) & 0x80000000) {
                    flag = 0;
                } else {
                    flag = 1;
                }
                func_02064cac(DS_FIELD_R(u16, arg0, 0x42), DS_FIELD_R(u16, arg0, 0x40),
                              (u8) ((DS_FIELD_R(u32, arg0, 0x10) << 18) >> 31), flag);
                *(u16 *) (DS_ADDR(data_02101b1c)[DS_GLOBAL(s32, data_027e02a4)] + idx * 12 + 8)  = 0xffff;
                *(u32 *) (DS_ADDR(data_02101b1c)[DS_GLOBAL(s32, data_027e02a4)] + idx * 12)      = 0;
                *(u16 *) (DS_ADDR(data_02101b1c)[DS_GLOBAL(s32, data_027e02a4)] + idx * 12 + 4)  = 0xffff;
                *(u16 *) (DS_ADDR(data_02101b1c)[DS_GLOBAL(s32, data_027e02a4)] + idx * 12 + 6)  = 0xffff;
                *(u8 *) (DS_ADDR(data_02101b1c)[DS_GLOBAL(s32, data_027e02a4)] + idx * 12 + 0xb) = 0;
            }
        }
        DS_FIELD_W(u16, arg0, 0x42, 0xffff);
        DS_FIELD_W(u16, arg0, 0x40, 0);
    } else {
        if (DS_FIELD_R(u16, arg0, 0x42) == 0xffff) {
            return;
        }
        {
            s32 flag;
            if (DS_GLOBAL(s32, data_027e02a8) & 0x200) {
                flag = 0;
            } else if (DS_FIELD_R(u32, arg0, 8) & 0x80000000) {
                flag = 0;
            } else {
                flag = 1;
            }
            func_02064cac(DS_FIELD_R(u16, arg0, 0x42), DS_FIELD_R(u16, arg0, 0x40),
                          (u8) ((DS_FIELD_R(u32, arg0, 0x10) << 18) >> 31), flag);
        }
        DS_FIELD_W(u16, arg0, 0x42, 0xffff);
        DS_FIELD_W(u16, arg0, 0x40, 0);
    }
}
