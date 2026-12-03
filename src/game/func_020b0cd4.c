/* Converted from lsw2-cpp (func_020b0cd4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Partial interfaces: unknown virtuals retain their observed vtable slots.
 * Declarations only: the original vtables remain in the ROM data. */
/* Lowered decl-only C++ vtable class ObjectB0CD4 to DS_VCALL */

/* Lowered decl-only C++ vtable class ObjectB348 to DS_VCALL */

class NodeB0CD4 {};

void func_020b0cd4(ds_ptr self) {
    u32 world;
    u16 id;
    s32 i;
    u32 count;
    u8 c;
    u8 bufB[0x1c];
    u8 bufA[0x1c];

    if (DS_FIELD_R(u8, self, 6) != 0) {
        if (DS_FIELD_R(s8, self, 12) > 0) {
            DS_FIELD_W(s8, self, 12, DS_FIELD_R(s8, self, 12) - 1);
            if (DS_FIELD_R(s8, self, 12) == 0) {
                func_020b10f4(self);
            }
        }
    }
    world = DS_FIELD_R(u32, DS_ADDR(data_0210930c), 0x4c);
    if (DS_FIELD_R(u8, self, 7) == 0) {
        return;
    }
    if (DS_FIELD_R(u32, DS_ADDR(data_02102900), 0x48) != 0 || DS_FIELD_R(u32, DS_ADDR(data_02102900), 0x68) != 0) {
        return;
    }
    id = DS_FIELD_R(u16, data_021092f4->unknown00(0), 0x66);
    if (id == DS_FIELD_R(u16, DS_ADDR(data_02104d2c), 2)) {
        u32 p;
        if (DS_FIELD_R(u32, self, 0x10) == 0) {
            return;
        }
        p = DS_FIELD_R(u32, DS_ADDR(data_02102900), 4);
        if ((p ? DS_FIELD_R(u32, p, 4) : 0) != 0x23) {
            u32 q;
            if (DS_FIELD_R(u32, DS_ADDR(data_02102900), 0x48) == 0 && DS_FIELD_R(u32, DS_ADDR(data_02102900), 0x68) == 0) {
                q = DS_FIELD_R(u32, DS_ADDR(data_02102900), 0);
                if ((q ? DS_FIELD_R(u32, q, 4) : 0) == 4) {
                    if ((DS_GLOBAL(s32, data_027e02a8) & 0x40) == 0 && DS_FIELD_R(u8, self, 8) == 0 && DS_FIELD_R(u8, self, 13) == 0) {
                        if (func_02060198(DS_ADDR(data_02102900)) == 0 && DS_FIELD_R(u8, world, 0x5d6) == 0) {
                            func_0205ecc4(DS_ADDR(data_02102900), 0x23, 1, 0, 0, 0);
                            DS_GLOBAL(ds_ptr, data_0210b348)->unknown4c(0);
                        }
                    }
                }
            }
        }
        if (DS_FIELD_R(u8, self, 13) == 1) {
            if (DS_FIELD_R(u8, self, 8) == 0 && DS_FIELD_R(u8, DS_ADDR(data_02104d2c), 6) > 1) {
                func_02087088(DS_ADDR(data_02104d90));
                DS_FIELD_W(u16, bufB, 4, (u16) func_02062ae4(5000));
                bufB[6]                   = 0;
                func_020b04f0(DS_ADDR(data_0210794c), 10, bufB, 255);
                DS_GLOBAL(ds_ptr, data_021092f4)->unknown18(0);
                DS_FIELD_W(u8, self, 8, 1);
            }
            DS_FIELD_W(u8, self, 13, 0);
            return;
        }
        if (DS_FIELD_R(u8, self, 13) == 2) {
            func_020b111c(self, 0);
            func_020b10a8(self);
            DS_FIELD_W(u32, self, 0x10, 0);
            DS_FIELD_W(u8, self, 13, 0);
            func_02093c9c(DS_ADDR(data_0210930c));
            return;
        }
        return;
    } else {
        if (DS_FIELD_R(u32, self, 0x10) == 0) {
            for (i = 0; i < 16; i++) {
                if (func_020b0c60(id, i) != 0) {
                    if (func_020b0c60(DS_FIELD_R(u16, DS_ADDR(data_02104d2c), 2), i) == 0) {
                        DS_FIELD_W(u32, self, 0x10, i);
                        break;
                    }
                }
            }
        } else {
            if (DS_FIELD_R(u32, DS_ADDR(data_0210930c), 0x68) != 0) {
                func_02088b84(DS_ADDR(data_02104df4), (u8) func_020917b4(DS_ADDR(data_0210930c)));
                func_0205ecc4(DS_ADDR(data_02102900), 4, 0, 14, (s32) func_020917b4(DS_ADDR(data_0210930c)), 0);
                func_0205ecc4(DS_ADDR(data_02102900), 0x30, 1, 0, 0, 0);
            }
            func_020b111c(self, 0);
            func_020b10a8(self);
            DS_FIELD_W(u32, self, 0x10, 0);
            DS_FIELD_W(u8, self, 13, 0);
            return;
        }
    }
    DS_FIELD_W(u16, DS_ADDR(data_02104d2c), 2, id);
    count                               = 0;
    for (i = 0; i < func_02073044(); i++) {
        if (id & (1 << i)) {
            count = (count + 1) & 0xff;
        }
    }
    DS_FIELD_W(u8, DS_ADDR(data_02104d2c), 6, count);
    c                                  = count & 0xff;
    if (c > 1 && DS_FIELD_R(u8, self, 14) != c) {
        func_0205ce5c(DS_ADDR(data_021027f8), count & 0xff);
        func_02073054(DS_FIELD_R(u8, DS_ADDR(data_02104d2c), 6));
        bufA[1] = (u8) func_02073044();
        bufA[0] = DS_FIELD_R(u8, DS_ADDR(data_02104d2c), 6);
        func_020b04f0(DS_ADDR(data_0210794c), 19, bufA, 255);
    }
    DS_FIELD_W(u8, self, 14, DS_FIELD_R(u8, DS_ADDR(data_02104d2c), 6));
}
