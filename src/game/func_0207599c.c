/* Converted from lsw2-cpp (func_0207599c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* One-byte empty object (allocator-like tag): always zeroed, passed by value
 * to the storage helper, never read. */
typedef struct Tag {
    u8 b;} Tag;

/* Growable array of 32-bit elements (also used by func_02075064/func_02075710). */
typedef struct Vec {
    ds_ptr begin; /* element storage */
    s32 size;   /* live elements */
    s32 cap;    /* allocated elements */} Vec;

/* Temporary replacement storage built while the array grows. */
typedef struct Buf {
    ds_ptr begin; /* storage set by func_02075b34 */
    s32 size;      /* live elements in the buffer */
    s32 cap;       /* allocated elements, set by func_02075b34 */
    ds_ptr allocref; /* &owner->cap (owner's capacity/allocator slot) */
    s32 pos;       /* index of the first live element inside begin[] */} Buf;

enum {
    ELEM_BYTES = 4,
};

/* Takes the address of a zeroed one-byte compound literal so its (dead)
 * store keeps its own stack slot, like the empty temporaries in the original. */
static inline void tag_use(const Tag *t) {
    (void) t;
} // FAKE: no-op use keeps the dead stack tag stores

/* Element distance end - start. */
static inline s32 ptr_dist(const s32 *start, const s32 *end) {
    return end - start;
}

/* Slow path of appending `count` copies of *value to v (caller func_02075710
 * passes count 1 when the array is full).  Steps:
 *  1. func_02075784 picks the new capacity for a shortfall of
 *     size + count - cap elements: cap + max(shortfall, 3 * (cap + 1) / 5),
 *     or (cap + 1) / 2 for larger arrays, 0x3fffffff at most (overflow is
 *     reported through func_02075b1c);
 *  2. func_02075b34 allocates new_cap elements (new_cap * 4 bytes through
 *     func_0205e824, aborts on failure) into the temporary buffer;
 *  3. the copies are written at buffer index old size, then the old elements
 *     are copied in front of them and the old storage is zeroed;
 *  4. v and the buffer swap storage, size and capacity, and func_02075b00
 *     clears the buffer and hands the old storage to func_0205e84c.
 */
void func_0207599c(ds_ptr v_va, u32 count, ds_ptr value_va) {
    Vec *v = (v_va != 0u) ? DS_PTR(Vec, v_va) : NULL;
    s32 *value = (value_va != 0u) ? DS_PTR(s32, value_va) : NULL;
    ds_ptr b_mark;
    ds_ptr b_va;
    Buf *b;
    s32 *dst;
    ds_ptr old_begin_va;
    s32 *old_begin;
    s32 old_size, old_bytes, front, left;
    s32 tmp;
    s32 *cp;
    u32 new_cap;

    b_mark = ds_stack_mark();
    b_va = ds_stack_alloc((u32)sizeof(Buf));
    b = DS_PTR(Buf, b_va);

    b->begin    = 0;
    b->size     = 0;
    b->cap      = 0;
    b->pos      = 0;
    b->allocref = (ds_ptr)((u32)v_va + (u32)8);
    new_cap    = func_02075784(v_va, (u32)(v->size + count - v->cap), value_va);
    {
        Tag t;
        t.b = 0;
        tag_use(&(Tag) {0}); // FAKE: see tag_use
        func_02075b34(b_va, new_cap, (u32)t.b);
    }

    /* Fill the new copies after the slots reserved for the old elements. */
    b->pos = v->size;
    tag_use(&(Tag) {0}); // FAKE: see tag_use
    dst = DS_PTR(s32, (u32)b->begin + ((u32)b->pos + (u32)b->size) * (u32)ELEM_BYTES);
    for (left = (s32)count; left != 0; left--) {
        *dst++ = *value;
    }
    b->size += (s32)count;

    /* Move the old elements in front of the copies and zero the old storage. */
    old_begin_va = v->begin;
    old_begin = DS_PTR(s32, old_begin_va);
    old_size  = ptr_dist(old_begin, old_begin + v->size);
    tag_use(&(Tag) {0}); // FAKE: see tag_use
    old_bytes = old_size * ELEM_BYTES;
    front     = b->pos - old_size;
    b->pos     = front;
    ds_memcpy((ds_ptr)((u32)b->begin + (u32)front * (u32)ELEM_BYTES),
              old_begin_va, (u32)old_bytes);
    ds_memset(old_begin_va, 0, (u32)old_bytes);
    b->size += old_size;
    tag_use(&(Tag) {0}); // FAKE: see tag_use
    v->size = 0;

    /* Swap the buffer into v; the buffer then owns the old storage. */
    cp       = &b->cap; // FAKE: pointer local forces address-register swap
    tmp      = v->cap;
    v->cap   = *cp;
    *cp      = tmp;
    tmp      = (s32) v->begin;
    v->begin = b->begin;
    b->begin = (ds_ptr) tmp;
    tmp      = v->size;
    v->size  = b->size;
    b->size  = tmp;
    func_02075b00(b_va);
    ds_stack_restore(b_mark);
}
