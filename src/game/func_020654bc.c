/* Converted from lsw2-cpp (func_020654bc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020654bc(u32 arg0, u32 arg1) {
    ds_ptr entry;
    u32 obj;
    u32 v;

    entry = (DS_ADDR(data_021047fc) + arg0 * 0x38) + arg1 * 0x1c;
    obj   = (u32)func_0205ab30(*DS_PTR(u16, entry));
    if (*DS_PTR(u16, entry + 2) == 0) {
        *DS_PTR(u32, entry + 0x4)  = obj;
        *DS_PTR(u16, entry + 0xa)  = *DS_PTR(u16, obj);
        *DS_PTR(u16, entry + 0xc)  = *DS_PTR(u16, obj + 2);
        *DS_PTR(u8,  entry + 0x8)  = *DS_PTR(u8, obj + 4);
        *DS_PTR(u8,  entry + 0xe)  = (u8)*DS_PTR(u32, DS_ADDR(data_020edc7c) + arg0 * 0x8);
        v = (u32)*DS_PTR(u8, obj + 0x7) + ((u32)*DS_PTR(u8, obj + 0x6) << 8);
        *DS_PTR(u32, entry + 0x10) = obj + v;
        v = (u32)*DS_PTR(u8, obj + 0xb) + ((u32)*DS_PTR(u8, obj + 0xa) << 8);
        *DS_PTR(u32, entry + 0x14) = obj + v;
        v = (u32)*DS_PTR(u8, obj + 0xf) + ((u32)*DS_PTR(u8, obj + 0xe) << 8);
        *DS_PTR(u32, entry + 0x18) = obj + v;
    }
    *DS_PTR(u16, entry + 2) = *DS_PTR(u16, entry + 2) + 1;
}
