/* Converted from lsw2-cpp (func_0205aca0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct FSFile FSFile;

typedef struct MapNode {
    u8 links[0x10];
    ds_ptr value;} MapNode;
typedef struct Map {
    s32 count;
    MapNode head;} Map;

enum {
    ROM_ID_CHECK_BIT  = 0x800,   /* DS_GLOBAL(s32, data_027e02a8) bit: verify the card ROM ID */
    FILE_ACTIVE_BYTE  = 0x49,    /* byte in DS_GLOBAL(s32, data_027e0340) set around file I/O */
    SEEK_FROM_START   = 0,       /* FS_SeekFile origin */
    PACKED_SIZE_SHIFT = 8,      /* packed header: unpacked size in bits 8..31 */
    MAP_HEAD_OFF      = 4,      /* ARM r0 = r8 + 4: address of Map.head */
    MAPNODE_VALUE_OFF = 0x10,   /* ARM [r4, #16]: MapNode.value */
};

static inline s32 rom_id_mismatch(void) {
    u32 id;

    if ((DS_GLOBAL(s32, data_027e02a8) & ROM_ID_CHECK_BIT) != 0) {
        MIi_LockCard();
        id = CARDi_ReadRomID();
        MIi_UnlockCard();
        if (id != DS_GLOBAL(u32, data_02101d7c)) {
            return 1;
        }
    }
    return 0;
}

static inline void toggle_flag(void) {
    if (DS_GLOBAL(s32, data_027e02a4) == 0) {
        DS_GLOBAL(s32, data_027e02a4) = 1;
    } else {
        DS_GLOBAL(s32, data_027e02a4) = 0;
    }
}

/* Returns the data for resource `id`, loading it on a cache miss.
   The cache map (DS_GLOBAL(ds_ptr, data_021027f4)) is searched for id; on a hit the entry is
   passed to func_0205b1e0 with arg1 and its stored data pointer returned.
   On a miss func_0205abb4 gives the resource's offset and size, the shared
   file DS_GLOBAL(s32, data_027e0340) is seeked there and `size` bytes are read into a
   buffer from func_0205e540. When `packed` is set the buffer is unpacked by
   func_02059efc into a second buffer sized from its header, the first
   buffer is released, and DS_GLOBAL(s32, data_027e02a4) is toggled around the allocation.
   The result is inserted into the cache with id, arg1 and packed. Returns
   NULL when the lookup, seek or allocation fails; halts (func_02054e78)
   if the card ROM ID check fails after a failure or after the read. */
ds_ptr game_resource_load(u16 id, s32 arg1, s32 packed) {
    ds_ptr mark;
    ds_ptr key_slot;   /* ARM sp+4  */
    ds_ptr it_slot;    /* ARM sp+8  */
    ds_ptr size_slot;  /* ARM sp+12 */
    ds_ptr off_slot;   /* ARM sp+16 */
    ds_ptr cache;
    ds_ptr it;
    ds_ptr data;
    ds_ptr unpacked;
    s32 offset;
    s32 size;

    /* func_0205af6c and func_0205abb4 receive DS addresses of these slots,
       so place them in the DS scratch arena rather than on the host stack. */
    mark      = ds_stack_mark();
    key_slot  = ds_stack_alloc(2);
    it_slot   = ds_stack_alloc(4);
    size_slot = ds_stack_alloc(4);
    off_slot  = ds_stack_alloc(4);

    cache = DS_GLOBAL(ds_ptr, data_021027f4);
    DS_FIELD_W(u16, key_slot, 0, id);
    func_0205af6c(it_slot, cache, key_slot);
    it = DS_FIELD_R(ds_ptr, it_slot, 0);
    data = it;
    if (it == (ds_ptr)((u32)cache + MAP_HEAD_OFF)) {
        data = 0;
    } else {
        ds_ptr value = DS_FIELD_R(ds_ptr, it, MAPNODE_VALUE_OFF);
        func_0205b1e0((s32)cache, (s32)value, arg1);
        data = DS_FIELD_R(ds_ptr, value, 0);
    }
    if (data == 0) {
        if (game_resource_lookup_entry((s32)id, off_slot, size_slot) == 0) {
            if (rom_id_mismatch()) {
                game_error_show_message(0);
                for (;;) {
                }
            }
            ds_stack_restore(mark);
            return 0;
        }
        DS_FIELD_W(s8, DS_ADDR(data_027e0340), FILE_ACTIVE_BYTE, 1);
        offset = DS_FIELD_R(s32, off_slot, 0);
        if (FS_SeekFile(DS_ADDR(data_027e0340), offset, SEEK_FROM_START) == 0) {
            if (rom_id_mismatch()) {
                game_error_show_message(0);
                for (;;) {
                }
            }
            ds_stack_restore(mark);
            return 0;
        }
        if (packed != 0) {
            toggle_flag();
        }
        size = DS_FIELD_R(s32, size_slot, 0);
        data = game_heap_alloc((u32)size, 3, 4);
        if (packed != 0) {
            toggle_flag();
        }
        if (data != 0) {
            func_020d2cbc(DS_ADDR(data_027e0340), data, size);
            if (rom_id_mismatch()) {
                game_error_show_message(0);
                for (;;) {
                }
            }
            if (packed != 0) {
                unpacked = game_heap_alloc((u32)DS_FIELD_R(u32, data, 0) >> PACKED_SIZE_SHIFT, 3, 4);
                func_02059efc(data, unpacked);
                func_0205e5b0((s32)data);
                data = unpacked;
            }
            DS_FIELD_W(s8, DS_ADDR(data_027e0340), FILE_ACTIVE_BYTE, 0);
            func_0205b01c((s32)DS_GLOBAL(ds_ptr, data_021027f4), id, arg1, packed, (s32)data);
        } else if (rom_id_mismatch()) {
            game_error_show_message(0);
            for (;;) {
            }
        }
    }
    ds_stack_restore(mark);
    return data;
}
