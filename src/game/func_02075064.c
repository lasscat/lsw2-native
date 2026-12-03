/* Converted from lsw2-cpp (func_02075064) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02075064 (216 bytes).
 * Names and types are inferred from the binary.
 */
typedef struct {
    ds_ptr data;
    u32 size;
    u32 capacity;} Vec;

typedef struct {
    u8 b;} Tag;

static inline void push_back(Vec *v, u32 *value) {
    volatile s8 tag; // FAKE: dead one-byte temporary kept in its own stack slot
    u32 size;

    tag  = 0;
    size = *(volatile u32 *) &v->size; // FAKE: size is re-read after the tag store
    if (size < v->capacity) {
        u32 n = size + 1;
        u32 *slot;

        v->size = n;
        slot    = &v->data[n - 1];
        *slot   = *value;
        return;
    }
    func_02075710(v, value, (Tag) {0});
}

void func_02075064(ds_ptr v_va, u32 value, u32 idx) {
    Vec *v = (v_va != 0u) ? DS_PTR(Vec, v_va) : NULL;
    volatile s8 tag; // FAKE: dead one-byte temporary kept in its own stack slot
    u32 need = idx + 1;

    if (v->capacity < need) {
        u32 size = v->size;
        if (need > size) {
            func_02075698(v, need - size, (Tag) {0});
        } else if (need < size) {
            tag     = 0;
            v->size = *(volatile u32 *) &v->size - (size - need); // FAKE: size is re-read after the tag store
        }
    }
    push_back(v, &value);
}
