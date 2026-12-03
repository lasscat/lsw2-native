/* Converted from lsw2-cpp (func_02060710) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* func_02060710 (0x02060710, 0xf0 bytes)
 *
 * Refreshes the derived position/scale values of the object from the two
 * 16 bit "scale" fields of the sub structure at +0xc00 (fields +0x26 and
 * +0x28).  The value at +0x1c is scaled with the sine/cosine table at
 * DS_GLOBAL(s32, data_020f88c4), which holds pairs of 16 bit values indexed by
 * (angle >> 4) * 2.
 *
 * The original code keeps every read of those two fields in its own stack
 * slot (four halfword stores into the 8 byte frame), so the four locals
 * below have their address taken and the assignment is used as the value of
 * the expression that follows.
 */

#define FXMUL(a, b) ((s32) (((s64) (a) * (b) + (1 << 11)) >> 12))

/* The table holds pairs of 16 bit values, indexed by (angle >> 4) * 2. */
#define TBL0(v) (*((s16 *) (DS_ADDR(data_020f88c4) + ((((s32) (v) >> 4) * 2) * 2))))
#define TBL1(v) (*((s16 *) (DS_ADDR(data_020f88c4) + (((((s32) (v) >> 4) * 2) + 1) * 2))))

void func_02060710(ds_ptr p) {
    u16 s0;
    u16 s1;
    u16 s2;
    u16 s3;
    s32 m;

    DS_FIELD_W(s32, p, 0x18, FXMUL(DS_FIELD_R(s32, p, 0x1c), TBL1(DS_FIELD_R(u16, &s0, 0) = DS_FIELD_R(u16, p, 0xc26))));
    m                         = FXMUL(DS_FIELD_R(s32, p, 0x1c), TBL0(DS_FIELD_R(u16, &s1, 0) = DS_FIELD_R(u16, p, 0xc26)));
    DS_FIELD_W(s32, p, 0x10, DS_FIELD_R(s32, p, 0x8) + FXMUL(m, TBL0(DS_FIELD_R(u16, &s2, 0) = DS_FIELD_R(u16, p, 0xc28))));
    DS_FIELD_W(s32, p, 0x14, DS_FIELD_R(s32, p, 0xc) + FXMUL(m, TBL1(DS_FIELD_R(u16, &s3, 0) = DS_FIELD_R(u16, p, 0xc28))));
}
