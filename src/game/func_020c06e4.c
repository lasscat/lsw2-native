#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020c06e4(ds_ptr self, ds_ptr in_va) {
    ds_ptr cursor = func_020be664(self, in_va);
    DS_FIELD_W(s32, self, 0x14u, DS_FIELD_R(s32, cursor, 0u));
    DS_FIELD_W(s32, self, 0x18u, DS_FIELD_R(s32, cursor, 4u));
    return cursor + 8u;
}
