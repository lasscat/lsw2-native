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

// FAKE: second (namespace-scope) declaration of the same object; mwcc keeps it as a separate object, giving the
// checksum store its own pool word (original likely used a second name for this address).
namespace save {
}
// halfword sum, then hands it to func_02063648 (args 0, 2) and returns its result.
s32 func_0206353c(void) {
    func_0205e6e0(DS_ADDR(data_02104364), DS_ADDR(data_020edc58), HEADER_SIZE);
    save::DS_GLOBAL(Header, data_02104364).check = -func_02063510(DS_ADDR(data_02104364), HEADER_SIZE);
    return func_02063648(0, 2, DS_ADDR(data_02104364));
}
