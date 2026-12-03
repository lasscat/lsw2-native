/* Converted from lsw2-cpp (func_0200c7dc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* One 0x28-byte record of the table that starts at a0 + 0x1D0. */
typedef struct {
    ds_ptr obj;
    u8 pad[0x24];} Entry;

void func_0200c7dc(s32 a0, s32 a1) {
    Entry *e = (Entry *) ((s8 *) a0 + 0x1D0) + a1;
    void **p = e->obj;
    if (p != NULL) {
        if (p != NULL) {
            DS_FIELD_R(ds_ptr, *p, 4)(p);
        }
        e->obj = NULL;
    }
    DS_FIELD_W(u8, (u8 *) a0 + a1 * 0x28, 0x1DF, 0);
    func_0200c894(a0, DS_FIELD_R(s8, a0 + a1 * 0x28, 0x1E1));
}
