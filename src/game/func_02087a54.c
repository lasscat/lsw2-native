/* Converted from lsw2-cpp (func_02087a54) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02087a54(ds_ptr arg0, s32 arg1, s32 arg2, ds_ptr arg3) {
    ds_ptr cur;
    ds_ptr obj;

    DS_UNUSED(arg2);

    cur = DS_FIELD_R(ds_ptr, arg0, 0xC4);
    if (cur != 0) {
        DS_VCALL(cur, 0x04u, void (*)(ds_ptr), cur);
    }
    DS_FIELD_W(ds_ptr, arg0, 0xC4, 0);
    if (DS_FIELD_R(u8, arg0, 0xC9) != 0) {
        DS_FIELD_W(u8, arg0, 0xC9, 0u);
        func_0208816c(arg0);
    }
    func_020887e0(arg0 + 0xE8u);
    func_020536a8(arg0 + 0x30u, 0);
    switch (arg1) {
        case 0:
            obj = func_0205e80c(0x2Cu, 3u, 4);
            if (obj != 0) {
                obj = func_0206e1e8(obj,
                                    (s32)arg0,
                                    (s32)(arg0 + 0x28u),
                                    (s32)(arg0 + 0x68u),
                                    DS_FIELD_R(s32, arg3, 0),
                                    DS_FIELD_R(s32, arg3, 4),
                                    DS_FIELD_R(s32, arg3, 8),
                                    DS_FIELD_R(s32, arg3, 0xC),
                                    DS_FIELD_R(s32, arg3, 0x10));
            }
            DS_FIELD_W(ds_ptr, arg0, 0xC4, obj);
            return;
        case 1:
            if (func_02093fa8(DS_FIELD_R(s32, arg3, 0)) == 1u ||
                func_02093fa8(DS_FIELD_R(s32, arg3, 0)) == 2u) {
                DS_FIELD_W(u8, arg0, 0xC8, 1u);
            }
            obj = func_0205e80c(0x38u, 3u, 4);
            if (obj != 0) {
                obj = func_020682c4(obj,
                                    (s32)arg0,
                                    (s32)(arg0 + 0x28u),
                                    (s32)(arg0 + 0x68u),
                                    DS_FIELD_R(s32, arg3, 0),
                                    DS_FIELD_R(s32, arg3, 4),
                                    DS_FIELD_R(u8, arg0, 0xC8));
            }
            DS_FIELD_W(ds_ptr, arg0, 0xC4, obj);
            DS_FIELD_W(u8, arg0, 0xC9, 1u);
            return;
        case 3:
            func_0208837c(arg0 + 0xE8u, 0, (s32)DS_FIELD_R(u8, arg0, 0xC8));
            obj = func_0205e80c(0x28u, 3u, 4);
            if (obj != 0) {
                obj = func_02075d00(obj, (s32)arg0);
            }
            DS_FIELD_W(ds_ptr, arg0, 0xC4, obj);
            func_020536a8(arg0 + 0x30u, 1);
            return;
    }
}
