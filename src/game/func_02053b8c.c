/* Converted from lsw2-cpp (func_02053b8c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02053b8c (160 bytes).
 *
 * Writes one 16 bit palette entry into the frame buffer. The position is
 * computed from the object data (func_02053b14 gives the VRAM base,
 * func_02053ce4 the pixel size) and the two coordinates; when the object is
 * in the "packed" mode the coordinates are halved and only one byte of the
 * destination half word is replaced.
 */

void func_02053b8c(ds_ptr arg0, s32 arg1, s32 arg2, u16 arg3) {
    ds_ptr base;
    s32 size;
    s32 x;
    s32 y;
    ds_ptr p;

    if (func_020539c8(arg0) != 0) {
        base = (ds_ptr) func_02053b14(arg0);
        size = func_02053ce4(arg0);
        x    = (arg2 * size) / 2;
        y    = arg1 / 2;
        p    = (ds_ptr) ((u32) base + ((u32) x << 1) + ((u32) y << 1));
        if (arg1 & 1) {
            DS_FIELD_W(u16, p, 0, (DS_FIELD_R(u16, p, 0) & 0xff) | ((u32) arg3 << 8));
        } else {
            DS_FIELD_W(u16, p, 0, (DS_FIELD_R(u16, p, 0) & 0xff00) | arg3);
        }
    } else {
        base = (ds_ptr) func_02053b14(arg0);
        size = func_02053ce4(arg0);
        p    = (ds_ptr) ((u32) base + ((u32) (arg2 * size) << 1) + ((u32) arg1 << 1));
        DS_FIELD_W(u16, p, 0, arg3);
    }
}
