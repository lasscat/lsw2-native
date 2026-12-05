/* Converted from lsw2-cpp (func_020903f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020903f0(ds_ptr arg0, ds_ptr arg1, s32 arg2) {
    ds_ptr node;
    ds_ptr item;
    ds_ptr arr;
    s32 slot;
    u32 count;
    u32 n;
    u8 used;

    for (node = DS_FIELD_R(ds_ptr, arg1, 4); node != 0u; node = DS_FIELD_R(ds_ptr, node, 4)) {
        item = DS_FIELD_R(ds_ptr, node, 0);
        if (DS_FIELD_R(u16, item, 0xc) != 4) {
            continue;
        }
        arr = func_02017800((s32) item, 0);
        if (arr == 0u) {
            continue;
        }
        if (arg2 == 0) {
            count = 0;
            slot  = 1;
            /* The counting index has its own scope: that keeps the register
               allocator from moving it out of the shared callee-saved slot. */
            {
                u32 i;
                for (i = 0; i < 0x19; i++) {
                    if ((DS_FIELD_R(u8, arr, 0x1de + (u32)i * 2) == 0xFF) || (DS_FIELD_R(u8, arr, 0x1df + (u32)i * 2) == 0)) {
                        used = 0;
                    } else {
                        used = 1;
                    }
                    if (used != 0) {
                        count += 1;
                    }
                }
            }
            if (count != 0) {
                n = 0;
                while (n < count) {
                    if ((s32) item == func_02017800((s32) arr, (s32) n)) {
                        slot = 0;
                        break;
                    }
                    n += 1;
                }
            }
            if (slot == 0) {
                continue;
            }
            slot = 1;
            while (slot < 0x19) {
                if ((DS_FIELD_R(u8, arr, 0x1de + (u32)slot * 2) == 0xFF) || (DS_FIELD_R(u8, arr, 0x1df + (u32)slot * 2) == 0)) {
                    used = 0;
                } else {
                    used = 1;
                }
                if (used == 0) {
                    DS_FIELD_W(u8, arr, 0x1de + (u32)slot * 2, DS_FIELD_R(u8, item, 0x88));
                    DS_FIELD_W(u8, arr, 0x1df + (u32)slot * 2, DS_FIELD_R(u8, item, 0x89));
                    break;
                }
                slot += 1;
            }
            DS_FIELD_W(u8, arr, 0x1dc, DS_FIELD_R(u8, arr, 0x1dc) + 1);
        } else {
            slot = 1;
            while (slot < 0x19) {
                if ((DS_FIELD_R(u8, arr, 0x1de + (u32)slot * 2) == 0xFF) || (DS_FIELD_R(u8, arr, 0x1df + (u32)slot * 2) == 0)) {
                    used = 0;
                } else {
                    used = 1;
                }
                if (used == 0) {
                    DS_FIELD_W(u8, arr, 0x1de + (u32)slot * 2, DS_FIELD_R(u8, item, 0x88));
                    DS_FIELD_W(u8, arr, 0x1df + (u32)slot * 2, DS_FIELD_R(u8, item, 0x89));
                    break;
                }
                slot += 1;
            }
            DS_FIELD_W(u8, arr, 0x1dc, DS_FIELD_R(u8, arr, 0x1dc) + 1);
        }
    }
}
