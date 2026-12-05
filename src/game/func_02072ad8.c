/* Converted from lsw2-cpp (func_02072ad8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable classes Manager72AD8 / Item72AD8 to DS_VCALL.
 * Observed vtable slots: 0x48, 0x30, 0x00 (twice), 0x40. */

void func_02072ad8(void) {
    /* ldr r1,.L_02072bac / mov r2,#0 / strb r2,[r1,#0] */
    DS_FIELD_W(u8, DS_ADDR(data_02104344), 0x0, 0u);

    /* mgr = DS_GLOBAL(ds_ptr, data_0210b348) (ldr r0,[&global,#0]);
     * ldr r2,[r2,#0x48]/blx r2 with r1=0x4e20 -> slot 0x48, receiver=mgr */
    DS_VCALL(DS_GLOBAL(ds_ptr, data_0210b348), 0x48u,
             void (*)(ds_ptr, u32), DS_GLOBAL(ds_ptr, data_0210b348), 0x4e20u);

    /* ldr r1,.L_02072bb4 (0x400141); ldr r2,[r2,#0x30]/blx r2 -> slot 0x30 */
    DS_VCALL(DS_GLOBAL(ds_ptr, data_0210b348), 0x30u,
             void (*)(ds_ptr, u32), DS_GLOBAL(ds_ptr, data_0210b348), 0x400141u);

    /* ldr r1,[r1,#0]/blx r1 -> slot 0x00; cmp r0,#0 / bne .L_02072b54 */
    if (DS_VCALL(DS_GLOBAL(ds_ptr, data_0210b348), 0x0u,
                 s32 (*)(ds_ptr), DS_GLOBAL(ds_ptr, data_0210b348)) == 0) {
        /* .L_02072b38: bl func_02072cd0 ; slot 0x00 again ; beq loop */
        do {
            func_02072cd0();
        } while (DS_VCALL(DS_GLOBAL(ds_ptr, data_0210b348), 0x0u,
                          s32 (*)(ds_ptr), DS_GLOBAL(ds_ptr, data_0210b348)) == 0);
    }

    /* .L_02072b54: ldr r0,.L_02072bb8 (0x704) / mov r1,#3 / mov r2,#4
     * bl func_0205e80c ; cmp r0,#0 / beq .L_02072b70 ; bl func_020af214 */
    ds_ptr scene = func_0205e80c(0x704u, 3u, 4);
    if (scene != 0u) {
        scene = func_020af214(scene);
    }
    /* ldr r2,.L_02072bbc / str r0,[r2,#0] */
    DS_GLOBAL(ds_ptr, data_021092f4) = scene;

    /* ldr r1,.L_02072bc0 (data_020ee000) / mov r2,#0
     * ldr r3,[r3,#0x40]/blx r3 -> slot 0x40, receiver=mgr */
    DS_VCALL(DS_GLOBAL(ds_ptr, data_0210b348), 0x40u,
             void (*)(ds_ptr, ds_ptr, u32), DS_GLOBAL(ds_ptr, data_0210b348),
             DS_ADDR(data_020ee000), 0u);

    /* ldr r0,.L_02072bc4 / mov r1,#0 / strb [r0,#0x13] / strh [r0,#0xc] */
    DS_FIELD_W(u8, DS_ADDR(data_02104d20), 0x13, 0u);
    DS_FIELD_W(u16, DS_ADDR(data_02104d20), 0xc, 0u);
}
