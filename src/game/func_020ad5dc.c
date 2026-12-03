/* Converted from lsw2-cpp (func_020ad5dc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Wifi to DS_VCALL */

typedef struct State {
    u8 pad0[0x20];
    s32 mode;
    u8 pad24[0x20];
    s32 sub;
    u8 pad48[0x38];
    s32 handle;} State;

enum {
    MODE_BUSY     = 1,
    MODE_IDLE     = 2,
    MODE_ACTIVE_A = 4,
    MODE_ACTIVE_B = 5,
    MODE_ACTIVE_C = 6,
};

typedef struct Big {
    u32 w[0x310];} Big;

// Shuts the wifi layer down for the current state: clears the 16-entry table
// (0xC40 bytes), releases the handle, then dispatches on mode/sub (names guessed from callers).
// __builtin__clear is the compiler's own aggregate zero-fill intrinsic (no source-level FAKE).
s32 func_020ad5dc(ds_ptr self) {
    if (DS_GLOBAL(State, data_0210b320).mode == MODE_BUSY) {
        func_020ad528(DS_ADDR(data_020ffe88));
        return 0;
    }
    __builtin__clear(DS_ADDR(data_0210bf40), sizeof(DS_GLOBAL(Big, data_0210bf40)));
    if (DS_GLOBAL(State, data_0210b320).handle != 0) {
        func_020ad528(DS_ADDR(data_020ffe58));
        func_0205e860(DS_GLOBAL(State, data_0210b320).handle);
        DS_GLOBAL(State, data_0210b320).handle = 0;
    }
    if (DS_GLOBAL(State, data_0210b320).mode == MODE_IDLE) {
        func_020ad528(DS_ADDR(data_020ffea4));
        return DS_VCALL(self, 0x44u, s32 (*)(ds_ptr), self);
    }
    if (DS_GLOBAL(State, data_0210b320).mode != MODE_ACTIVE_C &DS_ADDR(data_0210b320).mode != MODE_ACTIVE_B &DS_ADDR(data_0210b320).mode != MODE_ACTIVE_A) {
        func_020ad528(DS_ADDR(data_020ffec4));
        return DS_VCALL(self, 0x08u, s32 (*)(ds_ptr), self);
    }
    func_020ad528(DS_ADDR(data_020ffee4));
    switch (DS_GLOBAL(State, data_0210b320).sub) {
        case 3:
            return func_020aecd8();
        case 1:
        case 5:
            func_020ad528(DS_ADDR(data_020fff0c));
            return func_020aecfc();
        case 2:
            return func_020ae4bc();
        case 0:
        case 4:
            func_020ad528(DS_ADDR(data_020fff24));
            return func_020ae4d4();
        default:
            func_020ad528(DS_ADDR(data_020fff3c));
            func_020ad528(DS_ADDR(data_020fff64));
            return 0;
    }
}
