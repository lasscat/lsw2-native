/* Converted from lsw2-cpp (func_02060c18) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;
    s32 pad;} E8;

void func_02060c18(s32 r0) {
    s32 i;
    E8 *p;
    E8 *q;
    u32 base;

    i = r0 * 0x724;
    base = (u32)DS_ADDR(data_02103374) + (u32)i;
    p = DS_PTR(E8, base + (u32)DS_FIELD_R(u8, DS_ADDR(data_02103a95), (u32)i) * 8);
    q = DS_PTR(E8, base + (u32)DS_FIELD_R(u8, DS_ADDR(data_02103a96), (u32)i) * 8);
    while (p < q) {
        p->v = 0x200;
        p++;
    }
    DS_FIELD_W(u8, DS_ADDR(data_0210283c), (u32)r0, 1);
}
