/* Converted from lsw2-cpp (func_020b54c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    NO_ENTRY          = 0xFFFF,
    CARD_ID_CHECK_BIT = 0x800,
    HDR_DATA_TABLE    = 4,  /* word index: file offset of per-record data offset table */
    HDR_RECORD_TABLE  = 12 /* word index: file offset of the Record array */
};

typedef struct Entry {
    ds_ptr data;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
    s32 count;
    s32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    u8 b20;
    u8 b21;
    u8 b22;
    u8 b23;
} Entry;

typedef struct Record {
    u16 id;
    u16 pad;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
    s32 count;
    s32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    u8 b20;
    u8 b21;
    u8 b22;
    u8 b23;
} Record;

typedef struct Obj {
    ds_ptr entries;
    u8 pad[0x30 - 4];
    u8 count;
} Obj;

typedef struct Pool {
    ds_ptr cur;
    u32 pad;
    ds_ptr base;
    u32 pad2[3];
    u32 used;
    u32 limit;
} Pool;

static inline s32 rom_id_mismatch(void) {
    u32 id;

    if ((DS_GLOBAL(u32, data_027e02a8) & CARD_ID_CHECK_BIT) != 0) {
        MIi_LockCard();
        id = CARDi_ReadRomID();
        MIi_UnlockCard();
        if (id != DS_GLOBAL(u32, data_02101d7c)) {
            return 1;
        }
    }
    return 0;
}

/* Loads the entry table of the current object (pool.cur) from the open archive
   file: reads cur->count u16 record ids at the current file position, then
   allocates cur->count + 1 Entry slots (heap when dynamic != 0, else from the
   static pool), zeroes them and fills slots 1..count. For each id (NO_ENTRY
   leaves the slot empty) it seeks to that Record, copies its fields, seeks via
   the data offset table to the entry's data and reads count words into a newly
   allocated buffer. Halts if allocation fails or the pool overflows and the
   card ROM ID check differs. Restores the file position on exit. */
void game_audio_load_samples(s32 dynamic) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr sp_va = ds_stack_alloc(0xf4);
    u8 *sp = DS_PTR(u8, sp_va);
    u16 *ids = (u16 *)(sp + 0x2c);
    Record *rec = (Record *)(sp + 8);
    ds_ptr pool_va = DS_ADDR(data_0210daf0);
    ds_ptr cur_va = DS_FIELD_R(ds_ptr, pool_va, 0);
    ds_ptr hdr_va = DS_ADDR(data_0210dbd0);
    u8 obj_count = DS_FIELD_R(u8, cur_va, 0x30);
    ds_ptr base = DS_FIELD_R(ds_ptr, pool_va, 8);
    s32 fileOfs;
    s32 i;
    ds_ptr entry_va;
    ds_ptr data_va;

    game_audio_read_archive((s32)(sp_va + 0x2cu), (s32)obj_count * 2);
    DS_FIELD_W(s32, sp_va, 0, func_020ba7c8());
    if (dynamic != 0) {
        DS_FIELD_W(ds_ptr, cur_va, 0,
                   game_heap_alloc((u32)(((u32)obj_count + 1u) * sizeof(Entry)), 3, 4));
        if (DS_FIELD_R(ds_ptr, cur_va, 0) == 0) {
            if (rom_id_mismatch()) {
                game_error_show_message(0);
                for (;;) {
                }
            }
        }
    } else {
        u32 used = DS_FIELD_R(u32, pool_va, 0x18);
        DS_FIELD_W(ds_ptr, cur_va, 0, (ds_ptr)((u32)base + used));
        DS_FIELD_W(u32, pool_va, 0x18,
                   used + ((((u32)obj_count + 1u) * sizeof(Entry) + 3u) & ~3u));
        if (DS_FIELD_R(u32, pool_va, 0x18) >= DS_FIELD_R(u32, pool_va, 0x1c)) {
            if (rom_id_mismatch()) {
                game_error_show_message(0);
                for (;;) {
                }
            }
        }
    }
    func_0205e624(DS_FIELD_R(ds_ptr, cur_va, 0), 0,
                  (u32)(((u32)obj_count + 1u) * sizeof(Entry)));

    for (i = 1; i < (s32)obj_count + 1; i++) {
        entry_va = (ds_ptr)((u32)DS_FIELD_R(ds_ptr, cur_va, 0) +
                            (u32)i * (u32)sizeof(Entry));
        if (ids[i - 1] == (u16)NO_ENTRY) {
            DS_FIELD_W(u8, entry_va, 4, 0);
            DS_FIELD_W(u8, entry_va, 5, 0);
            DS_FIELD_W(s32, entry_va, 8, 0);
            DS_FIELD_W(ds_ptr, entry_va, 0, 0);
        } else {
            fileOfs = DS_FIELD_R(s32, hdr_va, HDR_RECORD_TABLE * 4) +
                      (s32)ids[i - 1] * (s32)sizeof(Record);
            func_020ba778(fileOfs, 0);
            game_audio_read_archive((s32)(sp_va + 8u), (s32)sizeof(Record));
            DS_FIELD_W(u8, entry_va, 4, rec->b4);
            DS_FIELD_W(u8, entry_va, 5, rec->b5);
            DS_FIELD_W(u8, entry_va, 6, rec->b6);
            DS_FIELD_W(u8, entry_va, 7, rec->b7);
            DS_FIELD_W(s32, entry_va, 8, rec->count);
            DS_FIELD_W(s32, entry_va, 0xc, rec->fc);
            DS_FIELD_W(s32, entry_va, 0x10, rec->f10);
            DS_FIELD_W(s32, entry_va, 0x14, rec->f14);
            DS_FIELD_W(s32, entry_va, 0x18, rec->f18);
            DS_FIELD_W(s32, entry_va, 0x1c, rec->f1c);
            DS_FIELD_W(u8, entry_va, 0x20, rec->b20);
            DS_FIELD_W(u8, entry_va, 0x21, rec->b21);
            DS_FIELD_W(u8, entry_va, 0x22, rec->b22);
            DS_FIELD_W(u8, entry_va, 0x23, rec->b23);
            func_020ba778(DS_FIELD_R(s32, hdr_va, HDR_DATA_TABLE * 4) +
                          (s32)rec->id * 4, 0);
            game_audio_read_archive((s32)(sp_va + 4u), 4);
            func_020ba778(DS_FIELD_R(s32, sp_va, 4), 0);
            if (dynamic != 0) {
                data_va = game_heap_alloc((u32)(DS_FIELD_R(s32, entry_va, 8) * 4), 3, 4);
                DS_FIELD_W(ds_ptr, entry_va, 0, data_va);
                if (data_va == 0) {
                    if (rom_id_mismatch()) {
                        game_error_show_message(0);
                        for (;;) {
                        }
                    }
                }
            } else {
                u32 used = DS_FIELD_R(u32, pool_va, 0x18);
                data_va = (ds_ptr)((u32)base + used);
                DS_FIELD_W(ds_ptr, entry_va, 0, data_va);
                DS_FIELD_W(u32, pool_va, 0x18,
                           used + (((u32)(DS_FIELD_R(s32, entry_va, 8) * 4) + 3u) & ~3u));
                if (DS_FIELD_R(u32, pool_va, 0x18) >= DS_FIELD_R(u32, pool_va, 0x1c)) {
                    if (rom_id_mismatch()) {
                        game_error_show_message(0);
                        for (;;) {
                        }
                    }
                }
            }
            DS_FIELD_W(ds_ptr, entry_va, 0,
                       (ds_ptr)game_audio_read_archive((s32)DS_FIELD_R(ds_ptr, entry_va, 0),
                                             DS_FIELD_R(s32, entry_va, 8) * 4));
        }
    }
    func_020ba778(DS_FIELD_R(s32, sp_va, 0), 0);
    ds_stack_restore(sp_mark);
    return;
}
