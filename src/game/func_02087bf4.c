/* Converted from lsw2-cpp (func_02087bf4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* func_02087bf4 (0x02087bf4, 0xf0 bytes)
 *
 * Per frame update of the object: it flushes a pending "rebuild" request,
 * checks the zoom ratio against the current camera distance and drops the
 * "dirty" flag of the sub object at +0xd4 when the ratio gets too small.
 * Finally the cached value at +0xdc is refreshed and the object is updated.
 *
 * The original code keeps two copies of the Q12 constant 100.0 in the
 * outgoing argument slots of the frame; the address taken locals below
 * reproduce those two stores.  The scale factor is read through a volatile
 * access because the original code loads it before the call to
 * func_0208559c() and keeps it in a callee saved register across the call.
 */

void func_02087bf4(ds_ptr p) {
    s32 scale;
    s32 scale2;
    s32 v;
    s32 w;

    if (DS_FIELD_R(u8, p, 0xca) != 0) {
        return;
    }
    if (DS_FIELD_R(u8, p, 0xcc) != 0) {
        DS_FIELD_W(u8, p, 0xcc, 0);
        func_02087ce4(p, 5, 1, 0);
    }
    if ((DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, p, 0xd4), 8) & 1) == 1) {
        s32 den                      = DS_FIELD_R(s32, p, 0xe0) << 12;
        s32 q                        = FX_Div(func_0208559c(DS_ADDR(data_02104d94)) << 12, den);
        DS_FIELD_W(s32, &scale, 0, 100 << 12);
        DS_FIELD_W(s32, &scale2, 0, 100 << 12);
        v                            = ((s32) (((((s64) q * scale) + 0x800) >> 12))) >> 12;
        if (v < 100) {
            DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, p, 0xd4), 8) &= ~1;
        }
    }
    if ((DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, p, 0xd4), 8) & 1) == 1) {
        return;
    }
    w = func_0208559c(DS_ADDR(data_02104d94));
    if (w == DS_FIELD_R(s32, p, 0xdc)) {
        return;
    }
    DS_FIELD_W(s32, p, 0xdc, w);
    func_02087e14(p);
}
