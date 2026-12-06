#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020c088c(ds_ptr self, ds_ptr in_va) {
    ds_ptr cursor = func_020be664(self, in_va);
    u32 value     = DS_FIELD_R(u32, cursor, 0u);
    cursor += 4u;
    DS_FIELD_W(u32, self, 0x14u, value);
    return cursor;
}
