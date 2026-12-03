/* Converted from lsw2-cpp (func_020061bc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 a;
    u16 b;
} Ent;

s32 func_020061bc(s32 a0, ds_ptr out_va, s32 a2, s32 a3) {
    u16 *out = (out_va != 0u) ? DS_PTR(u16, out_va) : NULL;
    s32 i;
    u16 key;
    Ent *tbl;
    s32 res;
    key = DS_FIELD_R(u16, a3, 2);
    i = 0;
    tbl = DS_PTR(Ent, DS_FIELD_R(ds_ptr, a2, 0x20));
    res = 0;
    for (;;) {
        if (tbl[i].a == key) {
            res = 1;
            out[0] = DS_FIELD_R(u16, a3, 0);
            out[1] = DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, a2, 0x20), (u32)i * 4u + 2u);
            break;
        }
        i++;
        if (tbl[i].a == 0xFFFF) {
            break;
        }
    }
    return res;
}
