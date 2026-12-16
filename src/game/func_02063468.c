/* Converted from lsw2-cpp (func_02063468) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u32 sig;
    u8 pad[8];} Entry;

typedef struct {
    u8 pad[0x1e];
    u16 sum;} Header;

enum {
    HEADER_FIRST_BLOCK = 0, /* block index; the callees scale by 0x10 bytes */
    HEADER_BLOCKS      = 2, /* 2 x 0x10 bytes = sizeof(Header) */
    HEADER_WORDS       = 8,
};

/* Fetches the 0x20-byte header copy via func_02063610 (0 = failure, returned as 0).
 * Otherwise re-seals the in-memory header: clears sum, then stores the negated 16-bit
 * halfword sum so the whole header sums to zero. If the sealed header differs from the
 * fetched copy in any word, passes it to func_02063648 and returns that result;
 * else returns the fetch result. */
s32 game_save_sync_header(void) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr fetched_va = ds_stack_alloc(sizeof(u32) * HEADER_WORDS);
    u32 *fetched = DS_PTR(u32, fetched_va);
    ds_ptr header_va = DS_ADDR(data_02104364);
    s32 result;
    u32 *cur;
    u32 *ref;
    u32 words_left;

    result = game_save_read_blocks(HEADER_FIRST_BLOCK, HEADER_BLOCKS, (s32)fetched_va);
    if (result == 0) {
        ds_stack_restore(mark);
        return 0;
    }
    DS_GLOBAL(Header, data_02104364).sum = 0;
    DS_GLOBAL(Header, data_02104364).sum = -func_02063510(header_va, sizeof(Header));
    cur               = DS_PTR(u32, header_va);
    ref               = fetched;
    words_left        = HEADER_WORDS;
    do {
        if (*cur != *ref) {
            break;
        }
        cur++;
        ref++;
    } while (--words_left != 0);
    if (words_left != 0) {
        result = game_save_write_blocks(HEADER_FIRST_BLOCK, HEADER_BLOCKS, (s32)header_va);
    }
    ds_stack_restore(mark);
    return result;
}
