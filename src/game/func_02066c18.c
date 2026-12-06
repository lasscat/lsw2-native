/* Converted from lsw2-cpp (func_02066c18) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;
    u8 b;
    u8 pad;} Ent;

u8 func_02066c18(u32 arg0) {
    u32 var_ip;

    if (arg0 == 0) {
        return 0U;
    }
    for (var_ip = 0; var_ip < 0x3FU; var_ip++) {
        if (arg0 == DS_PTR(Ent, DS_ADDR(data_020edca2))[var_ip].v) {
            return (DS_PTR(u8, DS_ADDR(data_020edca4)))[var_ip * 4];
        }
    }
    if (((arg0 >= 0x20U) && (arg0 <= 0x7AU)) || (arg0 == 0xAU)) {
        return (u8) arg0;
    }
    return 0x2DU;
}
