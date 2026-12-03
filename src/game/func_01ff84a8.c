/* Converted from lsw2-cpp (func_01ff84a8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    FIELD_INDEX_OFFSET = 0x84,
    LOW_TWO_BITS_MASK  = 0x3,
};

/* Returns nonzero when the s32 at offset 0x84 is 0 or 1: it builds the
 * bit (1 << value) and keeps only bits 0 and 1. The field's meaning is
 * unknown (single caller func_01ff8abc has no source). */
s32 func_01ff84a8(ds_ptr obj) {
    return (1 << DS_FIELD_R(s32, obj, FIELD_INDEX_OFFSET)) & LOW_TWO_BITS_MASK;
}
