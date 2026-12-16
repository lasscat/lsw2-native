/* Converted from lsw2-cpp (func_0209e6f4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Handler for a message of kind 3: stores the 32-bit payload into two globals
 * and the 16-bit payload into the object, resets the per-slot state, then
 * queues two requests on the same object. */
typedef struct {
    u8 pad00[8];
    u16 f08;
    u8 pad0a[0x23 - 0x0a];
    u8 f23;
    u8 pad24[0x40 - 0x24];} Player;

typedef struct {
    u8 pad[0x2240];
    Player players[8];} Game;

typedef struct {
    u8 pad[0xb8];
    u16 fb8;} Self;

// FAKE: identity accessor for DS_ADDR(data_02107654); exists so the address can be held in a local and null-tested below
static inline ds_ptr data_02107654_ptr(void) {
    return DS_ADDR(data_02107654);
}

// arg1 is the payload kind (only 3 does anything); arg2 points at the payload bytes:
// u32 at +0, u16 at +4.
void func_0209e6f4(ds_ptr arg0_va, s32 arg1, ds_ptr arg2) {
    Self *arg0 = (arg0_va != 0u) ? DS_PTR(Self, arg0_va) : NULL;
    ds_ptr dst;
    u32 v;
    u8 i;

    game_state_push_slot(1);
    if (arg1 == 3) {
        dst = data_02107654_ptr();
        // FAKE: always-true null test; keeps DS_ADDR(data_02107654) in its own register (no copy propagation into
        // the store), which gives the target register allocation
        if (dst) {
            v             = DS_FIELD_R(u32, arg2, 0);
            DS_FIELD_W(u32, dst, 0, v);
            DS_GLOBAL(u32, data_02101ad4) = v;
        }
        arg0->fb8 = DS_FIELD_R(u16, arg2, 4);
        i         = 0;
        if (func_02073034() > 0) {
            do {
                DS_GLOBAL(Game, data_02104d90).players[i].f08 = 0x14;
                DS_GLOBAL(Game, data_02104d90).players[i].f23 = 1;
                i++;
            } while (i < func_02073034());
        }
        DS_FIELD_W(u8, DS_ADDR(data_02106d90), 0xc28, 1);
        game_state_request_transition(DS_ADDR(data_02102900), 4, 0, 0xf, 4, 0);
        game_state_request_transition(DS_ADDR(data_02102900), 0x2a, 1, 0, 0, 0);
    }
    game_state_pop_slot();
}
