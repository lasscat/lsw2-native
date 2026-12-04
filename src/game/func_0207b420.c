/* Converted from lsw2-cpp (func_0207b420) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* The object pointed to by the five slots: a flags word with bit 0 used. */
typedef struct Sub_0207b420 {
    u8 pad_00[8];
    u32 flags;} Sub_0207b420;

typedef struct {
    u8 pad_00[0x1c];
    ds_ptr arr5[5]; /* 0x1c */
    u8 pad_30[0x10];
    s32 count; /* 0x40 */
    ds_ptr table; /* 0x44 */} Opaque_0207b420;

void func_0207b420(ds_ptr s_va, s32 idx) {
    Opaque_0207b420 *s = (s_va != 0u) ? DS_PTR(Opaque_0207b420, s_va) : NULL;
    s32 slot = idx % 5;

    if (idx < s->count) {
        ds_ptr obj = s->arr5[slot];
        ds_ptr entry = DS_FIELD_R(ds_ptr, s->table, (u32)idx * 4u) + 2u;
        clearDataAndInstructionCache(obj, entry);
        DS_FIELD_W(u32, obj, 0x8, DS_FIELD_R(u32, obj, 0x8) | 1u);
    } else {
        ds_ptr obj = s->arr5[slot];
        DS_FIELD_W(u32, obj, 0x8, DS_FIELD_R(u32, obj, 0x8) & ~1u);
    }
}
