/* Converted from lsw2-cpp (func_0209444c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0209444c (452 bytes).
 *
 * Sets up the four texture slots of the object (0xb0, 0xc0, 0xd0, 0xe0),
 * uploads the two texture pages and the palette sizes returned by the
 * string helpers, and finally installs the callback pair of
 * DS_ADDR(data_020ff810) (slot 1 for mode 1/2, slot 0 otherwise).
 */
void func_0209444c(ds_ptr arg0, s32 arg1) {
    ds_ptr buf;
    ds_ptr s;
    ds_ptr n;

    func_02064fd0((s32)(arg0 + 0xB0u), 0x2000, 0xC0, 0, 0u);
    func_02064fd0((s32)(arg0 + 0xC0u), 0, 0xC0, 0, 0u);
    func_02064fd0((s32)(arg0 + 0xD0u), 0, 0xC0, 0, 0u);
    func_02064fd0((s32)(arg0 + 0xE0u), 0, 0x40, 0, 0u);

    buf = func_0205e818(0x2000u, 3u, 4);
    s = func_0205ab30(0xD78u);
    func_0205e6e0((s32)buf, (s32)s, 0x1000);
    s = func_0205ab30(0xA48u);
    func_0205e6e0((s32)(buf + 0x1000u), (s32)s, 0x1000);

    n = func_0205ab58(0xD7Du);
    func_020651d0(arg0 + 0xB0u, (s32)buf, (s32)n, 1);
    func_0205e860((s32)buf);
    n = func_0205ab58(0xD7Cu);
    func_020651d0(arg0 + 0xC0u, 0, (s32)n, 1);
    n = func_0205ab58(0xD7Bu);
    func_020651d0(arg0 + 0xD0u, 0, (s32)n, 1);
    n = func_0205ab58(0xA4Cu);
    func_020651d0(arg0 + 0xE0u, 0, (s32)n, 1);

    func_0205ab6c(0xD78u);
    func_0205ab6c(0xA48u);

    if (func_02093fa8(arg1) == 1u || func_02093fa8(arg1) == 2u) {
        DS_FIELD_W(u8, arg0, 0xF7, 1u);
        DS_FIELD_W(u32, arg0, 0xA8, DS_FIELD_R(u32, DS_ADDR(data_020ff810), 8));
        DS_FIELD_W(u32, arg0, 0xAC, DS_FIELD_R(u32, DS_ADDR(data_020ff810), 12));
    } else {
        DS_FIELD_W(u32, arg0, 0xA8, DS_FIELD_R(u32, DS_ADDR(data_020ff810), 0));
        DS_FIELD_W(u32, arg0, 0xAC, DS_FIELD_R(u32, DS_ADDR(data_020ff810), 4));
    }
    DS_FIELD_W(u16, arg0, 0xF0, 0u);
    DS_FIELD_W(u8, arg0, 0xF8, 1u);
}
