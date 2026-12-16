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

#define CARD_CHECK(lbl)                                    \
    do {                                                   \
        s32 bad;                                           \
        u32 romid;                                         \
        if ((DS_GLOBAL(u32, data_027e02a8) & 0x800u) != 0) { \
            MIi_LockCard();                                \
            romid = CARDi_ReadRomID();                     \
            MIi_UnlockCard();                              \
            if (romid != DS_GLOBAL(u32, data_02101d7c)) {  \
                bad = 1;                                   \
                goto lbl;                                  \
            }                                              \
        }                                                  \
        bad = 0;                                           \
    lbl:                                                   \
        if (bad != 0) {                                    \
            game_error_show_message(0);                              \
            for (;;) {                                     \
            }                                              \
        }                                                  \
    } while (0)

void game_audio_load_patterns(s32 arg0) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr table_va = ds_stack_alloc(sizeof(u16) * 256u);
    ds_ptr v1_va = ds_stack_alloc(4u);
    ds_ptr v0_va = ds_stack_alloc(4u);
    u16 *table = DS_PTR(u16, table_va);
    G *g = DS_PTR(G, DS_ADDR(data_0210daf0));
    S *s0 = DS_PTR(S, g->f0);
    s32 i;

    game_audio_read_archive((s32)table_va, (s32)s0->b31 * 2);
    if (arg0 != 0) {
        ds_ptr t = game_heap_alloc((u32)s0->b31 * 4u, 3u, 4);
        s0->fc = t;
        if (s0->fc == 0u) {
            CARD_CHECK(cardchk1);
        }
        s0->f10 = 0;
    } else {
        s0->fc = (ds_ptr)(g->f8 + (s32)g->f18);
        g->f18 += (u32)s0->b31 * 4u;
        if (g->f18 >= g->f1c) {
            CARD_CHECK(cardchk2);
        }
    }
    for (i = 0; i < (s32)DS_PTR(S, g->f0)->b31; i++) {
        s32 v1;
        s32 v0;
        ds_ptr *fc_arr;
        func_020ba778(DS_FIELD_R(s32, DS_ADDR(data_0210dbd0), 0xCu) + (s32)table[i] * 4, 0);
        game_audio_read_archive((s32)v1_va, 4);
        v1 = *DS_PTR(s32, v1_va);
        func_020ba778(v1, 0);
        game_audio_read_archive((s32)v0_va, 4);
        v0 = *DS_PTR(s32, v0_va);
        fc_arr = DS_PTR(ds_ptr, DS_PTR(S, g->f0)->fc);
        if (arg0 != 0) {
            ds_ptr t = game_heap_alloc((u32)(v0 + 1), 3u, 4);
            fc_arr[i] = t;
            if (fc_arr[i] == 0u) {
                CARD_CHECK(cardchk3);
            }
        } else {
            fc_arr[i] = (ds_ptr)(g->f8 + (s32)g->f18);
            g->f18 += (u32)((v0 + 4) & ~3);
            if (g->f18 >= g->f1c) {
                CARD_CHECK(cardchk4);
            }
        }
        fc_arr = DS_PTR(ds_ptr, DS_PTR(S, g->f0)->fc);
        fc_arr[i] = (ds_ptr)game_audio_read_archive((s32)fc_arr[i], v0 + 1);
    }
    ds_stack_restore(sp_mark);
}
