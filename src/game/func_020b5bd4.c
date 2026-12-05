/* Converted from lsw2-cpp (func_020b5bd4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020b5bd4 (360 bytes).
 * DS_GLOBAL(ds_ptr, data_0210daf0) points at the shared sound/animation object; the byte
 * offsets used below are the object's own field offsets.
 */

s32 func_020b5bd4(void) {
    ds_ptr p;
    ds_ptr arr;
    u8 c;

    p = DS_GLOBAL(ds_ptr, data_0210daf0);
    DS_FIELD_W(u8, p, 0x28, DS_FIELD_R(u8, p, 0x33));
    p = DS_GLOBAL(ds_ptr, data_0210daf0);
    if (!(DS_FIELD_R(u8, p, 0x26) & 2)) {
        goto loop_cond;
    loop_body:
        DS_FIELD_W(u8, p, 0x28, (u8) (DS_FIELD_R(u8, p, 0x28) + 1u));
        func_020b5ba8(5, 0, 1);
    loop_cond:
        p = DS_GLOBAL(ds_ptr, data_0210daf0);
        if (DS_FIELD_R(u8, p, 0x28) >= DS_FIELD_R(u8, p, 0x2e)) {
            goto loop_end;
        }
        arr = DS_FIELD_R(ds_ptr, p, 8);
        if (DS_FIELD_R(u8, arr, DS_FIELD_R(u8, p, 0x28)) != 0xfeu) {
            goto loop_end;
        }
        goto loop_body;
    loop_end:
        ;
    }
    p = DS_GLOBAL(ds_ptr, data_0210daf0);
    if (DS_FIELD_R(u8, p, 0x28) < DS_FIELD_R(u8, p, 0x2e)) {
        arr = DS_FIELD_R(ds_ptr, p, 8);
        c   = DS_FIELD_R(u8, arr, DS_FIELD_R(u8, p, 0x28));
        if (c == 0xffu) {
            goto check_flag;
        }
        if (c != 0xfeu) {
            goto advance;
        }
        if (!(DS_FIELD_R(u8, p, 0x26) & 2)) {
            goto advance;
        }
    }
check_flag:
    if (DS_FIELD_R(u8, p, 0x26) & 1) {
        DS_FIELD_W(u8, p, 0x28, 0);
        func_020b5ba8(1, 0, 1);
        goto advance;
    }
    func_020b8724();
    p = DS_GLOBAL(ds_ptr, data_0210daf0);
    DS_FIELD_W(u8, p, 0x25, 0);
    p = DS_GLOBAL(ds_ptr, data_0210daf0);
    func_020b5ba8(0, (s32) DS_FIELD_R(u8, p, 0x39), 1);
    p = DS_GLOBAL(ds_ptr, data_0210daf0);
    if (DS_FIELD_R(u8, p, 0x39) == 1) {
        func_020b4018(0);
        DS_FIELD_W(ds_ptr, DS_ADDR(data_0210daf0), 0, 0u);
    }
    return 1;
advance:
    p = DS_GLOBAL(ds_ptr, data_0210daf0);
    func_020b4364((s32) DS_FIELD_R(u8, p, 0x39),
                  DS_FIELD_R(u8, p, 0x28), DS_FIELD_R(u8, p, 0x32));
    p = DS_GLOBAL(ds_ptr, data_0210daf0);
    DS_FIELD_W(u8, p, 0x33, (u8) (DS_FIELD_R(u8, p, 0x28) + 1u));
    p = DS_GLOBAL(ds_ptr, data_0210daf0);
    DS_FIELD_W(u8, p, 0x32, 0);
    return 0;
}
