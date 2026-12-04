/* Converted from lsw2-cpp (func_02051134) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02051134 (160 bytes).
 *
 * Builds the two 4.12 fixed point vectors of an object (one from the signed
 * 16 bit fields, one from the unsigned 16 bit fields) and hands them, with
 * the mode byte 9 and the two byte wide parameters, to the scene command
 * dispatcher func_02096828.
 */
s32 func_02051134(ds_ptr arg0, s32 arg1, s32 arg2) {
    ds_vec3 a;
    ds_vec3 b;
    a.x = DS_FIELD_R(s16, arg0, 0) << 0xC;
    a.y = DS_FIELD_R(s16, arg0, 2) << 0xC;
    a.z = DS_FIELD_R(s16, arg0, 4) << 0xC;
    b.x = DS_FIELD_R(u16, arg0, 8) << 0xC;
    b.y = DS_FIELD_R(u16, arg0, 10) << 0xC;
    b.z = DS_FIELD_R(u16, arg0, 12) << 0xC;
    func_02096828(DS_ADDR(data_0210930c), a, b, 9, (u8)arg1, (u8)arg2);
    return 0;
}
