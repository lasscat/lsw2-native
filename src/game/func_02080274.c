/* Converted from lsw2-cpp (func_02080274) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} HalfWord;

typedef struct {
    s16 a;
    s16 b;} ShortPair;

typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;} Quad;

typedef struct {
    s32 a;
    s32 b;} Out;

typedef struct {
    ds_ptr obj;
    s16 x;
    s16 y;
    s16 f8;
    s16 fa;
    s16 fc;
    s16 fe;
    Quad q;
    u8 f14;} Elem;

typedef struct {
    u8 pad0[2];
    u8 enabled;
    u8 pad3[0x21];} Entry24;

typedef struct {
    u8 pad00[0x14];
    u32 flags;} Sub;

typedef struct {
    u8 pad00[0x28];
    s32 f28[8];
    u8 spr48[8];
    u8 spr50[8];
    u8 spr58[8];
    u8 f60[8];
    u8 f68[8];
    u8 f70[0x30];
    ds_ptr fa0;
    u8 fa4[6];
    u8 pad_aa[2];
    ds_ptr elems[5];
    u8 fc0[0x20];
    s32 fe0;
    s32 fe4;
    s32 fe8;
    s32 fec[5];
    s32 f100;
    s32 f104;
    s32 f108;
    s32 f10c[6];
    s32 f124;
    s32 f128;
    s32 f12c;
    u8 f130;
    u8 pad_131[3];
    ds_ptr lists[5];
    s32 counts[5];
    ds_ptr list2;
    s32 count2;} Obj;

/* Fill one 0x18-byte element (sprite source, cell x/y, four extra halfwords, a
 * byte rectangle) and register it with func_02054c80 under id 0x59e. */
static inline void elem_init(Elem *e, ds_ptr obj, s16 x, s16 y, s16 f8, s16 fa, s16 fc, s16 fe, Quad q) {
    ds_ptr mark;
    ds_ptr out_va;
    ds_ptr pair_va;
    Out *out;
    ShortPair *pair;
    s32 packed;

    mark = ds_stack_mark();
    out_va = ds_stack_alloc(sizeof(Out));
    pair_va = ds_stack_alloc(sizeof(ShortPair));
    out = DS_PTR(Out, out_va);
    pair = DS_PTR(ShortPair, pair_va);

    e->obj = obj;
    e->x   = x;
    e->y   = y;
    e->f8  = f8;
    e->fa  = fa;
    e->fc  = fc;
    e->fe  = fe;
    e->q.a = q.a;
    e->q.b = q.b;
    e->q.c = q.c;
    e->q.d = q.d;
    e->f14 = 0;
    out->a = e->f8;
    out->b = e->fa;
    pair->a = e->x;
    pair->b = e->y;
    packed = (s32)((u32)e->f8 | ((u32)e->fa << 8) | ((u32)e->fc << 16) | ((u32)e->fe << 24));
    func_02054c80(out_va, e->obj, 0x59e, 0x10d, 1, 0x10, 0, 0, pair_va, packed);
    ds_stack_restore(mark);
}

enum {
    REG_BG0CNT_ADDR = 0x04000008, /* NDS engine A BG0 control register */
    FA4_NONE        = 0xfa,              /* entry value that skips the setup call */
};

/* Third entry of the function table data_020ff320 (after func_0208341c and
 * func_020833ec). Initialises the object in steps:
 *   1. graphics: func_02053ee8/func_02053f44 on DS_GLOBAL(s32, data_02101b98), BG0 priority 1,
 *      sprite sources at 0x48/0x50/0x58 registered with func_02054c80, the 0x70
 *      block bound to the 0x58 source, and the 0x60/0x68 blocks set up;
 *   2. allocates the 0x80-byte buffer at 0xa0 and sets its flag bits 10-11 to 1;
 *   3. copies a 6-byte row of DS_ADDR(data_02104de2) (row picked by func_0207fcc0);
 *   4. builds five id lists (ranges from DS_ADDR(data_020f0204)/DS_ADDR(data_020f01fc)) and one
 *      0x28-entry list (DS_ADDR(data_020f6ba8)), keeping ids that pass the callee checks;
 *   5. applies the copied row entries, allocates five elements, then clears
 *      counters and the 8-byte array at 0x28. */
void func_02080274(ds_ptr self_va) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    ds_ptr mark;
    ds_ptr out1_va;
    ds_ptr pair1_va;
    ds_ptr out2_va;
    ds_ptr pair2_va;
    Out *out1;
    ShortPair *pair1;
    Quad q1;
    Out *out2;
    ShortPair *pair2;
    Quad q2;
    ds_ptr p;
    s32 i;
    s32 j;
    u8 *row;
    s32 k;
    s32 packed;
    u16 bg0cnt;

    func_02053ee8(DS_ADDR(data_02101b98), 0, 1);
    func_02053f44(DS_ADDR(data_02101b98), 0x1100);
    bg0cnt = DS_MMIO_R16(REG_BG0CNT_ADDR);
    DS_MMIO_W16(REG_BG0CNT_ADDR, (u16)((bg0cnt & ~3u) | 1u));
    mark = ds_stack_mark();
    out1_va = ds_stack_alloc(sizeof(Out));
    pair1_va = ds_stack_alloc(sizeof(ShortPair));
    out1 = DS_PTR(Out, out1_va);
    pair1 = DS_PTR(ShortPair, pair1_va);
    DS_UNUSED(out1);
    func_020534f4(ds_host_to_va(&self->spr48), 1, 3, DS_PTR(u16, DS_ADDR(data_020f0174))[1]);
    pair1->a = 0;
    pair1->b = 0;
    q1.a    = 0;
    q1.b    = 0;
    q1.c    = 0x20;
    q1.d    = 0x18;
    packed = (s32)((u32)q1.a | ((u32)q1.b << 8) | ((u32)q1.c << 16) | ((u32)q1.d << 24));
    func_02054c80(out1_va, ds_host_to_va(&self->spr48), 0x59d, 0x100, 1, 0x10, 0, 0xf0, pair1_va, packed);

    out2_va = ds_stack_alloc(sizeof(Out));
    pair2_va = ds_stack_alloc(sizeof(ShortPair));
    out2 = DS_PTR(Out, out2_va);
    pair2 = DS_PTR(ShortPair, pair2_va);
    DS_UNUSED(out2);
    func_020534f4(ds_host_to_va(&self->spr50), 1, 2, DS_PTR(u16, DS_ADDR(data_020f0174))[2]);
    pair2->a = 0;
    pair2->b = 0;
    q2.a    = 0;
    q2.b    = 0;
    q2.c    = 0x20;
    q2.d    = 0x18;
    packed = (s32)((u32)q2.a | ((u32)q2.b << 8) | ((u32)q2.c << 16) | ((u32)q2.d << 24));
    func_02054c80(out2_va, ds_host_to_va(&self->spr50), 0x59e, 0x101, 1, 0x10, 0, 0, pair2_va, packed);

    func_020534f4(ds_host_to_va(&self->spr58), 1, 1, DS_PTR(u16, DS_ADDR(data_020f0174))[0]);
    func_0205365c(ds_host_to_va(&self->spr58), 0);
    func_02065600(ds_host_to_va(&self->f70), 4);
    func_02065658(ds_host_to_va(&self->f70), ds_host_to_va(&self->spr58));
    func_0206574c(ds_host_to_va(&self->f70), 0, 0);
    func_0206653c(0, 3, 7, 7, 7, 7, 0);
    func_02067be4(ds_host_to_va(&self->f60), 1, 0, 0x20, 0, 0x80, 0x38);
    func_02067be4(ds_host_to_va(&self->f68), 1, 1, 0x20, 0xa8, 0x80, 0xc0);
    func_02067c68(ds_host_to_va(&self->f60));
    func_02067c68(ds_host_to_va(&self->f68));
    func_020540b4(DS_ADDR(data_02101b98), 0x3e3e, 0x3f);

    p = func_0205e80c(0x80, 0, 4);
    if (p != 0u) {
        p = func_0201abbc(p, 1);
    }
    self->fa0 = p;
    clearDataAndInstructionCache(p, DS_PTR(u16, DS_ADDR(data_020f0174))[3]);
    DS_PTR(Sub, self->fa0)->flags = (DS_PTR(Sub, self->fa0)->flags & ~0xc00u) | 0x400u;

    row          = DS_PTR(u8, DS_ADDR(data_02104de2) + (u32)func_0207fcc0() * 6u);
    self->fa4[0] = row[0];
    self->fa4[1] = row[1];
    self->fa4[2] = row[2];
    self->fa4[3] = row[3];
    self->fa4[4] = row[4];
    self->fa4[5] = row[5];

    j = 0;
    for (i = 0; i < 5; i++) {
        self->lists[i] = func_0205e818((u32)DS_PTR(u8, DS_ADDR(data_020f01fc))[i] - (u32)DS_PTR(u8, DS_ADDR(data_020f0204))[i] + 1u, 3, 4);
        func_0205e624(self->lists[i], 0, (u32)DS_PTR(u8, DS_ADDR(data_020f01fc))[i] - (u32)DS_PTR(u8, DS_ADDR(data_020f0204))[i] + 1u);
        self->counts[i] = 0;
        for (; j <= DS_PTR(u8, DS_ADDR(data_020f01fc))[i]; j++) {
            if (DS_PTR(u8, func_0208dad8((u32)j))[0x18] != 0 && func_020865dc((s32)DS_ADDR(data_02104d90), j) != 0) {
                DS_PTR(u8, self->lists[i])[self->counts[i]++] = (u8)j;
            }
        }
    }

    k           = 0;
    self->list2 = func_0205e818(0x28, 3, 4);
    func_0205e624(self->list2, 0, 0x28);
    self->count2 = 0;
    for (; k <= 0x28; k++) {
        if (DS_PTR(Entry24, DS_ADDR(data_020f6ba8))[k].enabled != 0 && func_02086630((s32)DS_ADDR(data_02104d90), k) != 0) {
            DS_PTR(u8, self->list2)[self->count2++] = (u8)k;
        }
    }
    ds_stack_restore(mark);

    self->fe4  = 0;
    self->fe0  = 0;
    self->f130 = 1;
    for (i = 0; i < 5; i++) {
        self->fec[i] = -1;
    }
    if (self->fa4[0] != FA4_NONE) {
        func_02082b88(self_va, 0, func_020832d0((s32)self_va, 0, self->fa4[0]));
    }
    if (self->fa4[1] != FA4_NONE) {
        func_02082b88(self_va, 2, func_020832d0((s32)self_va, 2, self->fa4[1]));
    }
    if (self->fa4[2] != FA4_NONE) {
        func_02082b88(self_va, 1, func_020832d0((s32)self_va, 1, self->fa4[2]));
    }
    if (self->fa4[3] != FA4_NONE) {
        func_02082b88(self_va, 3, func_020832d0((s32)self_va, 3, self->fa4[3]));
    }
    if (self->fa4[4] != FA4_NONE) {
        func_02082b88(self_va, 4, func_020832d0((s32)self_va, 4, self->fa4[4]));
    }
    self->f100 = -1;
    self->fe8  = 0;
    func_02082ef0(self_va, func_02083358(self_va, self->fa4[5]));
    for (i = 0; i < 6; i++) {
        func_02081de4(self_va, i, 0);
    }

    for (i = 0; i < 5; i++) {
        ds_ptr e_va;
        Elem *e;

        e_va = func_0205e80c(sizeof(Elem), 3, 4);
        e = DS_PTR(Elem, e_va);
        if (i < 2) {
            if (e_va != 0u) {
                Quad q;
                q.a = (u8)(DS_PTR(ShortPair, DS_ADDR(data_020ff2c0))[i].a * 8);
                q.b = (u8)(DS_PTR(ShortPair, DS_ADDR(data_020ff2c0))[i].b * 8 - 4);
                q.c = 0x20;
                q.d = 0x18;
                elem_init(e, ds_host_to_va(&self->spr58), DS_PTR(ShortPair, DS_ADDR(data_020ff2c0))[i].a, DS_PTR(ShortPair, DS_ADDR(data_020ff2c0))[i].b, (s16)(i * 8), 0x1e, 4, 2, q);
            }
            self->elems[i] = e_va;
        } else {
            if (e_va != 0u) {
                Quad q;
                q.a = (u8)(DS_PTR(ShortPair, DS_ADDR(data_020ff2c0))[i].a * 8 - 4);
                q.b = (u8)(DS_PTR(ShortPair, DS_ADDR(data_020ff2c0))[i].b * 8 - 4);
                q.c = 0x28;
                q.d = 0x28;
                elem_init(e, ds_host_to_va(&self->spr50), DS_PTR(ShortPair, DS_ADDR(data_020ff2c0))[i].a, DS_PTR(ShortPair, DS_ADDR(data_020ff2c0))[i].b, (s16)((i - 2) * 8), 0x20, 4, 4, q);
            }
            self->elems[i] = e_va;
        }
    }

    for (i = 0; i < 6; i++) {
        self->f10c[i] = 0;
    }
    func_0205e624(ds_host_to_va(&self->fc0), 0, 0x20);
    self->f124 = 0;
    self->f128 = -1;
    self->f12c = 0;
    self->f108 = 6;
    func_02081d00(self_va, 0);
    func_020831b0(self_va);
    {
        u8 k;
        for (k = 0; k < 8; k++) {
            self->f28[k] = 0;
        }
    }
}
