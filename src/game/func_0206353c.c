/* Converted from lsw2-cpp (func_0206353c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// 0x20-byte block of 16 halfwords; the last halfword holds a checksum
// chosen so that the halfword sum of the whole block is zero.
typedef struct Header {
    u16 w[15];
    s16 check;} Header;

enum {
    HEADER_SIZE = 0x20,
};

// Zero the block, compute its negated 16-bit halfword sum, store it as check,
// then hand it to func_02063648 (args 0, 2) and return its result.
s32 func_0206353c(void) {
    func_0205e6e0(DS_ADDR(data_02104364), DS_ADDR(data_020edc58), HEADER_SIZE);
    DS_GLOBAL(Header, data_02104364).check = -func_02063510(DS_ADDR(data_02104364), HEADER_SIZE);
    return game_save_write_blocks(0, 2, DS_ADDR(data_02104364));
}
