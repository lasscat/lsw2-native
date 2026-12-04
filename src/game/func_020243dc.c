/* Converted from lsw2-cpp (func_020243dc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020243dc (356 bytes).
 * Names and types are inferred from the binary.
 */

ds_ptr func_020243dc(ds_ptr arg0, u32 arg1, ds_ptr arg2, ds_ptr arg3) {
    func_02011384(arg0, arg1, arg2, arg3);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fd9b0));
    func_020e46bc(arg0 + 0x220, 2, 8, DS_ADDR(func_02024540), DS_ADDR(func_02024550));
    DS_FIELD_R(s32, arg0, 0x8) &= ~0x1000000;
    DS_FIELD_W(s8, arg0, 0x1bc, 0);
    func_0205e624(arg0 + 0x220, 0, 0x10);
    DS_FIELD_W(s8, arg0, 0x230, (arg1 == 0xa4) ? 1 : 2);
    DS_FIELD_W(s8, arg0, 0x231, 0);
    DS_FIELD_W(s8, arg0, 0x232, 0);
    DS_FIELD_W(s8, arg0, 0x1d8, 0);
    DS_FIELD_W(u16, arg0, 0x234, 0);
    DS_FIELD_W(s8, arg0, 0x236, 0);
    DS_FIELD_W(s32, arg0, 0x238, 0);
    DS_FIELD_W(s32, arg0, 0x218, 0);
    switch (arg1) {
        case 0x2b:
            DS_FIELD_W(s8, arg0, 0x21c, 0x5f);
            break;
        case 0x115:
            DS_FIELD_W(s8, arg0, 0x21c, 0x11);
            break;
        case 0x187:
            DS_FIELD_W(s8, arg0, 0x21c, 0xf);
            break;
        case 0xa4:
            DS_FIELD_W(s32, arg0, 0x84, 3);
            DS_FIELD_R(u16, arg0, 0x210) |= 1;
            DS_FIELD_W(s8, arg0, 0x21c, 0x3c);
            break;
        case 0x96:
            DS_FIELD_W(s32, arg0, 0x84, 3);
            DS_FIELD_R(u16, arg0, 0x210) |= 1;
            /* fall through */
        case 0x18:
        case 0x4a:
        case 0x85:
        default:
            DS_FIELD_W(s8, arg0, 0x21c, 0x40);
            break;
    }
    return arg0;
}
