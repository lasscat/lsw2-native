/* Converted from lsw2-cpp (func_02004dec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02004dec (400 bytes).
 *
 * func_02004dec(obj, other) clears a flag word of obj, marks obj in the global
 * table data_02109104 and, depending on the object's role byte, hands the
 * object's role to the manager behind data_02107860 (a counter bump, a
 * "not found" bump and a release).  It then either plays the object's
 * "active" animation (bit 0x10000000 of obj+0x8) or marks it idle.
 */

void func_02004dec(ds_ptr arg0, ds_ptr arg1) {
    u8 v;
    s32 flag;
    s32 role;
    s32 idx;
    u16 kind;
    s32 x;

    flag = 1;
    DS_FIELD_W(u16, arg0, 0x6B6, 0);
    v = DS_FIELD_R(u8, arg0, 0x6BB);
    DS_FIELD_W(u8, DS_ADDR(data_02109104), v * 2, 1);
    role = DS_FIELD_R(u8, arg0, 0x5DA);
    if (role != 4) {
        if (DS_FIELD_R(u8, DS_GLOBAL(ds_ptr, data_02107860), 0x50) != 0) {
            if (arg1 != 0u) {
                idx = func_02093534(DS_ADDR(data_0210930c), arg1);
                if (idx != -1) {
                    flag = 0;
                    func_0209bca4(DS_GLOBAL(ds_ptr, data_02107860), (u8)idx);
                } else {
                    kind = DS_FIELD_R(u16, arg1, 0xC);
                    if (kind == 0x10) {
                        x = DS_FIELD_R(s32, arg1, 0x1BC);
                        if (x < 4) {
                            flag = 0;
                            func_0209bca4(DS_GLOBAL(ds_ptr, data_02107860), (u8)x);
                        }
                    } else if (kind == 0x8000) {
                        x = DS_FIELD_R(s32, arg1, 0x1BC);
                        if (x < 4) {
                            flag = 0;
                            func_0209bca4(DS_GLOBAL(ds_ptr, data_02107860), (u8)x);
                        }
                    }
                }
            }
            func_0209bcbc(DS_GLOBAL(ds_ptr, data_02107860), (u8)role);
            if (DS_FIELD_R(s32, DS_GLOBAL(ds_ptr, data_02107860), 0x10) != 0) {
                if (flag != 0) {
                    func_0209d050(DS_FIELD_R(s32, DS_GLOBAL(ds_ptr, data_02107860), 0x10),
                                  (u8)role);
                }
                func_0209cf60(DS_FIELD_R(s32, DS_GLOBAL(ds_ptr, data_02107860), 0x10), (u8)role);
            }
        }
    }

    if ((DS_FIELD_R(u32, arg0, 0x8) & 0x10000000) == 0x10000000) {
        DS_FIELD_R(u16, arg0, 0x1A8) |= 0x10;
        func_0202c498(arg0 + 0x5E0, 0xB);
        func_0202c500(arg0 + 0x5E0, 7);
        func_0202c2fc(arg0 + 0x5E0);
        func_02090584(DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), DS_FIELD_R(u8, arg0, 0x6BD),
                      DS_FIELD_R(u8, arg0, 0x6BC));
    } else {
        DS_FIELD_R(s32, arg0, 0x8) |= 0x800;
        func_0202c2fc(arg0 + 0x5E0);
        func_02004b78(arg0, 5);
    }
}
