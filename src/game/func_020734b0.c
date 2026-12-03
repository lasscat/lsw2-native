/* Converted from lsw2-cpp (func_020734b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Manager734B0 to DS_VCALL */

typedef struct {
    u8 pad0[0xAA];
    u16 fAA;
    u16 fAC;
    u8 pad1;
    u8 fAF;
    u8 pad2;
    u8 fB1;} Sub;

typedef struct {
    u8 pad[0xE000];
    Sub sub;} Obj;

void func_020734b0(ds_ptr arg0) {
    char buf[52];
    if (DS_GLOBAL(ds_ptr, data_021092f4)->unknown1c() == 0) {
        if (DS_GLOBAL(u32, data_02104d44) != arg0->sub.fAA) {
            ds_sprintf(buf, DS_ADDR(data_020febd0), arg0->sub.fAA, DS_FIELD_R(u32, arg0, 0xA4));
        }
        DS_GLOBAL(u32, data_02104d44) = arg0->sub.fAA;
    } else {
        if (DS_GLOBAL(u32, data_02104d44) != arg0->sub.fAC) {
            ds_sprintf(buf, DS_ADDR(data_020febd0), arg0->sub.fAC, DS_FIELD_R(u32, arg0, 0xA4));
        }
        DS_GLOBAL(u32, data_02104d44) = arg0->sub.fAC;
    }
    if (DS_GLOBAL(ds_ptr, data_021092f4)->unknown1c() != 0) {
        if (arg0->sub.fAF == 0) {
            if (arg0->sub.fB1 != 0) {
                func_020b04f0(DS_ADDR(data_0210794c), 4, 0, 255);
                arg0->sub.fAF = 1;
            } else {
                func_020b04f0(DS_ADDR(data_0210794c), 5, 0, 255);
            }
        }
    }
    if (DS_GLOBAL(ds_ptr, data_021092f4)->unknown1c() != 0) {
        return;
    }
    if (arg0->sub.fAF == 0) {
        return;
    }
    func_02073750(arg0);
}
