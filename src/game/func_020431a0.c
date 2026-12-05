/* Converted from lsw2-cpp (func_020431a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Entity to DS_VCALL (slot 0x24). */

ds_ptr func_020431a0(ds_ptr self, ds_ptr arg1) {
    /* stm r6,{r2,r5}: [self+0]=data_020fdbc4, [self+4]=arg1. */
    DS_FIELD_W(ds_ptr, self, 0x0, DS_ADDR(data_020fdbc4));
    DS_FIELD_W(ds_ptr, self, 0x4, arg1);
    DS_FIELD_W(u8, self, 0xc, 0);
    DS_FIELD_W(u8, self, 0xd, 0);
    /* str r1,[r6,#0] overwrites the vptr word with data_020fe264. */
    DS_FIELD_W(ds_ptr, self, 0x0, DS_ADDR(data_020fe264));

    ds_ptr obj = func_0205e824(980);
    if (obj != 0) {
        DS_FIELD_W(ds_ptr, obj, 0x0, 0);
        func_02027ff0(obj + 0x4);
        DS_FIELD_W(ds_ptr, obj, 0xc, self);
        DS_FIELD_W(ds_ptr, obj, 0x14, 0);
        DS_FIELD_W(ds_ptr, obj, 0x18, 0);
        DS_FIELD_W(ds_ptr, obj, 0x1c, 0);
        DS_FIELD_W(ds_ptr, obj, 0x20, 0);
        DS_FIELD_W(u16, obj, 0x24, 0xffff);
        DS_FIELD_W(ds_ptr, obj, 0x28, 0);
        if (DS_FIELD_R(u16, obj, 0x24) != 0xffff) {
            func_0205ab6c(DS_FIELD_R(u16, obj, 0x24));
            DS_FIELD_W(u16, obj, 0x24, 0xffff);
            DS_FIELD_W(ds_ptr, obj, 0x28, 0);
        }
        ds_ptr res = func_0205ab1c(0xe5b);
        DS_FIELD_W(ds_ptr, obj, 0x28, res);
        if (res != 0) {
            DS_FIELD_W(u16, obj, 0x24, 0xe5b);
        }
        DS_FIELD_W(u16, obj, 0x2c, 0xffff);
        DS_FIELD_W(ds_ptr, obj, 0x30, 0);
        if (DS_FIELD_R(u16, obj, 0x2c) != 0xffff) {
            func_0205ab6c(DS_FIELD_R(u16, obj, 0x2c));
            DS_FIELD_W(u16, obj, 0x2c, 0xffff);
            DS_FIELD_W(ds_ptr, obj, 0x30, 0);
        }
        ds_ptr res2 = func_0205ab30(0x1044);
        DS_FIELD_W(ds_ptr, obj, 0x30, res2);
        if (res2 != 0) {
            DS_FIELD_W(u16, obj, 0x2c, 0x1044);
        }
        func_020bbfe8(obj + 0x34);
        func_020bbeb0(obj + 0x34, DS_FIELD_R(ds_ptr, obj, 0x28));
        func_020bbf78(obj + 0x34, (s32)(obj + 0x24), (s32)DS_FIELD_R(ds_ptr, obj, 0x30), 1);
        DS_FIELD_W(u8, obj, 0x3d0, 0);
        ds_ptr owner = DS_FIELD_R(ds_ptr, self, 0x4);
        DS_FIELD_W(ds_ptr, obj, 0x10, owner);
        DS_FIELD_W(ds_ptr, owner, 0x8, DS_FIELD_R(ds_ptr, owner, 0x8) | 0x2000000u);
    }
    DS_FIELD_W(ds_ptr, self, 0x10, obj);
    ds_ptr owner = DS_FIELD_R(ds_ptr, self, 0x4);
    DS_FIELD_W(ds_ptr, owner, 0x690, self);
    DS_VCALL(arg1, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), arg1, 0, 1, 1, 0);
    return self;
}
