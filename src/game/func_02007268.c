/* Converted from lsw2-cpp (func_02007268) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02007268(ds_ptr arg0) {
    u32 v;
    ds_ptr p;

    if (DS_FIELD_R(u8, arg0, 0x6ba) == 0 && DS_FIELD_R(u8, arg0, 0x1ad) == 0) {
        v = (u32)func_020111b0(arg0, DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, arg0, 0x6ac), 0x194));
        switch (v) {
        case 0x100:
        case 0x1000:
            func_02004b78(arg0, 0x1e);
            break;
        case 0x200:
        case 0x400:
        case 0x400000:
        case 0x1000000:
            func_02004b78(arg0, 0x24);
            break;
        case 0x800:
            func_02004b78(arg0, 0x2b);
            break;
        case 0x800000:
            func_02004b78(arg0, 0x2a);
            break;
        case 0x4000000:
            func_02004b78(arg0, 0x2a);
            break;
        case 0x2000:
        case 0x4000:
        case 0x8000:
        case 0x10000:
        case 0x40000:
        case 0x80000:
        case 0x200000:
        case 0x8000000:
        case 0x10000000:
            func_02004b78(arg0, 0x2f);
            break;
        case 0x20:
            p = DS_FIELD_R(ds_ptr, arg0, 0x6ac);
            if (DS_FIELD_R(u16, p, 0xc) == 4) {
                DS_ICALL(DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, p, 0), 0x38),
                         void (*)(ds_ptr, ds_ptr), p, arg0);
            }
            break;
        }
    }
}
