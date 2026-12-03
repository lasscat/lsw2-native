/* Converted from lsw2-cpp (func_02068b90) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02068b90 (484 bytes).
 * Names and types are inferred from the binary.
 */

#define OBJ_IDX (DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A))
#define OBJ_A (DS_ADDR(data_02109358)[OBJ_IDX])
#define OBJ_B (DS_ADDR(data_02109358)[arg1])

s32 func_02068b90(s32 arg0, s32 arg1) {
    s32 var_r4;
    s32 var_r6;
    s32 temp;
    s32 var_b;
    u8 buf[0x1c];

    if (DS_GLOBAL(s32, data_027e02a8) & 0x400) {
        goto ret0;
    }
    if (DS_GLOBAL(s32, data_02104d90) & 1) {
        goto ret0;
    }
    if (DS_FIELD_R(u8, OBJ_A, 0x5D6) == 0) {
        goto body;
    }
ret0:
    return 0;
body:
    var_r4 = (((DS_FIELD_R(u32, OBJ_A, 8) & 0x2040803) == 1) & DS_FIELD_R(u8, OBJ_A, 0x40)) != 0;
    var_r6 = (((DS_FIELD_R(u32, OBJ_B, 8) & 0x2040803) == 1) & DS_FIELD_R(u8, OBJ_B, 0x40)) != 0;
    temp   = func_0200aef8((void *) (OBJ_A + 0xB0), (void *) (OBJ_B + 0xB0), 0x32000, (void *) OBJ_B, 0x32000);
    if (var_r4 && var_r6 && temp) {
        if (DS_FIELD_R(u8, OBJ_A, 0x6BA) == 0 && DS_FIELD_R(u8, OBJ_B, 0x6BA) == 0) {
            goto cont;
        }
    }
    func_020b8f70(0xB7, 0);
    return 0;
cont:
    func_02001688(0);
    var_b = OBJ_B;
    if (arg1 == OBJ_IDX) {
        goto err2;
    }
    if (func_0204a880((void *) (var_b + 0x5CE)) == 0) {
        goto cont2;
    }
err2:
    func_020b8f70(0xB7, 0);
    goto fin;
cont2:
    if (!(DS_GLOBAL(s32, data_027e02a8) & 0x40)) {
        func_020922f4(DS_ADDR(data_0210930c), OBJ_IDX, arg1);
        func_020b8f70(0xB4, 0);
        goto fin;
    } else {
        buf[0] = OBJ_IDX;
        buf[1] = arg1;
        func_020b04f0(DS_ADDR(data_0210794c), 0x2A, buf, 0xFF);
        func_020b8f70(0xB4, 0);
    }
fin:
    func_020016c0();
    return 1;
}
