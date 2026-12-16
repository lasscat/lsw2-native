/* Converted from lsw2-cpp (func_02042da0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Obj to DS_VCALL */

typedef void (*obj_method_fn)(ds_ptr, s32, s32, s32, s32);

void func_02042da0(ds_ptr arg0) {
    s32 flag;

    switch (DS_FIELD_R(u8, arg0, 0x0du)) {
        case 0: {
            ds_ptr obj = DS_FIELD_R(ds_ptr, arg0, 0x04u);
            ds_ptr other;
            if ((DS_FIELD_R(s32, obj, 0x1b8u) & 0x2000000) != 0 &&
                DS_FIELD_R(s32, arg0, 0x10u) != 0) {
                other = DS_FIELD_R(ds_ptr, arg0, 0x10u);
                DS_VCALL(obj, 0x24u, obj_method_fn, obj, 0x6b, 1, 1, 0);
                func_02001990(obj, 0);
                DS_FIELD_W(s32, arg0, 0x14u, (s32)func_020aa8f0(game_camera_get(),
                                                               (s32)(other + 0xb0u),
                                                               1, 0, 0xffu, 0u));
                func_02018200(obj, other, 0);
                flag = DS_FIELD_R(ds_ptr, other, 0x34u) != 0u;
                if (flag) {
                    func_02006b74(obj,
                                  DS_FIELD_R(ds_vec3,
                                             (ds_ptr)(DS_FIELD_R(ds_ptr, other, 0x34u) + 0x04u),
                                             0u));
                }
                DS_FIELD_W(u8, arg0, 0x0du, 1u);
                return;
            }
            DS_FIELD_W(u8, obj, 0x6bau, 0u);
            DS_FIELD_W(u8, arg0, 0x0cu, (u8)(DS_FIELD_R(u8, arg0, 0x0cu) | 1u));
            return;
        }
        case 1: {
            ds_ptr other = DS_FIELD_R(ds_ptr, arg0, 0x10u);
            if (((DS_FIELD_R(u16, other, 0x14eu) << 30) >> 31) == 1u) {
                DS_FIELD_W(u8, arg0, 0x0du, 4u);
                return;
            }
            flag = DS_FIELD_R(ds_ptr, other, 0x34u) != 0u;
            if (flag) {
                func_02006b74(DS_FIELD_R(ds_ptr, arg0, 0x04u),
                              DS_FIELD_R(ds_vec3,
                                         (ds_ptr)(DS_FIELD_R(ds_ptr, other, 0x34u) + 0x04u),
                                         0u));
            }
            return;
        }
        case 4: {
            ds_ptr obj = DS_FIELD_R(ds_ptr, arg0, 0x04u);
            func_020aa84c(game_camera_get(),
                          (s32)(DS_FIELD_R(ds_ptr, arg0, 0x10u) + 0xb0u));
            DS_FIELD_W(u8, obj, 0x6bau, 0u);
            DS_VCALL(obj, 0x24u, obj_method_fn, obj, 0, 1, 1, 0);
            func_02001990(obj, 1);
            DS_FIELD_W(u8, arg0, 0x0cu, (u8)(DS_FIELD_R(u8, arg0, 0x0cu) | 1u));
            return;
        }
        default:
            return;
    }
}
