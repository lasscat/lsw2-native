/* Converted from lsw2-cpp (func_020b47c4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    NO_ENTRY          = 0xFFFF,
    HEADER_SIZE       = 12,
    MAX_INSTRUMENTS   = 100,
    FIELD30_MAX       = 100,
    MAX_CHANNELS      = 64,
    CARD_ID_CHECK_BIT = 0x800,
};

typedef struct Ent {
    u8 pad0[2];
    u8 a;
    u8 b;
    u8 pad1[0x24 - 4];} Ent;

typedef struct Chan {
    u8 pad0[8];
    ds_ptr seq;
    u8 pad1[0x1C - 0x0C];
    u16 f1c;
    u8 pad2[0x22 - 0x1E];
    u16 f22;
    u8 channelCount;
    u8 pad3[0x2A - 0x25];
    u8 f2a;
    u8 f2b;
    u8 f2c;
    u8 f2d;
    u8 seqLength;
    u8 instrumentCount;
    u8 f30;
    u8 f31;
    u8 pad4[0x36 - 0x32];
    u8 f36;
    u8 f37;
    u8 f38;
    u8 pad5[0x40 - 0x39];
    Ent ent[1];} Chan;

typedef struct Pool {
    ds_ptr cur;
    u32 pad;
    ds_ptr base;
    ds_ptr slots[3];
    u32 used;
    u32 limit;} Pool;

typedef struct Hdr {
    u8 b[8];
    u16 h;
    u8 channelCount;
    u8 pad;} Hdr;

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

/* Loads the header of stream entry `entry` into the current record: seeks
   through the u32 offset table at DS_GLOBAL(s32, data_0210dbd0) to the entry, reads a 12-byte
   header (8 byte fields, a u16, the channel count), clamps the instrument count
   and field 0x30 to 100 and the channel count to 64, reads two per-channel byte
   lists, then reads seqLength bytes of sequence data into a block taken from the
   heap (heap != 0) or the static arena, and loads instruments (func_020b4b30) and
   the two following tables. Halts if allocation fails/overflows and the card
   ROM ID changed. No-op when entry == NO_ENTRY. */
void game_audio_load_sequence(s32 entry, s32 heap) {
    ds_ptr cur;
    ds_ptr mark;
    ds_ptr frame_va;
    s32 *headerOffset;
    Hdr *hdr;
    u8 *chanA;
    u8 *chanB;
    s32 i;

    if (entry == NO_ENTRY) {
        return;
    }
    cur = DS_GLOBAL(Pool, data_0210daf0).cur;
    DS_FIELD_W(u16, cur, 0x1c, (u16) entry);
    func_020ba778((s32) ((u32) DS_GLOBAL(s32, data_0210dbd0) + (u32) entry * 4u), 0);

    /* One DS scratch frame mirrors ARM sp+0/+4/+0x44/+0x84 (144-byte frame). */
    mark     = ds_stack_mark();
    frame_va = ds_stack_alloc(144);
    headerOffset = DS_PTR(s32, frame_va);
    chanB        = DS_PTR(u8, (u32) frame_va + 4u);
    chanA        = DS_PTR(u8, (u32) frame_va + 0x44u);
    hdr          = DS_PTR(Hdr, (u32) frame_va + 0x84u);

    game_audio_read_archive((s32) frame_va, 4);
    func_020ba778(*headerOffset, 0);
    game_audio_read_archive((s32) ((u32) frame_va + 0x84u), HEADER_SIZE);

    DS_FIELD_W(u8, cur, 0x2a, hdr->b[0]);
    DS_FIELD_W(u8, cur, 0x2b, hdr->b[1]);
    DS_FIELD_W(u8, cur, 0x2c, hdr->b[2]);
    DS_FIELD_W(u8, cur, 0x2d, hdr->b[3]);
    DS_FIELD_W(u8, cur, 0x2e, hdr->b[4]);
    DS_FIELD_W(u8, cur, 0x2f, hdr->b[5]);
    DS_FIELD_W(u8, cur, 0x30, hdr->b[6]);
    DS_FIELD_W(u8, cur, 0x31, hdr->b[7]);
    DS_FIELD_W(u16, cur, 0x22, hdr->h);
    DS_FIELD_W(u8, cur, 0x24, hdr->channelCount);
    DS_FIELD_W(u8, cur, 0x36, 0x80);
    DS_FIELD_W(u8, cur, 0x38, 0);
    DS_FIELD_W(u8, cur, 0x37, 0);
    if (DS_FIELD_R(u8, cur, 0x2f) > MAX_INSTRUMENTS) {
        DS_FIELD_W(u8, cur, 0x2f, MAX_INSTRUMENTS);
    }
    if (DS_FIELD_R(u8, cur, 0x30) > FIELD30_MAX) {
        DS_FIELD_W(u8, cur, 0x30, FIELD30_MAX);
    }
    if (DS_FIELD_R(u8, cur, 0x24) > MAX_CHANNELS) {
        DS_FIELD_W(u8, cur, 0x24, MAX_CHANNELS);
    }
    game_audio_read_archive((s32) ((u32) frame_va + 0x44u), DS_FIELD_R(u8, cur, 0x24));
    game_audio_read_archive((s32) ((u32) frame_va + 4u), DS_FIELD_R(u8, cur, 0x24));
    for (i = 0; i < DS_FIELD_R(u8, cur, 0x24); i++) {
        ds_ptr ent_i = (ds_ptr) ((u32) cur + (u32) i * 0x24u);
        DS_FIELD_W(u8, ent_i, 0x42, chanA[i]);
        DS_FIELD_W(u8, ent_i, 0x43, chanB[i]);
    }

    if (heap != 0) {
        DS_FIELD_W(ds_ptr, cur, 8, game_heap_alloc(DS_FIELD_R(u8, cur, 0x2e), 3, 4));
        if (DS_FIELD_R(ds_ptr, cur, 8) == 0u) {
            if (rom_id_mismatch()) {
                game_error_show_message(0);
                while (1) {
                }
            }
        }
    } else {
        u32 base = (u32) DS_GLOBAL(Pool, data_0210daf0).base;
        u32 used = DS_GLOBAL(Pool, data_0210daf0).used;
        DS_FIELD_W(ds_ptr, cur, 8, (ds_ptr) (base + used));
        used += ((u32) DS_FIELD_R(u8, cur, 0x2e) + 3u) & ~3u;
        DS_GLOBAL(Pool, data_0210daf0).used = used;
        if (used >= DS_GLOBAL(Pool, data_0210daf0).limit) {
            if (rom_id_mismatch()) {
                game_error_show_message(0);
                while (1) {
                }
            }
        }
    }
    DS_FIELD_W(ds_ptr, cur, 8, (ds_ptr) game_audio_read_archive(
                                    (s32) DS_FIELD_R(ds_ptr, cur, 8),
                                    DS_FIELD_R(u8, cur, 0x2e)));
    ds_stack_restore(mark);

    game_audio_load_instruments(heap);
    game_audio_load_samples(heap);
    game_audio_load_patterns(heap);
    if (rom_id_mismatch()) {
        game_error_show_message(0);
        while (1) {
        }
    }
}
