/* Converted from lsw2-cpp (func_02075850) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Growable array of 32-bit elements (same layout as in func_02075698). */
typedef struct {
    ds_ptr data;  /* element storage */
    u32 size;     /* live elements */
    u32 capacity; /* allocated elements */
} Vec;

/* Temporary replacement storage built while the array grows. */
typedef struct {
    ds_ptr data;    /* storage set by func_02075b34 */
    u32 size;       /* live elements in the buffer */
    u32 capacity;   /* allocated elements, set by func_02075b34 */
    ds_ptr cap_ref; /* &owner->capacity */
    u32 start;      /* index of the first live element inside data[] */
} Buf;

enum {
    ELEM_BYTES = 4,
};

/* Number of live elements, computed as (end - begin) / ELEM_BYTES. */
static inline s32 vsize(const Vec *v) {
    ds_ptr begin = v->data;
    ds_ptr end = begin + v->size * (u32)ELEM_BYTES;
    return (s32)(end - begin) / ELEM_BYTES;
}

/* Slow path of func_02075698: append `count` zeroed elements to v when its
 * capacity is too small.  Steps:
 *  1. func_02075784 picks the new capacity for a shortfall of
 *     size + count - capacity elements;
 *  2. func_02075b34 allocates new_cap elements into the temporary buffer;
 *  3. the new elements are zeroed at buffer index old size, then the old
 *     elements are copied in front of them and the old storage is zeroed;
 *  4. v and the buffer swap capacity, storage and size, and func_02075b00
 *     clears the buffer and frees the old storage (func_02075b7c). */
void func_02075850(ds_ptr v_va, u32 count) {
    Vec *v = (v_va != 0u) ? DS_PTR(Vec, v_va) : NULL;
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr buf_va = ds_stack_alloc((u32)sizeof(Buf));
    Buf *buf = DS_PTR(Buf, buf_va);
    u32 new_cap;
    u32 old_size;
    ds_ptr old_data;
    s32 old_count;

    buf->data = 0u;
    buf->size = 0u;
    buf->capacity = 0u;
    buf->start = 0u;
    buf->cap_ref = v_va + 8u;
    new_cap = func_02075784(v_va, v->size + count - v->capacity, v->size + count);
    func_02075b34(buf_va, new_cap, 0u);

    /* Zero the new elements after the slots reserved for the old ones. */
    old_size = v->size;
    buf->start = old_size;
    ds_memset(buf->data + (old_size + buf->size) * (u32)ELEM_BYTES, 0, count * (u32)ELEM_BYTES);
    buf->size += count;

    /* Copy the old elements in front of them and zero the old storage. */
    old_data = v->data;
    old_count = vsize(v);
    buf->start -= (u32)old_count;
    ds_memcpy(buf->data + buf->start * (u32)ELEM_BYTES, old_data, (u32)old_count * (u32)ELEM_BYTES);
    ds_memset(old_data, 0, (u32)old_count * (u32)ELEM_BYTES);
    buf->size += (u32)old_count;
    v->size = 0u;

    /* Swap the buffer into v; the buffer then owns the old storage. */
    {
        u32 t = v->capacity;
        v->capacity = buf->capacity;
        buf->capacity = t;
    }
    {
        ds_ptr t = v->data;
        v->data = buf->data;
        buf->data = t;
    }
    {
        u32 t = v->size;
        v->size = buf->size;
        buf->size = t;
    }
    func_02075b00(buf_va);
    ds_stack_restore(sp_mark);
}
