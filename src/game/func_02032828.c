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
    ds_ptr v1;
    ds_ptr v2;
    ds_ptr v3;
    ds_ptr mark;
    ds_ptr slots;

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
    if (func_0202cb44(ENT(self) + 0x5e0u) == 0) {
        return;
    }
    flag = 0;
    idx  = DS_FIELD_R(s32, F604(self), 8);

    /* ARM passes sp+0/+4/+8 as DS addresses to the two out-param helpers. */
    mark  = ds_stack_mark();
    slots = ds_stack_alloc(0xc);
    v3 = slots + 0;
    v2 = slots + 4;
    v1 = slots + 8;

    if (IDX(F5FC(self)) == 4) {
        func_0202cbd4(v1, F5FC(self));
        if (idx < DS_FIELD_R(s32, v1, 0)) {
            if (DS_FIELD_R(u16, self, 0x18) > 6) {
                flag = 1;
            }
        }
    } else {
        func_0202cbf4(v2, F5FC(self));
        if (idx > DS_FIELD_R(s32, v2, 0)) {
            if (DS_FIELD_R(u16, self, 0x18) < 15) {
                flag = 1;
            }
        } else {
            func_0202cbd4(v3, F5FC(self));
            if (idx < DS_FIELD_R(s32, v3, 0)) {
                if (DS_FIELD_R(u16, self, 0x18) > 2) {
                    flag = 1;
                }
            }
        }
    }
    if (flag == 0) {
        if (func_0202c59c(ENT(self) + 0x5e0u, (s32)(self + 0x10u), (s32)(self + 0x14u)) != 0) {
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
    ds_stack_restore(mark);
}
