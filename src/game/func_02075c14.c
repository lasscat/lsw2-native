/* Converted from lsw2-cpp (func_02075c14) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02075c14 (236 bytes).
 *
 * Collects the objects of a list that are close enough to the target and
 * sorts them by distance:
 *  - ctx->entries[] holds {object, distance} pairs (8 bytes each, 32 slots),
 *    ctx->radius is the search radius and ctx->count the number of hits.
 *  - func_0200f5d0() measures the squared distance and returns non-zero when
 *    the object is inside the radius; the distance is written through the
 *    last argument.
 *  - func_020dde64() is the engine's quicksort; its fifth argument is the
 *    scratch stack it uses, so a 48 byte buffer (6 words per level, 6 levels
 *    for 32 elements) is passed on the stack.
 */
typedef struct {
    ds_ptr obj;
    s32 dist;
} Entry;

typedef struct {
    Entry entries[32];
    s32 radius;
    u32 count;
} Ctx;

typedef struct {
    u32 pad;
    ds_ptr head;
} List;

void func_02075c14(ds_ptr ctx_va, ds_ptr target, ds_ptr list_va) {
    Ctx *ctx = (ctx_va != 0u) ? DS_PTR(Ctx, ctx_va) : NULL;
    List *list = (list_va != 0u) ? DS_PTR(List, list_va) : NULL;
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr dist_va = ds_stack_alloc(4u);
    ds_ptr stack_va = ds_stack_alloc(48u);
    ds_ptr node_va;

    ctx->count = 0u;
    DS_FIELD_W(s32, dist_va, 0u, 0);
    for (node_va = list->head; node_va != 0u && ctx->count < 0x20u; node_va = DS_FIELD_R(ds_ptr, node_va, 4u)) {
        ds_ptr obj = DS_FIELD_R(ds_ptr, node_va, 0u);
        if (obj == target) {
            continue;
        }
        if ((DS_FIELD_R(u16, obj, 0xCu) & 0x17u) == 0u) {
            continue;
        }
        if ((DS_FIELD_R(u32, obj, 8u) & 0x100803u) != 0x100001u) {
            continue;
        }
        if (func_0200f5d0(target + 0xB0u, obj + 0xB0u, ctx->radius, dist_va) == 0) {
            continue;
        }
        ctx->entries[ctx->count].obj = obj;
        ctx->entries[ctx->count].dist = DS_FIELD_R(s32, dist_va, 0u);
        ctx->count++;
    }
    if (ctx->count <= 1u) {
        ds_stack_restore(sp_mark);
        return;
    }
    func_020dde64(ctx_va, ctx->count, 8u, DS_ADDR(func_02075bc0), stack_va);
    ds_stack_restore(sp_mark);
}
