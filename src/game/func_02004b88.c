/* Converted from lsw2-cpp (func_02004b88) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02004b88 (248 bytes).
 *
 * Looks up a value for the object byte at +0x6bb: bytes 0x54..0x63 index a
 * 12-byte entry table at DS_ADDR(data_020ff05c), otherwise the object's +0x6ea halfword
 * selects between a fixed-point table lookup and two _dmul based defaults.
 */

void func_02004b88(ds_ptr out_va, ds_ptr obj, s32 idx) {
    volatile s32 tmp;
    u8 b;
    u16 id;
    ds_ptr p;

    b = DS_FIELD_R(u8, obj, 0x6bb);
    if (idx == 0xf5) {
        idx = (s32) DS_FIELD_R(u16, obj, 0x182);
    }
    if (b >= 0x54u && b <= 0x63u) {
        DS_FIELD_W(s32, out_va, 0, DS_FIELD_R(s32, DS_ADDR(data_020ff05c) + (u32) (b - 0x54u) * 0xcu, 0));
    } else {
        id = DS_FIELD_R(u16, obj, 0x6ea);
        if (id != 0xfau) {
            p = func_0208dad8((u32) id);
            switch (DS_FIELD_R(u8, DS_ADDR(data_020ee04c) + ((u32) idx << 1), 0)) {
                case 0:
                    DS_FIELD_W(s32, out_va, 0, DS_FIELD_R(s32, p, 0x20));
                    break;
                case 1:
                    DS_FIELD_W(s32, out_va, 0, DS_FIELD_R(s32, p, 0x24));
                    break;
                case 2:
                    DS_FIELD_W(s32, out_va, 0, 0);
                    break;
                default:
                    DS_FIELD_W(s32, out_va, 0, 0);
                    break;
            }
        } else if (b == 0x37u) {
            func_02007f24(out_va, 0.5);
            tmp = DS_FIELD_R(s32, out_va, 0);
            DS_UNUSED(tmp);
        } else {
            func_02007f24(out_va, 2.0);
            tmp = DS_FIELD_R(s32, out_va, 0);
            DS_UNUSED(tmp);
        }
    }
}
