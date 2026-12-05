/* Converted from lsw2-cpp (func_0201b614) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Obj {
    u8 pad0[0x8];
    u32 flags;
    u8 pad1[0x4];
    u32 lo : 13;
    u32 wide : 1;
    u32 hi : 18;
    u32 tile : 10;
    u32 rest : 22;
    u8 pad2[0x2];
    u8 prev;
    u8 cur;
    u8 pad3[0x4];
    ds_ptr res;
    u8 pad4[0x1c];
    u16 x40;
    u16 slot;
    u8 pad5;
    u8 mode;
    u8 idx;
} Obj;

enum {
    NO_SLOT       = 0xffff,         /* func_02064c2c returns 0xffff when allocation fails */
    OBJ_VRAM_MAIN = 0x6400000       /* main-engine OBJ VRAM; +0x200000 per engine = sub OBJ VRAM */
};

/* Engine index (0 or 1) passed as the last argument of the allocator/free calls and
 * used to pick the OBJ VRAM bank of the upload destination. */
static inline s32 vram_flag(Obj *obj) {
    s32 flag;
    if (DS_GLOBAL(u32, data_027e02a8) & 0x200u) {
        flag = 0;
    } else if (obj->flags & 0x80000000u) {
        flag = 0;
    } else {
        flag = 1;
    }
    return flag;
}

static inline s32 needs_slot(Obj *obj, u32 flags, int arg1) {
    if ((arg1 == 1 && (flags & 0x400042u) == 0x400040u) || obj->slot == NO_SLOT) {
        return 1;
    }
    return 0;
}

/* (Re)acquires the OBJ VRAM block for obj: frees the old block with func_02064cac,
 * allocates one of func_0201b368(obj) bytes with func_02064c2c (block index; NO_SLOT on
 * failure), or reuses a block shared through the table at data_02101b1c indexed by the
 * word at data_027e02a4 (12-byte entries with use counts at +0xa). On a fresh allocation
 * the graphics from func_0201b44c are copied to VRAM at block * 32 bytes. Stores block
 * and size in obj, clears flag 0x40 and returns 1 when it uploaded, else 0. */
s32 func_0201b614(ds_ptr obj_va, s32 arg1) {
    Obj *obj = (obj_va != 0u) ? DS_PTR(Obj, obj_va) : NULL;
    u32 table_index = (u32) DS_GLOBAL(s32, data_027e02a4);
    ds_ptr entry;
    u32 slot;
    s32 ok;
    u32 tile;
    u8 mode   = obj->mode;
    u32 flags = obj->flags;

    ok = 1;

    if (needs_slot(obj, flags, arg1)) {
        tile = (u16) func_0201b368(obj_va);
        if (mode & 3u) {
            entry = DS_FIELD_R(ds_ptr, DS_ADDR(data_02101b1c), table_index * 4u) +
                    (u32) obj->idx * 12u;
            if (mode & 1u) {
                if ((DS_FIELD_R(u16, obj->res, 0u) != DS_FIELD_R(u16, entry, 4u) ||
                     DS_FIELD_R(u8, entry, 0xau) == 0u ||
                     obj->cur != DS_FIELD_R(u8, entry, 0xbu)) &&
                    DS_FIELD_R(u32, entry, 0u) !=
                        DS_FIELD_R(u32, DS_ADDR(data_02102988), table_index * 4u)) {
                    if (obj->slot != NO_SLOT) {
                        func_02064cac(obj->slot, obj->x40, (u8) obj->wide, vram_flag(obj));
                        obj->slot = NO_SLOT;
                    }
                    DS_FIELD_W(u8, entry, 0xau, DS_FIELD_R(u8, entry, 0xau) + 1u);
                    DS_FIELD_W(u16, entry, 4u, DS_FIELD_R(u16, obj->res, 0u));
                    DS_FIELD_W(u16, entry, 6u, DS_FIELD_R(u16, obj->res, 2u));
                    slot = (u16) func_02064c2c(0, tile, 0, vram_flag(obj));
                    DS_FIELD_W(u8, entry, 0xbu, obj->cur);
                    DS_FIELD_W(u16, entry, 8u, (u16) slot);
                    DS_FIELD_W(u32, entry, 0u,
                               DS_FIELD_R(u32, DS_ADDR(data_02102988), table_index * 4u));
                } else {
                    if (obj->slot == NO_SLOT) {
                        DS_FIELD_W(u8, entry, 0xau, DS_FIELD_R(u8, entry, 0xau) + 1u);
                    }
                    slot = DS_FIELD_R(u16, entry, 8u);
                    ok   = 0;
                }
            } else {
                u32 cur = obj->cur;
                if (DS_FIELD_R(u8, entry + cur, 0xau) == 0u) {
                    slot = (u16) func_02064c2c(0, tile, 0, vram_flag(obj));
                    DS_FIELD_W(u16, entry + cur * 2u, 8u, (u16) slot);
                } else {
                    slot = DS_FIELD_R(u16, entry + cur * 2u, 8u);
                    ok   = 0;
                }
                DS_FIELD_W(u8, entry + 0xau, cur,
                           DS_FIELD_R(u8, entry + 0xau, cur) + 1u);
                if (cur != obj->prev && obj->slot != NO_SLOT) {
                    u8 cnt = DS_FIELD_R(u8, entry + 0xau, obj->prev);
                    cnt--;
                    DS_FIELD_W(u8, entry + 0xau, obj->prev, cnt);
                    if (DS_FIELD_R(u8, entry + 0xau, obj->prev) == 0u) {
                        func_02064cac(obj->slot, obj->x40, (u8) obj->wide, vram_flag(obj));
                        obj->slot = NO_SLOT;
                        DS_FIELD_W(u16, entry + 8u, (u32) obj->prev * 2u, NO_SLOT);
                    }
                }
            }
        } else {
            if (obj->slot != NO_SLOT) {
                func_02064cac(obj->slot, obj->x40, (u8) obj->wide, vram_flag(obj));
            }
            slot = (u16) func_02064c2c(0, tile, obj->wide, vram_flag(obj));
        }
        if (slot == NO_SLOT) {
            slot = NO_SLOT; /* ARM: cmp r4, r0 / moveq r4, r0 */
            ok   = 0;
            tile = 0;
        }
        obj->slot = slot;
        obj->tile = slot;
        obj->x40  = (u16) tile;
        if (ok == 1) {
            ds_ptr src = (ds_ptr) func_0201b44c(obj_va);
            ds_ptr dst = (ds_ptr) (((u32) vram_flag(obj) << 21) +
                                   (u32) OBJ_VRAM_MAIN + ((u32) obj->slot << 5));
            (void) func_02059efc(src, dst);
        }
        obj->flags &= ~0x40u;
    }
    obj->prev = obj->cur;
    return ok != 0;
}
