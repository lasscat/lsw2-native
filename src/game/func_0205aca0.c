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
ds_ptr func_0205aca0(u16 id, s32 arg1, s32 packed) {
    s32 offset;
    s32 size;
    MapNode *it;
    u16 key;
    Map *cache;
    MapNode *entry;
    void *data;
    void *unpacked;

    cache = DS_GLOBAL(ds_ptr, data_021027f4);
    key   = id;
    func_0205af6c(&it, cache, &key);
    data = it;
    if (data == &cache->head) {
        data = NULL;
    } else {
        entry = data;
        func_0205b1e0(cache, entry->value, arg1);
        data = *entry->value;
    }
    if (data == NULL) {
        if (func_0205abb4(id, &offset, &size) == 0) {
            if (rom_id_mismatch()) {
                func_02054e78(0);
                for (;;) {
                }
            }
            return NULL;
        }
        DS_FIELD_W(s8, DS_ADDR(data_027e0340), FILE_ACTIVE_BYTE, 1);
        if (FS_SeekFile(DS_ADDR(data_027e0340), offset, SEEK_FROM_START) == 0) {
            if (rom_id_mismatch()) {
                func_02054e78(0);
                for (;;) {
                }
            }
            return NULL;
        }
        if (packed != 0) {
            toggle_flag();
        }
        data = func_0205e540(size, 3, 4);
        if (packed != 0) {
            toggle_flag();
        }
        if (data != NULL) {
            func_020d2cbc(DS_ADDR(data_027e0340), data, size);
            if (rom_id_mismatch()) {
                func_02054e78(0);
                for (;;) {
                }
            }
            if (packed != 0) {
                unpacked = func_0205e540(*(u32 *) data >> PACKED_SIZE_SHIFT, 3, 4);
                func_02059efc(data, unpacked);
                func_0205e5b0(data);
                data = unpacked;
            }
            DS_FIELD_W(s8, DS_ADDR(data_027e0340), FILE_ACTIVE_BYTE, 0);
            func_0205b01c(DS_GLOBAL(ds_ptr, data_021027f4), id, arg1, packed, data);
        } else if (rom_id_mismatch()) {
            func_02054e78(0);
            for (;;) {
            }
        }
    }
    return data;
}
