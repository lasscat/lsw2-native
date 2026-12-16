/* Converted from lsw2-cpp (func_020b3d08) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    NO_ENTRY          = 0xFFFF,
    CHAN_SIZE         = 0x6BC,
    FLAG_DYNAMIC      = 4,
    CARD_ID_CHECK_BIT = 0x800,
    SEQ_END_MARK      = 0xFE,
    CHAN_INIT_LOOP_A  = 0x20,
    CHAN_INIT_LOOP_B  = 0x10,
    F2D_FLAG          = 0x80,
};

typedef struct Chan {
    u8 pad0[8];
    ds_ptr seq;
    u8 pad1[0x18 - 0x0C];
    u32 x18;
    u8 pad2[0x25 - 0x1C];
    u8 f25;
    u8 f26;
    u8 pad3[2];
    u8 f29;
    u8 pad4[3];
    u8 f2d;
    u8 f2e;
    u8 pad5[0x39 - 0x2f];
    u8 id;} Chan;

typedef struct Pool {
    ds_ptr cur;
    u32 pad;
    ds_ptr base;
    ds_ptr slots[3];
    u32 used;
    u32 limit;} Pool;

static inline s32 rom_id_mismatch(void) {
    u32 id;

    if ((DS_GLOBAL(s32, data_027e02a8) & CARD_ID_CHECK_BIT) != 0) {
        MIi_LockCard();
        id = CARDi_ReadRomID();
        MIi_UnlockCard();
        if (id != DS_GLOBAL(u32, data_02101d7c)) {
            return 1;
        }
    }
    return 0;
}

/* Sets up record arg0 (0..2): takes CHAN_SIZE bytes from the heap when the
   dynamic flag is set (arg0 != 0 forces it), otherwise from the static pool,
   zeroes it, runs the 0x20 + 0x10 init loops, then steps its position index
   past arg3 end marks in its sequence data. Halts if allocation fails/overflows
   and the card ROM ID check differs. No-op when arg1 == NO_ENTRY. */
void game_audio_start_sequence(s32 arg0, u16 arg1, u8 arg2, u8 arg3) {
    s32 i;
    s32 j;
    s32 hasDyn;
    u32 flags;
    ds_ptr cur_va;

    hasDyn = 0;
    if (arg1 == NO_ENTRY) {
        return;
    }
    flags = arg2;
    if (arg0 != 0) {
        flags |= FLAG_DYNAMIC;
    }
    if ((flags & FLAG_DYNAMIC) != 0) {
        hasDyn = 1;
    }
    switch (arg0) {
        case 0:
            func_020b4080(0);
            func_020b4080(1);
            break;
        case 1:
            func_020b4080(1);
            func_020b3fd0(0);
            break;
        case 2:
            func_020b4080(2);
            break;
    }
    if (hasDyn) {
        DS_GLOBAL(Pool, data_0210daf0).slots[arg0] = game_heap_alloc(CHAN_SIZE, 3, 4);
        if (DS_GLOBAL(Pool, data_0210daf0).slots[arg0] == 0u) {
            if (rom_id_mismatch()) {
                game_error_show_message(0);
                while (1) {
                }
            }
        }
    } else {
        ds_ptr base_va = DS_GLOBAL(Pool, data_0210daf0).base;
        u32 used = DS_GLOBAL(Pool, data_0210daf0).used;

        DS_GLOBAL(Pool, data_0210daf0).slots[arg0] =
            (ds_ptr) ((u32) base_va + used);
        DS_GLOBAL(Pool, data_0210daf0).used = used + CHAN_SIZE;
        if (DS_GLOBAL(Pool, data_0210daf0).used
            >= DS_GLOBAL(Pool, data_0210daf0).limit) {
            if (rom_id_mismatch()) {
                game_error_show_message(0);
                while (1) {
                }
            }
        }
    }
    cur_va = DS_GLOBAL(Pool, data_0210daf0).slots[arg0];
    DS_GLOBAL(Pool, data_0210daf0).cur = cur_va;
    func_0205e624(cur_va, 0u, CHAN_SIZE);
    DS_FIELD_W(s32, cur_va, 0x39, arg0);
    for (i = 0; i < CHAN_INIT_LOOP_A; i++) {
        func_020b8cd0(i & 0xFF);
    }
    for (j = 0; j < CHAN_INIT_LOOP_B; j++) {
        func_020b8d2c(j & 0xFF);
    }
    game_audio_load_sequence(arg1, hasDyn);
    DS_FIELD_W(u8, cur_va, 0x26, (u8) flags);
    DS_FIELD_W(u8, cur_va, 0x2d,
               (u8) (DS_FIELD_R(u8, cur_va, 0x2d) | F2D_FLAG));
    func_020b4564(DS_FIELD_R(s32, cur_va, 0x39));
    hasDyn = 0;
    DS_FIELD_W(u8, cur_va, 0x29, 0u);
    if ((u32) hasDyn < arg3) {
        Chan *c = DS_PTR(Chan, cur_va);

        do {
            if (c->f29 >= c->f2e) {
                c->f29 = 0;
                break;
            }
            if (DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, cur_va, 8), c->f29)
                == SEQ_END_MARK) {
                hasDyn++;
            }
            c->f29++;
        } while ((u32) hasDyn < arg3);
    }
    if (DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, cur_va, 8),
                   DS_FIELD_R(u8, cur_va, 0x29)) == SEQ_END_MARK) {
        DS_FIELD_W(u8, cur_va, 0x29, 0u);
    }
    func_020b4364(DS_FIELD_R(s32, cur_va, 0x39),
                  DS_FIELD_R(u8, cur_va, 0x29), 0u);
    DS_FIELD_W(u32, cur_va, 0x18, 0u);
    DS_FIELD_W(u8, cur_va, 0x25, 1u);
}
