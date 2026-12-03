/* Converted from lsw2-cpp (func_02066ed0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02066ed0(ds_ptr arg0, ds_ptr arg1) {
    ds_ptr ptr;
    void *p;
    u32 i;
    s32 slot;
    if (DS_FIELD_R(u16, arg0, 0xC18) == 0) {
        return;
    }
    p = DS_FIELD_R(ds_ptr, arg0, 0xC);
    if (p != 0) {
        p = (void *) func_020e4600(p, 2, 0x28, 0, DS_ADDR(func_02067118), 0);
    }
    DS_FIELD_W(ds_ptr, arg0, 4, p);
    DS_FIELD_W(ds_ptr, arg0, 0xC, DS_FIELD_R(ds_ptr, arg0, 0xC) + 0x58);
    ptr                           = arg1;
    slot                          = 0;
    i                             = 0;
    while (i < (u32) DS_FIELD_R(u16, arg0, 0xC18)) {
        if (i == 0 || i == (u32) DS_FIELD_R(u16, arg0, 0xC14)) {
            void *dst = (void *) ((u32) DS_FIELD_R(ds_ptr, arg0, 4) + (u32) slot * 0x28);
            slot++;
            func_02067154(dst, arg0, ptr, (s32) i);
        }
        ptr = (void *) (ptr + *(u16 *) ptr);
        i++;
    }
}
