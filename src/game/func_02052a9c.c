/* Converted from lsw2-cpp (func_02052a9c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02052a9c(ds_ptr arg0) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr pos = ds_stack_alloc(0xCu);
    ds_ptr p = ds_stack_alloc(0x8u);
    ds_ptr v = ds_stack_alloc(0xCu);
    ds_ptr t = ds_stack_alloc(0x48u);
    s32 obj;
    u16 w;
    s32 vz = DS_FIELD_R(s16, arg0, 4) << 12;
    s32 vy = DS_FIELD_R(s16, arg0, 2) << 12;
    s32 vx = DS_FIELD_R(s16, arg0, 0) << 12;

    DS_FIELD_W(s32, pos, 0x0, vx);
    DS_FIELD_W(s32, pos, 0x4, vy);
    DS_FIELD_W(s32, pos, 0x8, vz);
    w      = (u16) ((DS_FIELD_R(u16, arg0, 0xA) << 16) / 360);
    DS_FIELD_W(u16, p, 0x0, 0);
    DS_FIELD_W(u16, p, 0x2, w);
    DS_FIELD_W(u16, p, 0x4, 0);
    DS_FIELD_W(s32, v, 0x0, 0x1000);
    DS_FIELD_W(s32, v, 0x4, 0x1000);
    DS_FIELD_W(s32, v, 0x8, 0x1000);
    func_020accac(t, pos, p, v);
    obj = func_02015138(DS_FIELD_R(u16, arg0, 8), 0, t);
    func_0201f574(obj, DS_FIELD_R(u8, arg0, 0xD), DS_FIELD_R(u8, arg0, 0xC), DS_FIELD_R(u8, arg0, 0xF),
                  DS_FIELD_R(u8, arg0, 0xE));
    func_0208fec8(DS_FIELD_R(s32, DS_ADDR(data_0210930c), 0x68), obj);
    ds_stack_restore(mark);
    return obj;
}
