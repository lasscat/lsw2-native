/* Converted from lsw2-cpp (func_020b58a8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad0[0xc];
    ds_ptr fc;
    s32 f10;
    s32 pad1;
    s32 pad2;
    s32 pad3;
    u8 pad2b[0x31 - 0x20];
    u8 b31;} S;

typedef struct {
    ds_ptr f0;
    s32 pad0;
    s32 f8;
    s32 pad1;
    s32 pad2;
    s32 pad3;
    u32 f18;
    u32 f1c;} G;

#define CARD_CHECK(lbl)                     \
    do {                                    \
        s32 bad;                            \
        s32 romid;                          \
        if ((DS_GLOBAL(u32, data_027e02a8) & 0x800) != 0) { \
            MIi_LockCard();                 \
            romid = CARDi_ReadRomID();      \
            MIi_UnlockCard();               \
            if (romid != DS_GLOBAL(u32, data_02101d7c)) {   \
                bad = 1;                    \
                goto lbl;                   \
            }                               \
        }                                   \
        bad = 0;                            \
    lbl:                                    \
        if (bad != 0) {                     \
            func_02054e78(0);               \
            for (;;) {                      \
            }                               \
        }                                   \
    } while (0)

void func_020b58a8(s32 arg0) {
    s32 i;
    s32 v1;
    s32 v0;
    u16 table[256];

    func_020ba798((s32) table, data_0210daf0.f0->b31 * 2);
    if (arg0 != 0) {
        s32 t                = func_0205e540(DS_GLOBAL(G, data_0210daf0).f0->b31 * 4, 3, 4);
        DS_GLOBAL(G, data_0210daf0).f0->fc = (s32 *) t;
        if (DS_GLOBAL(G, data_0210daf0).f0->fc == 0) {
            CARD_CHECK(cardchk1);
        }
        DS_GLOBAL(G, data_0210daf0).f0->f10 = 0;
    } else {
        DS_GLOBAL(G, data_0210daf0).f0->fc = (s32 *) (DS_GLOBAL(G, data_0210daf0).f8 + DS_GLOBAL(G, data_0210daf0).f18);
        DS_GLOBAL(G, data_0210daf0).f18    = DS_GLOBAL(G, data_0210daf0).f18 + DS_GLOBAL(G, data_0210daf0).f0->b31 * 4;
        if (DS_GLOBAL(G, data_0210daf0).f18 >= DS_GLOBAL(G, data_0210daf0).f1c) {
            CARD_CHECK(cardchk2);
        }
    }
    for (i = 0; i < DS_GLOBAL(G, data_0210daf0).f0->b31; i++) {
        func_020ba778(DS_ADDR(data_0210dbd0)[3] + table[i] * 4, 0);
        func_020ba798((s32) &v1, 4);
        func_020ba778(v1, 0);
        func_020ba798((s32) &v0, 4);
        if (arg0 != 0) {
            s32 t                   = func_0205e540(v0 + 1, 3, 4);
            DS_GLOBAL(G, data_0210daf0).f0->fc[i] = t;
            if (DS_GLOBAL(G, data_0210daf0).f0->fc[i] == 0) {
                CARD_CHECK(cardchk3);
            }
        } else {
            DS_GLOBAL(G, data_0210daf0).f0->fc[i] = DS_GLOBAL(G, data_0210daf0).f8 + DS_GLOBAL(G, data_0210daf0).f18;
            DS_GLOBAL(G, data_0210daf0).f18       = DS_GLOBAL(G, data_0210daf0).f18 + ((v0 + 4) & ~3);
            if (DS_GLOBAL(G, data_0210daf0).f18 >= DS_GLOBAL(G, data_0210daf0).f1c) {
                CARD_CHECK(cardchk4);
            }
        }
        DS_GLOBAL(G, data_0210daf0).f0->fc[i] = func_020ba798(DS_GLOBAL(G, data_0210daf0).f0->fc[i], v0 + 1);
    }
}
