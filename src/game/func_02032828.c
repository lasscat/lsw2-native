/* Converted from lsw2-cpp (func_02032828) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

#define ENT(self) DS_FIELD_R(ds_ptr, self, 4)
#define F5FC(self) DS_FIELD_R(ds_ptr, ENT(self), 0x5fc)
#define F604(self) DS_FIELD_R(ds_ptr, ENT(self), 0x604)
#define IDX(p) DS_FIELD_R(u8, p, 8)

void func_02032828(ds_ptr self) {
    s32 flag;
    s32 idx;
    s32 v1;
    s32 v2;
    s32 v3;

    if (DS_FIELD_R(u16, self, 0x18) != 0) {
        DS_FIELD_R(u16, self, 0x18)--;
        if (DS_FIELD_R(u16, self, 0x18) == 0) {
            DS_FIELD_R(u8, self, 0xc) |= 1;
            return;
        }
    }
    DS_FIELD_R(u16, self, 0x1a)++;
    if (DS_FIELD_R(u8, self, 0x1c) == 0) {
        return;
    }
    if (F5FC(self) == 0) {
        return;
    }
    if (func_0202cb44((u8 *) ENT(self) + 0x5e0) == 0) {
        return;
    }
    flag = 0;
    idx  = DS_FIELD_R(s32, F604(self), 8);
    if (IDX(F5FC(self)) == 4) {
        func_0202cbd4(&v1, F5FC(self));
        if (idx < v1) {
            if (DS_FIELD_R(u16, self, 0x18) > 6) {
                flag = 1;
            }
        }
    } else {
        func_0202cbf4(&v2, F5FC(self));
        if (idx > v2) {
            if (DS_FIELD_R(u16, self, 0x18) < 15) {
                flag = 1;
            }
        } else {
            func_0202cbd4(&v3, F5FC(self));
            if (idx < v3) {
                if (DS_FIELD_R(u16, self, 0x18) > 2) {
                    flag = 1;
                }
            }
        }
    }
    if (flag == 0) {
        if (func_0202c59c((u8 *) ENT(self) + 0x5e0, &DS_FIELD_R(u32, self, 0x10), &DS_FIELD_R(u32, self, 0x14)) != 0) {
            if (DS_FIELD_R(u16, self, 0x18) < 15) {
                flag = 1;
            }
        } else if (DS_FIELD_R(u32, self, 0x10) <= 1 && DS_FIELD_R(u32, self, 0x14) >= 2 &&
                   DS_FIELD_R(u16, self, 0x1a) < 15) {
            flag = 1;
        }
    }
    if (flag != 0) {
        DS_FIELD_R(u8, self, 0xc) |= 1;
    }
}
