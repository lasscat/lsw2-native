/* Converted from lsw2-cpp (func_020b462c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b462c(s32 arg0) {
    ds_ptr obj = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210dafc), (u32)arg0 * 4u);

    if (obj == 0u) {
        return;
    }
    DS_GLOBAL(ds_ptr, data_0210daf0) = obj;
    if (DS_FIELD_R(u8, obj, 0x25u) != 1u) {
        return;
    }
    if ((DS_FIELD_R(u32, obj, 0x18u) == 0u) ||
        (SND_IsFinishedCommandTag((s32)DS_FIELD_R(u32, obj, 0x18u)) != 0)) {
        func_020b8688();
    }
    if (DS_FIELD_R(u8, DS_GLOBAL(ds_ptr, data_0210daf0), 0x35u)-- == 0u) {
        DS_FIELD_W(u8, DS_GLOBAL(ds_ptr, data_0210daf0), 0x35u, 0u);
        DS_FIELD_R(u8, DS_GLOBAL(ds_ptr, data_0210daf0), 0x27u)--;
        if (DS_FIELD_R(u8, DS_GLOBAL(ds_ptr, data_0210daf0), 0x27u) == 0u) {
            DS_FIELD_W(u8, DS_GLOBAL(ds_ptr, data_0210daf0), 0x27u,
                       DS_FIELD_R(u8, DS_GLOBAL(ds_ptr, data_0210daf0), 0x2Cu));
            if (DS_FIELD_R(u8, DS_GLOBAL(ds_ptr, data_0210daf0), 0x34u)-- == 0u) {
                DS_FIELD_W(u8, DS_GLOBAL(ds_ptr, data_0210daf0), 0x34u, 0u);
                if (DS_FIELD_R(u16, DS_GLOBAL(ds_ptr, data_0210daf0), 0x1Eu)-- == 0u) {
                    if (func_020b5bd4() == 1) {
                        return;
                    }
                    DS_FIELD_R(u16, DS_GLOBAL(ds_ptr, data_0210daf0), 0x1Eu)--;
                }
                func_020b5d3c();
            }
            if ((DS_FIELD_R(u8, DS_GLOBAL(ds_ptr, data_0210daf0), 0x2Du) & 0x10u) == 0u) {
                func_020b73e0();
            }
        } else {
            func_020b73e0();
        }
    } else {
        func_020b73e0();
    }
    func_020b8a90();
    func_020b7dc4();
    DS_FIELD_W(u32, DS_GLOBAL(ds_ptr, data_0210daf0), 0x18u,
               (u32)SND_GetCurrentCommandTag());
}
