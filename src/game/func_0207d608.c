/* Converted from lsw2-cpp (func_0207d608) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0207d608(ds_ptr arg0) {
    func_0205365c(DS_FIELD_R(s32, arg0, 0x10), 0);
    DS_FIELD_W(s32, arg0, 0x2C, 0x8C);
    DS_FIELD_W(s8, arg0, 0x27, 4);
    DS_FIELD_W(s8, arg0, 0x25, 0);
    func_0206574c(DS_FIELD_R(s32, arg0, 8), 6, -1);
    DS_FIELD_W(s32, arg0, 0, func_02093fd0(DS_FIELD_R(s32, arg0, 4)));
    func_0205e938(arg0 + 0x14, DS_ADDR(data_020eff10), 0xC, 1);
    func_0205ea38(arg0 + 0x14, 0);
    func_0205ea84(arg0 + 0x14, 1);
}
