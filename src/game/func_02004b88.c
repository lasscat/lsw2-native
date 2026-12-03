/* Converted from lsw2-cpp (func_02004b88) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02004b88 (248 bytes).
 *
 * Looks up a value for the object byte at +0x6bb: bytes 0x54..0x63 index a
 * 12-byte entry table at DS_ADDR(data_020ff05c), otherwise the object's +0x6ea halfword
 * selects between a fixed-point table lookup and two _dmul based defaults.
 */

typedef struct {
    s32 value;
    u8 pad[8];} Entry;

void func_02004b88(ds_ptr out_va, ds_ptr obj, s32 idx) {
    s32 *out = (out_va != 0u) ? DS_PTR(s32, out_va) : NULL;
    volatile s32 tmp;
    u8 b;
    s32 *p;
    b = DS_FIELD_R(u8, obj, 0x6bb);
    if (idx == 0xf5) {
        idx = DS_FIELD_R(u16, obj + 0x100, 0x82);
    }
    if (b >= 0x54 && b <= 0x63) {
        *out = DS_ADDR(data_020ff05c)[b - 0x54].value;
    } else if (DS_FIELD_R(u16, obj + 0x6ea, 0) != 0xfa) {
        p = (s32 *) func_0208dad8();
        switch (DS_ADDR(data_020ee04c)[idx * 2]) {
            case 0:
                *out = p[8];
                break;
            case 1:
                *out = p[9];
                break;
            case 2:
                *out = 0;
                break;
            default:
                *out = 0;
                break;
        }
    } else if (b == 0x37) {
        func_02007f24(out, 0.5);
        tmp = *out;
    } else {
        func_02007f24(out, 2.0);
        tmp = *out;
    }
}
