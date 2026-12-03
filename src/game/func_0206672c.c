/* Converted from lsw2-cpp (func_0206672c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0206672c(s32 arg0, ds_ptr arg1_va) {
    s32 var_r0;
    s32 var_r2;
    ds_ptr var_r3;

    var_r0 = arg0;
    var_r3 = arg1_va;
    var_r2 = -1;
    if (var_r0 < 0) {
        DS_FIELD_W(s8, arg1_va, 0, 0x2D);
        var_r0 = 0 - var_r0;
        var_r3 += 1;
    }
    if (var_r0 >= 0x3B9ACA00) {
        DS_MMIO_W16(0x04000280, 0U);
        DS_MMIO_W32(0x04000280u + 0x10, var_r0);
        DS_MMIO_W32(0x04000280u + 0x18, 0x3B9ACA00);
        DS_MMIO_W32(0x04000280u + 0x1C, 0);
        do {

        } while (DS_MMIO_R16(0x04000280) & 0x8000);
        var_r0 = DS_MMIO_R32(0x040002A8u);
        do {

        } while (DS_MMIO_R16(0x04000280) & 0x8000);
        var_r2                              = DS_MMIO_R32(0x040002A0u);
        DS_FIELD_W(s8, var_r3, 0, var_r2 + 0x30);
        DS_FIELD_W(u8, var_r3, 1, (u8) DS_FIELD_R(u8, DS_ADDR(data_02104914), 1));
        var_r3 += 2;
    }
    if ((var_r0 >= 0x05F5E100) || (var_r2 != -1)) {
        DS_MMIO_W16(0x04000280, 0U);
        DS_MMIO_W32(0x04000280u + 0x10, var_r0);
        DS_MMIO_W32(0x04000280u + 0x18, 0x05F5E100);
        DS_MMIO_W32(0x04000280u + 0x1C, 0);
        do {

        } while (DS_MMIO_R16(0x04000280) & 0x8000);
        var_r0 = DS_MMIO_R32(0x040002A8u);
        do {

        } while (DS_MMIO_R16(0x04000280) & 0x8000);
        var_r2  = DS_MMIO_R32(0x040002A0u);
        DS_FIELD_W(s8, var_r3, 0, var_r2 + 0x30);
        var_r3 += 1;
    }
    if ((var_r0 >= 0x989680) || (var_r2 != -1)) {
        DS_MMIO_W16(0x04000280, 0U);
        DS_MMIO_W32(0x04000280u + 0x10, var_r0);
        DS_MMIO_W32(0x04000280u + 0x18, 0x989680);
        DS_MMIO_W32(0x04000280u + 0x1C, 0);
        do {

        } while (DS_MMIO_R16(0x04000280) & 0x8000);
        var_r0 = DS_MMIO_R32(0x040002A8u);
        do {

        } while (DS_MMIO_R16(0x04000280) & 0x8000);
        var_r2  = DS_MMIO_R32(0x040002A0u);
        DS_FIELD_W(s8, var_r3, 0, var_r2 + 0x30);
        var_r3 += 1;
    }
    if ((var_r0 >= 0xF4240) || (var_r2 != -1)) {
        DS_MMIO_W16(0x04000280, 0U);
        DS_MMIO_W32(0x04000280u + 0x10, var_r0);
        DS_MMIO_W32(0x04000280u + 0x18, 0xF4240);
        DS_MMIO_W32(0x04000280u + 0x1C, 0);
        do {

        } while (DS_MMIO_R16(0x04000280) & 0x8000);
        var_r0 = DS_MMIO_R32(0x040002A8u);
        do {

        } while (DS_MMIO_R16(0x04000280) & 0x8000);
        var_r2                              = DS_MMIO_R32(0x040002A0u);
        DS_FIELD_W(s8, var_r3, 0, var_r2 + 0x30);
        DS_FIELD_W(u8, var_r3, 1, (u8) DS_FIELD_R(u8, DS_ADDR(data_02104914), 1));
        var_r3 += 2;
    }
    if ((var_r0 >= 0x186A0) || (var_r2 != -1)) {
        DS_MMIO_W16(0x04000280, 0U);
        DS_MMIO_W32(0x04000280u + 0x10, var_r0);
        DS_MMIO_W32(0x04000280u + 0x18, 0x186A0);
        DS_MMIO_W32(0x04000280u + 0x1C, 0);
        do {

        } while (DS_MMIO_R16(0x04000280) & 0x8000);
        var_r0 = DS_MMIO_R32(0x040002A8u);
        do {

        } while (DS_MMIO_R16(0x04000280) & 0x8000);
        var_r2  = DS_MMIO_R32(0x040002A0u);
        DS_FIELD_W(s8, var_r3, 0, var_r2 + 0x30);
        var_r3 += 1;
    }
    if ((var_r0 >= 0x2710) || (var_r2 != -1)) {
        DS_MMIO_W16(0x04000280, 0U);
        DS_MMIO_W32(0x04000280u + 0x10, var_r0);
        DS_MMIO_W32(0x04000280u + 0x18, 0x2710);
        DS_MMIO_W32(0x04000280u + 0x1C, 0);
        do {

        } while (DS_MMIO_R16(0x04000280) & 0x8000);
        var_r0 = DS_MMIO_R32(0x040002A8u);
        do {

        } while (DS_MMIO_R16(0x04000280) & 0x8000);
        var_r2  = DS_MMIO_R32(0x040002A0u);
        DS_FIELD_W(s8, var_r3, 0, var_r2 + 0x30);
        var_r3 += 1;
    }
    if ((var_r0 >= 0x3E8) || (var_r2 != -1)) {
        DS_MMIO_W16(0x04000280, 0U);
        DS_MMIO_W32(0x04000280u + 0x10, var_r0);
        DS_MMIO_W32(0x04000280u + 0x18, 0x3E8);
        DS_MMIO_W32(0x04000280u + 0x1C, 0);
        do {

        } while (DS_MMIO_R16(0x04000280) & 0x8000);
        var_r0 = DS_MMIO_R32(0x040002A8u);
        do {

        } while (DS_MMIO_R16(0x04000280) & 0x8000);
        var_r2                              = DS_MMIO_R32(0x040002A0u);
        DS_FIELD_W(s8, var_r3, 0, var_r2 + 0x30);
        DS_FIELD_W(u8, var_r3, 1, (u8) DS_FIELD_R(u8, DS_ADDR(data_02104914), 1));
        var_r3 += 2;
    }
    if ((var_r0 >= 0x64) || (var_r2 != -1)) {
        DS_MMIO_W16(0x04000280, 0U);
        DS_MMIO_W32(0x04000280u + 0x10, var_r0);
        DS_MMIO_W32(0x04000280u + 0x18, 0x64);
        DS_MMIO_W32(0x04000280u + 0x1C, 0);
        do {

        } while (DS_MMIO_R16(0x04000280) & 0x8000);
        var_r0 = DS_MMIO_R32(0x040002A8u);
        do {

        } while (DS_MMIO_R16(0x04000280) & 0x8000);
        var_r2  = DS_MMIO_R32(0x040002A0u);
        DS_FIELD_W(s8, var_r3, 0, var_r2 + 0x30);
        var_r3 += 1;
    }
    if ((var_r0 >= 0xA) || (var_r2 != -1)) {
        DS_MMIO_W16(0x04000280, 0U);
        DS_MMIO_W32(0x04000280u + 0x10, var_r0);
        DS_MMIO_W32(0x04000280u + 0x18, 0xA);
        DS_MMIO_W32(0x04000280u + 0x1C, 0);
        do {

        } while (DS_MMIO_R16(0x04000280) & 0x8000);
        var_r0 = DS_MMIO_R32(0x040002A8u);
        do {

        } while (DS_MMIO_R16(0x04000280) & 0x8000);
        DS_FIELD_W(s8, var_r3, 0, DS_MMIO_R32(0x040002A0u) + 0x30);
        var_r3 += 1;
    }
    DS_FIELD_W(s8, var_r3, 0, var_r0 + 0x30);
    DS_FIELD_W(s8, var_r3, 1, 0);
    return arg1_va;
}
