/* Converted from lsw2-cpp (func_020272f4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} WordArg;

typedef struct {
    u8 pad0[0x14];
    s32 pos[3];
    s32 radius;} Node;

typedef struct {
    u8 id;
    u8 pad[7];} Slot;

typedef struct {
    ds_ptr nodes;
    Slot slots[10];
    u8 pad54;
    u8 count;
    u8 cur;} Path;

/* Node referenced by slot i of the path (i == -1 selects the current slot). */
static inline Node *path_node(Path *path, s32 i) {
    if (i == -1) {
        i = path->cur;
    }
    /* ARM: ldr r3,[path]; ldrb r0,[slot,#4]; ldr r2,[r3]; ldr r0,[r2,r0,lsl #2]. */
    ds_ptr table = DS_FIELD_R(ds_ptr, path->nodes, 0u);
    ds_ptr node_va = DS_PTR(ds_ptr, table)[path->slots[i].id];
    return DS_PTR(Node, node_va);
}

/* Runs the position/radius test func_0200aef8 (also used by func_02027124 as a
  * "point within node radius" check) on the current path slot's node and pos.
  * The current slot index is the byte at 0x56 advanced by func_020272cc. */
s32 func_020272f4(ds_ptr path_va, ds_ptr pos) {
    Path *path = (path_va != 0u) ? DS_PTR(Path, path_va) : NULL;
    Node *n = path_node(path, path->cur);
    WordArg r;
    r.v = n->radius;
    /* ARM: add r0,r0,#20 (node+0x14 = pos), ldr r2,[node,#32] (radius). */
    return func_0200aef8(ds_host_to_va(&n->pos), pos, r.v);
}
