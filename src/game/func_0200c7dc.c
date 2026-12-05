/* Converted from lsw2-cpp (func_0200c7dc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* One 0x28-byte record of the table that starts at a0 + 0x1D0. */
typedef struct {
    ds_ptr obj;
    u8 pad[0x24];} Entry;

void func_0200c7dc(s32 a0, s32 a1) {
    ds_ptr base = (ds_ptr)a0 + (u32)a1 * 0x28;
    ds_ptr entry = (ds_ptr)a0 + 0x1D0 + (u32)a1 * 0x28;
    ds_ptr obj = DS_FIELD_R(ds_ptr, entry, 0);
    if (obj != 0) {
        ds_ptr fn = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, obj, 0), 4);
        DS_ICALL(fn, void (*)(ds_ptr), obj);
        DS_FIELD_W(ds_ptr, entry, 0, 0);
    }
    DS_FIELD_W(u8, base, 0x1DF, 0);
    func_0200c894(a0, DS_FIELD_R(s8, base, 0x1E1));
}
