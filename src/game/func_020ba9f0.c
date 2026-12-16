/* Converted from lsw2-cpp (func_020ba9f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    ds_ptr ptr;
    u16 id;
    s8 refs;
    u8 f07;
    u8 flags;
    u8 f09;
    u8 f0a;
    u8 pad0b;
    s32 count;
    s32 f10;
    s32 f14;
    s32 f18;
} SndSlot;

typedef struct {
    u16 off;
    u16 pad02;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
    s32 w8;
    s32 wc;
    s32 w10;
    s32 w14;
    u8 rest[0xc];
} SndHdr;

DS_STATIC_ASSERT(sizeof(SndSlot) == 0x1c, "SndSlot must be 0x1c bytes");
DS_STATIC_ASSERT(sizeof(SndHdr) == 0x24, "SndHdr must be 0x24 bytes");

enum {
    SND_NO_ENTRY        = 0xFF,
    SND_ID_NONE         = 0xFFFF,
    SND_SLOT_LAST       = 23,
    SND_SLOT_SIZE       = 0x1C,
    SND_KIND_REFCOUNTED = 7,
    SND_HDR_SIZE        = 0x24,
    SND_FLAG_PACKED     = 0x8,
    SND_FLAG_WIDE       = 0x2,
    SND_F0A_SET         = 0x80,
    SND_F0A_DEFAULT     = 0x20,
    SND_ALLOC_A         = 3,
    SND_ALLOC_B         = 4,
};

/*
 * Loads sound entry `id` from the file table into a free slot (or reuses an
 * already loaded refcounted slot for the same id) and returns the slot index.
 * `arg` carries the 3-word struct (low byte of arg.x is `kind`) forwarded to
 * func_020bace0 after the slot is filled.
 */
s32 func_020ba9f0(u16 id, ds_vec3 arg) {
    u8 arg_kind = (u8) arg.x;
    ds_ptr sp_mark;
    ds_ptr frame_va;
    ds_ptr pos_va;
    ds_ptr hdr_va;
    SndHdr *hdr;
    s32 pos;
    ds_ptr slot_va;
    SndSlot *slot;
    ds_ptr p;
    s32 found;
    s32 i;
    ds_ptr data_va;
    u32 size;
    s32 decoded;
    u32 count;
    u8 fl;
    u32 width;

    if (id == SND_ID_NONE) {
        return SND_NO_ENTRY;
    }
    found = SND_NO_ENTRY;
    p     = DS_ADDR(data_0210dea4);
    for (i = SND_SLOT_LAST; i >= 0; p -= SND_SLOT_SIZE, i--) {
        if (DS_FIELD_R(s32, p, 0x178) == 0) {
            found = i;
        } else if (id == DS_FIELD_R(u16, p, 0x17C) && DS_FIELD_R(s8, p, 0x17E) > 0 && arg_kind == SND_KIND_REFCOUNTED) {
            ds_ptr refs_va = DS_ADDR(data_0210dd98) + (u32) i * SND_SLOT_SIZE + 6u;
            DS_FIELD_W(s8, refs_va, 0, (s8) (DS_FIELD_R(s8, refs_va, 0) + 1));
            return i;
        }
    }
    if (found == SND_NO_ENTRY) {
        return SND_NO_ENTRY;
    }

    sp_mark  = ds_stack_mark();
    frame_va = ds_stack_alloc(0x28u);
    pos_va   = frame_va;
    hdr_va   = frame_va + 4u;
    hdr      = DS_PTR(SndHdr, hdr_va);

    pos     = DS_FIELD_R(s32, DS_ADDR(data_0210db84), 0x7C) + (s32) ((u32) id * SND_HDR_SIZE);
    slot_va = DS_ADDR(data_0210dd98) + (u32) found * SND_SLOT_SIZE;
    slot    = DS_PTR(SndSlot, slot_va);

    DS_FIELD_W(s32, pos_va, 0, pos);
    func_020ba778(pos, 0);
    game_audio_read_archive((s32) hdr_va, SND_HDR_SIZE);
    slot->id = id;
    if (arg_kind == SND_KIND_REFCOUNTED) {
        slot->refs = 1;
    } else {
        slot->refs = -1;
    }
    slot->f07   = hdr->b4;
    slot->flags = hdr->b5;
    slot->f09   = hdr->b6;
    slot->f0a   = hdr->b7;
    slot->count = hdr->w8;
    slot->f10   = hdr->wc;
    slot->f14   = hdr->w10;
    slot->f18   = hdr->w14;
    if (slot->f0a & SND_F0A_SET) {
        slot->f0a = (u8) (slot->f0a & ~SND_F0A_SET);
    } else {
        slot->f0a = SND_F0A_DEFAULT;
    }
    func_020ba778(DS_FIELD_R(s32, DS_ADDR(data_0210db84), 0x5C) + (s32) ((u32) hdr->off << 2), 0);
    game_audio_read_archive((s32) pos_va, 4);
    pos = DS_FIELD_R(s32, pos_va, 0);
    ds_stack_restore(sp_mark);

    func_020ba778(pos, 0);
    if (slot->count != 0) {
        decoded   = 0;
        slot->ptr = 0u;
        fl        = slot->flags;
        if (fl & SND_FLAG_PACKED) {
            count = (u32) slot->count;
            size  = count << 2;
            if (arg_kind != SND_KIND_REFCOUNTED) {
                slot->flags = (u8) (slot->flags & ~SND_FLAG_PACKED);
                width       = count << 3;
                if (slot->flags & SND_FLAG_WIDE) {
                    width <<= 1;
                }
                decoded   = 1;
                slot->ptr = game_heap_alloc(width, SND_ALLOC_A, SND_ALLOC_B);
                if (slot->ptr == 0u) {
                    return SND_NO_ENTRY;
                }
            }
        } else {
            size = (u32) slot->count << 2;
        }
        data_va = game_heap_alloc(size, SND_ALLOC_A, SND_ALLOC_B);
        if (data_va == 0u) {
            if (slot->ptr != 0u) {
                func_0205e5b0((s32) slot->ptr);
                slot->ptr = 0u;
            }
            return SND_NO_ENTRY;
        }
        game_audio_read_archive((s32) data_va, (s32) size);
        game_card_halt_on_rom_mismatch();
        if (decoded == 1) {
            func_020b9cc4(slot->ptr, data_va, (u32) slot->count << 3, (u32) ((slot->flags & SND_FLAG_WIDE) != 0));
            func_0205e5b0((s32) data_va);
        } else {
            slot->ptr = data_va;
        }
        func_020bace0(slot_va, arg);
    } else {
        return SND_NO_ENTRY;
    }
    return found;
}
