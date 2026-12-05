/* Converted from lsw2-cpp (func_0204f1ec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0204f1ec (432 bytes).
 *
 * Constructor-like routine: it clears the whole object, fills a small
 * control struct through func_01ff9f20, bails out when that failed and
 * otherwise copies the result of func_0204dbd8 back into the object.
 *
 * The three V3 groups are copied with the "source address != destination
 * address" test the original compiler emitted for them.
 */
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} V3;

typedef struct {
    s32 s;
    V3 v;
} Pair;

typedef struct {
    V3 a;
    s32 b;
    s32 c;
    s32 d;
    Pair p[3];
} Big;

typedef struct {
    u8 pad[0x26];
    u8 f26;
} Node;

typedef struct {
    u8 pad[0x20];
    ds_ptr f20;
} A1;

typedef struct {
    s32 a0;
    s32 a1;
    s32 a2;
    s32 a3;
    s32 a4;
    s32 a5;
    s32 a6;
} S7;

void func_0204f1ec(ds_ptr this_va, ds_ptr a1_va, s32 a2, s32 a3, s32 a5) {
    Big *this = (this_va != 0u) ? DS_PTR(Big, this_va) : NULL;
    A1 *a1 = (a1_va != 0u) ? DS_PTR(A1, a1_va) : NULL;
    ds_ptr mark = ds_stack_mark();
    ds_ptr s_va = ds_stack_alloc((u32)sizeof(S7));
    ds_ptr tmp_va = ds_stack_alloc((u32)sizeof(Big));
    S7 *s = DS_PTR(S7, s_va);
    Big *tmp = DS_PTR(Big, tmp_va);
    Pair *end;
    Pair *p;
    ds_ptr node_va;

    this->a.x = 0;
    this->a.y = 0;
    this->a.z = 0;
    this->b   = 0;
    this->c   = 0;
    this->d   = 0;
    p         = this->p;
    end       = this->p + 3;
    do {
        p->s   = 0;
        p->v.x = 0;
        p->v.y = 0;
        p->v.z = 0;
        p++;
    } while (p < end);

    s->a0 = 0;
    s->a1 = 0;
    s->a2 = 0;
    s->a3 = 0;
    s->a4 = 0x2000;
    s->a5 = 0;
    s->a6 = 0;

    node_va = a1->f20;
    if (node_va != 0u && DS_FIELD_R(u8, node_va, 0x26) != 0) {
        func_01ff9f20(a1_va, node_va, a3, s_va);
    }

    if (s->a4 <= 0x1000) {
        this->c = s->a6;
        ds_stack_restore(mark);
        return;
    }

    func_0204dbd8(tmp_va, a1_va, node_va, a2, a3, a5);

    if (this_va != tmp_va) {
        this->a.x = tmp->a.x;
        this->a.y = tmp->a.y;
        this->a.z = tmp->a.z;
    }
    this->b      = tmp->b;
    this->c      = tmp->c;
    this->d      = tmp->d;
    this->p[0].s = tmp->p[0].s;
    if ((this_va + 0x1Cu) != (tmp_va + 0x1Cu)) {
        this->p[0].v.x = tmp->p[0].v.x;
        this->p[0].v.y = tmp->p[0].v.y;
        this->p[0].v.z = tmp->p[0].v.z;
    }
    this->p[1].s = tmp->p[1].s;
    if ((this_va + 0x2Cu) != (tmp_va + 0x2Cu)) {
        this->p[1].v.x = tmp->p[1].v.x;
        this->p[1].v.y = tmp->p[1].v.y;
        this->p[1].v.z = tmp->p[1].v.z;
    }
    this->p[2].s = tmp->p[2].s;
    if ((this_va + 0x3Cu) != (tmp_va + 0x3Cu)) {
        this->p[2].v.x = tmp->p[2].v.x;
        this->p[2].v.y = tmp->p[2].v.y;
        this->p[2].v.z = tmp->p[2].v.z;
    }
    ds_stack_restore(mark);
}
