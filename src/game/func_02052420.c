/* Converted from lsw2-cpp (func_02052420) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02052420(ds_ptr arg0) {
    s16 *p = arg0;
    s32 coords[3];
    s32 size[3];
    s32 a;
    s32 b;
    s32 c;
    s32 u;
    s32 v;

    c         = p[2] << 0xC;
    b         = p[1] << 0xC;
    a         = p[0] << 0xC;
    coords[0] = a;
    coords[1] = b;
    coords[2] = c;
    u         = ((u16 *) arg0)[4] << 0xC;
    v         = ((u16 *) arg0)[5] << 0xC;
    size[0]   = u;
    size[1]   = v;
    size[2]   = u;
    func_02083b14(DS_ADDR(data_021098d0), 2, coords, size, (s32) DS_FIELD_R(u8, arg0, 0xC), (s32) DS_FIELD_R(u8, arg0, 0xD),
                  (s32) DS_FIELD_R(u8, arg0, 0xE), (s32) DS_FIELD_R(u8, arg0, 0xF), (s32) DS_FIELD_R(u8, arg0, 0x10),
                  (s32) DS_FIELD_R(u8, arg0, 0x11), (s32) DS_FIELD_R(u8, arg0, 0x12), (s32) DS_FIELD_R(u8, arg0, 0x13),
                  (s32) DS_FIELD_R(u8, arg0, 0x14));
    return 0;
}
