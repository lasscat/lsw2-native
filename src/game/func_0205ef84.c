/* Converted from lsw2-cpp (func_0205ef84) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class AnimObject to DS_VCALL */

s32 func_0205ef84(ds_ptr self, s32 index, ds_ptr out_va) {
    u8 *out = (out_va != 0u) ? DS_PTR(u8, out_va) : NULL;
    s32 result = 0;
    if (DS_GLOBAL(u32, data_027e02a8) & (0x10 << index)) {
        if (func_02063948(index, 0) == 3) {
            DS_GLOBAL(u32, data_027e02a8) = DS_GLOBAL(u32, data_027e02a8) & ~(0x10 << index);
            u8 *states;
            if (*(u32 *) (self + index * 0x20 + 0x48) != 0 && ((states = self + 0x90), states[index] == 2)) {
                DS_GLOBAL(u32, data_027e02a8) = DS_GLOBAL(u32, data_027e02a8) | (4 << index);
                states[index] = 1;
                if (*(ds_ptr *) (self + index * 4) != 0) {
                    (*(ds_ptr *) (self + index * 4))->unknown10();
                    u8 *src                = (u8 *) *(ds_ptr *) (self + index * 4);
                    u8 *dest               = self + (index << 5);
                    *(u32 *) (dest + 0x08) = *(u32 *) (src + 0x04);
                    *(u32 *) (dest + 0x0c) = *(u32 *) (src + 0x08);
                    *(u32 *) (dest + 0x10) = *(u32 *) (src + 0x0c);
                    *(u32 *) (dest + 0x14) = *(u32 *) (src + 0x10);
                    *(u32 *) (dest + 0x18) = *(u32 *) (src + 0x14);
                    *(u32 *) (dest + 0x1c) = *(u32 *) (src + 0x18);
                    *(u32 *) (dest + 0x20) = *(u32 *) (src + 0x1c);
                    *(u32 *) (dest + 0x24) = *(u32 *) (src + 0x20);
                    if (*(ds_ptr *) (self + index * 4) != 0) {
                        (*(ds_ptr *) (self + index * 4))->unknown04();
                    }
                    *(ds_ptr *) (self + index * 4) = 0;
                    result                                     = 1;
                }
            } else {
                ds_ptr obj = *(ds_ptr *) (self + index * 4);
                if (obj != 0) {
                    DS_VCALL(obj, 0x14u, void (*)(ds_ptr, s32, s32, s32), obj, 8, 0, 0);
                }
            }
        }
        *out = 1;
    } else {
        if (*(u32 *) (self + index * 0x20 + 0x48) != 0) {
            {
                u8 flag = (*(u32 *) (self + index * 0x20 + 0x64) == 0);
                if (flag) {
                    func_02063ae0(index, 0);
                }
            }
            DS_GLOBAL(u32, data_027e02a8) |= (0x10 << index);
            u8 *rowptr      = self + index;
            rowptr[0x90]    = 2;
            ds_ptr obj = *(ds_ptr *) (self + index * 4);
            if (obj != 0) {
                DS_VCALL(obj, 0x14u, void (*)(ds_ptr, s32, s32, s32), obj, 7, 0, 0);
            }
        } else {
            *out = 1;
        }
    }
    return result;
}
