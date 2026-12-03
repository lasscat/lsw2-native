/* Converted from lsw2-cpp (func_02085fb8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02085fb8 (460 bytes).
 *
 * Serialises one object (arg0) into the message stream that is managed by the
 * global state block data_02104364.  arg1 selects the slot the object belongs
 * to; it is the index into the slot arrays DS_ADDR(data_0210436f) and DS_ADDR(data_02104374) and
 * the index of the 12 byte record of DS_GLOBAL(s32, data_02104388).
 *
 * The read side of the same data is func_02085e88, which uses the matching
 * read helpers (func_02063118) instead of the write helpers (func_020632b4)
 * used here.
 */

s32 func_02085fb8(s32 arg0, u8 arg1) {
    u32 buf[2];
    u32 magic;
    s32 k;

    DS_GLOBAL(s32, data_027e02a8) |= 0x100;
    DS_ADDR(data_02104374)[arg1] = func_02085594((s32 *) ((DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A) * 0xC) + (arg0 + 4)));
    func_02087124(arg0);
    DS_ADDR(data_0210436f)[arg1] = DS_FIELD_R(u8, arg0, 0x455F);
    if (func_02063468() == 0) {
        return 0;
    }
    func_020631fc(arg1);
    func_02085e00(arg0, (arg1 * 0xC) + DS_ADDR(data_02104388));
    func_0208f0c8((DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A) * 0xC) + (arg0 + 4));
    func_0208c820(arg0 + 0x34);
    func_020632b4(arg0 + 0x52, 0x12);
    for (k = 0; k < 2; k++) {
        buf[k] = 0;
    }
    func_0205e6e0((u8 *) buf, arg0 + 0x4488, 8);
    buf[0] &= ~0x800;
    buf[0] &= ~0x400;
    func_020632b4((s32) buf, 8);
    func_020632b4(arg0 + 0x44CC, 0xD);
    func_020632b4(arg0 + 0x44DC, 0xD);
    func_020632b4(arg0 + 0x44EC, 0x20);
    func_020632b4(arg0 + 0x450C, 5);
    func_020632b4(arg0 + 0x4514, 4);
    func_020632b4(arg0 + 0x4518, 4);
    func_020632b4(arg0 + 0x451C, 3);
    func_020632b4(arg0 + 0x4520, 3);
    magic = 0x075BCD15;
    func_020632b4((s32) &magic, 4);
    func_0206325c(arg1);
    return func_020631b8(arg1) ? 1 : 0;
}
