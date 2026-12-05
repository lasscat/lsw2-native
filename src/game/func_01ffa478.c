/* Converted from lsw2-cpp (func_01ffa478) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Per-type item size in bytes, indexed by the list type byte. */
typedef struct {
    ds_ptr items;
    u8 unk_04[4];
    u8 type;} List;

/* Returns the address of item `index` in `list`; the stride comes from the
   per-type size table. */
ds_ptr func_01ffa478(ds_ptr list_va, s32 index) {
    List *list = (list_va != 0u) ? DS_PTR(List, list_va) : NULL;
    return (u32)((u32)index * (u32)DS_FIELD_R(u8, DS_ADDR(data_020edc28), list->type)) + (u32)list->items;
}
