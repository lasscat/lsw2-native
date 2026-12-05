/* Converted from lsw2-cpp (func_02027240) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Node {
    u8 pad0[0x10];
    ds_ptr value;
    u8 pad14[0x18];
    ds_ptr next;} Node;

typedef struct {
    u8 pad0[0x10];
    ds_ptr head;} Graph;

typedef struct {
    int a;
    ds_ptr node;} ListPos;

typedef struct {
    ds_ptr x;
    ListPos first;
    ListPos cur;} ListIter;

typedef struct {
    u8 id;
    int value;} Entry;

enum {
    MAX_ENTRIES = 10
};

typedef struct {
    ds_ptr graph;
    Entry entries[MAX_ENTRIES];} Obj;

static inline ds_ptr iter_begin(ListIter *it, ds_ptr head) {
    it->first.a    = 0;
    it->first.node = head;
    it->cur        = it->first;
    it->cur.a      = 0; // FAKE: redundant reset (first.a is already 0) orders the cur.node store before cur.a
    return it->cur.node;
}

static inline ds_ptr iter_next(ListIter *it, ds_ptr n) {
    it->x        = 0;
    it->cur.node = DS_PTR(Node, n)->next;
    return it->cur.node;
}

/* Walks the graph's node list (head at graph+0x10, next at node+0x2c) and fills
 * up to MAX_ENTRIES entries with func_020754e8(graph, node) (stored as a byte)
 * and the node's value word. If any entry was filled, entries[0].value is
 * overwritten with DS_ADDR(data_020ece84). Returns the entry count (the caller,
 * func_02027098, stores it as a u8 at obj+0x55). */
s32 func_02027240(ds_ptr obj_va) {
    Obj *obj = (obj_va != 0u) ? DS_PTR(Obj, obj_va) : NULL;
    ds_ptr cur;
    ListIter it;
    u32 i = 0;
    cur   = iter_begin(&it, DS_PTR(Graph, obj->graph)->head);
    if (cur != 0) {
        do {
            if (i >= MAX_ENTRIES) {
                break;
            }
            obj->entries[i].id    = func_020754e8((s32)obj->graph, (s32)cur);
            obj->entries[i].value = (int) DS_PTR(Node, cur)->value;
            i++;
            cur = iter_next(&it, cur);
        } while (cur != it.x);
    }
    if (i != 0) {
        obj->entries[0].value = (int) DS_ADDR(data_020ece84);
    }
    return i;
}
