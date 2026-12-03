/* Converted from lsw2-cpp (func_02095eb8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02095eb8(ds_ptr board_va, s32 row, s32 col) {
    u8 *board = (board_va != 0u) ? DS_PTR(u8, board_va) : NULL;
    u8 *p;

    if (row == 10 || col == 10) {
        return 0;
    }
    p = board + row * 10;
    return p[col] > board[0xc8];
}
