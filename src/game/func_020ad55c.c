/* Converted from lsw2-cpp (func_020ad55c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct State {
    u8 pad0[0x20];
    s32 mode;
    u8 pad24[0x0c];
    s32 field30;
    u8 pad34[0x4c];
    s32 handle;} State;

typedef struct Big {
    u32 w[0x310];} Big;

// Resets the wifi layer: zeroes the 0xC40-byte table, releases the handle (if any),
// clears mode and field30 (names guessed from callers), then tail-calls func_020ae010.
s32 func_020ad55c(void) {
    __builtin__clear(DS_ADDR(data_0210bf40), sizeof(DS_GLOBAL(Big, data_0210bf40)));
    if (DS_GLOBAL(State, data_0210b320).handle != 0) {
        func_020ad528(DS_ADDR(data_020ffe58));
        func_0205e860(DS_GLOBAL(State, data_0210b320).handle);
        DS_GLOBAL(State, data_0210b320).handle = 0;
    }
    DS_GLOBAL(State, data_0210b320).mode    = 0;
    DS_GLOBAL(State, data_0210b320).field30 = 0;
    return func_020ae010();
}
