/* Converted from lsw2-cpp (func_02099ba0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Manager099ba0 to DS_VCALL */

typedef struct {
    u8 slot;
    s8 value;} SlotPair;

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
    u8 pad[0x2b04];
    u16 f2b04;
    u8 f2b06;
    u8 pad2b07[0x2b10 - 0x2b07];
    s8 team[4];
    u8 flag[4];} Self;

static inline u32 *data_02107654_ptr(void) {
    return DS_ADDR(data_02107654);
}

static inline void copy2(void *dst, const void *src) {
    u8 *d       = (u8 *) dst;
    const u8 *s = (const u8 *) src;
    u8 a        = s[0];
    u8 b        = s[1];
    d[0]        = a;
    d[1]        = b;
}

static inline void refresh(Self *self) {
    u8 i = 0;
    if (func_02073034() > 0) {
        do {
            DS_GLOBAL(Game, data_02104d90).players[i].f08 = DS_ADDR(data_020ffa00)[self->team[i]];
            DS_GLOBAL(Game, data_02104d90).players[i].f23 = 1;
            i++;
        } while (i < func_02073034());
    }
    func_0205ecc4(DS_ADDR(data_02102900), 4, 0, 0xf, *(u8 *) (*(u8 **) (DS_ADDR(data_02106d90) + 0xad0) + 0x40), 0);
    func_0205ecc4(DS_ADDR(data_02102900), 0x2a, 1, 0, 0, 0);
}

// arg1 is the payload kind (only 3 and 9 do anything); arg2 points at the payload bytes.
// Kind 9: u8 slot at +0, s8 value at +1. Kind 3: u32 at +0, plus a u16 at +4 that is kept
// only when the slot-0x1c call on *DS_GLOBAL(ds_ptr, data_021092f4) returns nonzero.
void func_02099ba0(ds_ptr arg0_va, s32 arg1, ds_ptr arg2) {
    Self *arg0 = (arg0_va != 0u) ? DS_PTR(Self, arg0_va) : NULL;
    SlotPair pair;
    u32 *dst;
    u32 v;

    func_02001688(1);
    switch (arg1) {
        case 9:
            copy2(&pair, arg2);
            arg0->team[pair.slot] = pair.value;
            arg0->flag[pair.slot] = 1;
            func_02099914(arg0);
            arg0->f2b06++;
            break;
        case 3:
            dst = data_02107654_ptr();
        // FAKE: always-true null test keeps dst out of copy propagation (register colouring)
            if (dst) {
                v             = *(u32 *) arg2;
                *dst          = v;
                DS_GLOBAL(u32, data_02101ad4) = v;
            }
            if (DS_GLOBAL(ds_ptr, data_021092f4)->unknown1c() != 0) {
                refresh(arg0);
                arg0->f2b04 = *(u16 *) (arg2 + 4);
            } else {
                refresh(arg0);
            }
            break;
    }
    func_020016c0();
}
