/* Converted from lsw2-cpp (func_020ad354) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Obj {
    ds_ptr vptr;} Obj;
typedef struct State {
    u8 pad0[0x80];
    s32 flag;} State;
typedef struct Big {
    u32 w[0x310];} Big;

enum {
    CLEAR_TAIL_SIZE = 0x70,
};

// Constructor-like reset: installs the vtable, clears the wifi state flag, the 16-entry table (0xC40 bytes)
// and a 0x70-byte block, then returns this (names guessed from callers).
ds_ptr func_020ad354(ds_ptr self_va) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    self->vptr         = DS_ADDR(data_020ffd50);
    DS_GLOBAL(State, data_0210b320).flag = 0;
    __builtin__clear(DS_ADDR(data_0210bf40), sizeof(DS_GLOBAL(Big, data_0210bf40)));
    func_0205e624(DS_ADDR(data_0210b3e0), 0, CLEAR_TAIL_SIZE);
    return self;
}
