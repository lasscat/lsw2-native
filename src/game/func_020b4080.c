/* Converted from lsw2-cpp (func_020b4080) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b4080(s32 arg0) {
    s32 i;
    s32 k;
    s32 bit;
    ds_ptr rec;
    ds_ptr obj;
    ds_ptr arr;
    s32 p;

    if (arg0 == 4) {
        for (i = 0; i < 3; i++) {
            func_020b4080(i);
        }
        return;
    }
    obj = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210dafc), (u32)arg0 * 4u);
    if (obj == 0u) {
        return;
    }
    DS_GLOBAL(ds_ptr, data_0210daf0) = obj;
    func_020b5ba8(6, 0, 1);
    if ((u8)(DS_FIELD_R(u8, DS_GLOBAL(ds_ptr, data_0210daf0), 0x25) + 0xFFu) <= 1u) {
        u32 mask = 0u;
        for (i = 0; i < 16; i++) {
            u8 chan_id = DS_FIELD_R(u8, DS_GLOBAL(ds_ptr, data_0210daf0), 0x39);
            if (chan_id == DS_FIELD_R(u8, DS_ADDR(data_0210dc20), (u32)i + 4u)) {
                func_020bb488(i, (s32)chan_id);
                mask |= 1u << (u32)i;
            }
            SND_StopTimer(mask, 0u, 0u, 0u);
        }
        DS_FIELD_W(u8, DS_GLOBAL(ds_ptr, data_0210daf0), 0x25, 0u);
    }
    if ((DS_FIELD_R(u8, DS_GLOBAL(ds_ptr, data_0210daf0), 0x2d) & 0x80u) != 0u) {
        if ((DS_FIELD_R(u8, DS_GLOBAL(ds_ptr, data_0210daf0), 0x26) & 4u) != 0u) {
            for (i = 1; i < (s32)DS_FIELD_R(u8, DS_GLOBAL(ds_ptr, data_0210daf0), 0x2f) + 1; i++) {
                rec = DS_FIELD_R(ds_ptr, DS_GLOBAL(ds_ptr, data_0210daf0), 4) + (u32)i * 0x20u;
                if ((DS_FIELD_R(u8, rec, 3) & 1u) != 0u) {
                    func_0205e5b0(DS_FIELD_R(s32, rec, 0xc));
                }
                if ((DS_FIELD_R(u8, rec, 3) & 2u) != 0u) {
                    func_0205e5b0(DS_FIELD_R(s32, rec, 0x10));
                }
                for (bit = 0; bit < 3; bit++) {
                    if ((DS_FIELD_R(u8, rec, 3) & (4u << (u32)bit)) != 0u) {
                        func_0205e5b0(DS_FIELD_R(s32, rec + (u32)bit * 4u, 0x14));
                    }
                }
            }
            for (i = 1; i < (s32)DS_FIELD_R(u8, DS_GLOBAL(ds_ptr, data_0210daf0), 0x30) + 1; i++) {
                arr = DS_FIELD_R(ds_ptr, DS_GLOBAL(ds_ptr, data_0210daf0), 0);
                p   = DS_FIELD_R(s32, arr, (u32)i * 0x24u);
                if (p != 0) {
                    func_0205e5b0(p);
                    arr = DS_FIELD_R(ds_ptr, DS_GLOBAL(ds_ptr, data_0210daf0), 0);
                    DS_FIELD_W(s32, arr, (u32)i * 0x24u, 0);
                }
            }
            for (k = 0; k < (s32)DS_FIELD_R(u8, DS_GLOBAL(ds_ptr, data_0210daf0), 0x31); k++) {
                arr = DS_FIELD_R(ds_ptr, DS_GLOBAL(ds_ptr, data_0210daf0), 0xc);
                func_0205e5b0(DS_FIELD_R(s32, arr, (u32)k * 4u));
            }
            func_0205e5b0(DS_FIELD_R(s32, DS_GLOBAL(ds_ptr, data_0210daf0), 8));
            DS_FIELD_W(u32, DS_GLOBAL(ds_ptr, data_0210daf0), 8, 0u);
            func_0205e5b0(DS_FIELD_R(s32, DS_GLOBAL(ds_ptr, data_0210daf0), 4));
            DS_FIELD_W(u32, DS_GLOBAL(ds_ptr, data_0210daf0), 4, 0u);
            func_0205e5b0(DS_FIELD_R(s32, DS_GLOBAL(ds_ptr, data_0210daf0), 0));
            DS_FIELD_W(u32, DS_GLOBAL(ds_ptr, data_0210daf0), 0, 0u);
            func_0205e5b0(DS_FIELD_R(s32, DS_GLOBAL(ds_ptr, data_0210daf0), 0xc));
            DS_FIELD_W(u32, DS_GLOBAL(ds_ptr, data_0210daf0), 0xc, 0u);
            p = DS_FIELD_R(s32, DS_ADDR(data_0210dafc), (u32)arg0 * 4u);
            func_0205e5b0(p);
            DS_FIELD_W(ds_ptr, DS_ADDR(data_0210dafc), (u32)arg0 * 4u, 0u);
            DS_GLOBAL(ds_ptr, data_0210daf0) = 0u;
        } else {
            DS_FIELD_W(ds_ptr, DS_ADDR(data_0210dafc), (u32)arg0 * 4u, 0u);
            DS_GLOBAL(ds_ptr, data_0210daf0) = 0u;
            DS_FIELD_W(s32, DS_ADDR(data_0210daf0), 0x18, 0);
        }
    }
    if (arg0 != 1) {
        return;
    }
    func_020b4018(0);
}
