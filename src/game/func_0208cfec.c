/* Converted from lsw2-cpp (func_0208cfec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
typedef struct Entity {
    ds_ptr vtable;
    u32 unk4;
    u32 flags;
    u8 pad0C[0x34];
    u8 unk40;
    u8 pad41[0x167];
    u16 unk1A8;
    u8 pad1AA[0x42C];
    u8 unk5D6;} Entity;

typedef struct Game {
    u8 pad[0x4C];
    ds_ptr entities[4];} Game;

typedef struct Owner {
    u8 pad0[0x2C];
    u8 sub[0x78];
    u32 unkA4;} Owner;

s32 func_0208cfec(ds_ptr arg0_va, s32 arg1, ds_ptr arg2_va) {
    Owner *arg0 = (arg0_va != 0u) ? DS_PTR(Owner, arg0_va) : NULL;
    s32 *arg2 = (arg2_va != 0u) ? DS_PTR(s32, arg2_va) : NULL;
    u32 i;
    ds_ptr e;

    switch (arg1) {
        case 7:
            for (i = 0; i < 4; i++) {
                e = DS_GLOBAL(Game, data_0210930c).entities[i];
                if (e != NULL) {
                    e->unk5D6 = 1;
                    e->unk1A8 |= 0x10;
                    e->flags |= 0x200;
                    if (e->unk40 != 0) {
                        DS_VCALL(e, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), e, 0, 1, 0, 0);
                    }
                }
            }
            func_0208bf58(arg0->sub);
            return 1;
        case 17:
            arg0->unkA4 |= 2;
            return 1;
        case 25:
            func_0208b374(arg0->sub, arg2[0]);
            return 1;
        case 26:
            func_0208b3f0(arg0->sub, arg2[0]);
            return 1;
        case 18:
            func_0208bf74(arg0->sub);
            return 1;
        case 19:
            func_0208bfec(arg0->sub);
            func_02001688(0);
            func_0208aaf0(arg0->sub);
            func_020016c0();
            return 1;
        case 20:
            func_0208b54c(arg0->sub, arg2[0]);
            return 1;
        case 21:
            func_0208c024(arg0->sub, arg2[0], arg2[1], arg2[2]);
            return 1;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 22:
        case 23:
        case 24:
        default:
            return 0;
    }
}
