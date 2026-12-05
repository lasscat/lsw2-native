/* Converted from lsw2-cpp (func_020192d8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    ds_ptr vptr;
    s32 p0;
    s32 p1;
    s32 p2;
    s32 f10;
    s32 a0;
    s32 a1;
    s32 a2;
    s32 sum;
    u8 f24[4];
    s32 b0;
    s32 b1;
    s32 b2;} Obj;

typedef struct {
    s32 f0;
    s32 x;
    s32 y;
    s32 z;
    s32 f10;
    u8 pad[4];
    u8 f18[1];} Src;

typedef struct {
    s32 min[3];
    s32 max[3];} Box;

typedef struct {
    s32 a;
    s32 b;} Res;

typedef struct {
    u8 pad[0x384];
    s32 v;} Inner;
typedef struct {
    u8 pad[0x68];
    ds_ptr in;} Glob;

static inline void vec_sub(Vec3 *out, const Vec3 *a, const Vec3 *b) {
    s32 z  = a->z - b->z;
    s32 y  = a->y - b->y;
    s32 x  = a->x - b->x;
    out->x = x;
    out->y = y;
    out->z = z;
}

enum {
    OBJ_KIND_BOX = 5,
    MIN_OVERLAP  = 0x2000,
    ACTION_RESET = 2
};

/* Builds a bounding box around the owner's (src) position offset by arg1,
 * queries the collision/world check with it, and fires action 2 when below
 * 0x2000. Scratch DS addresses replace host stack addresses; all seven game
 * calls and the baseline control flow are kept. */
void func_020192d8(ds_ptr arg0, ds_ptr arg1) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr tmp_va = ds_stack_alloc(12u);
    ds_ptr d_va = ds_stack_alloc(12u);
    ds_ptr o_va = ds_stack_alloc(0x34u);
    ds_ptr box_va = ds_stack_alloc(24u);
    ds_ptr r_va = ds_stack_alloc(8u);
    ds_ptr s;
    ds_ptr in;
    Vec3 *tmp;
    Vec3 *d;
    Vec3 *c;
    Vec3 *spos;
    s32 *p;
    s32 *box_words;

    func_02010af0(arg0);
    s = DS_FIELD_R(ds_ptr, arg0, 0x20u);

    tmp = DS_PTR(Vec3, tmp_va);
    d = DS_PTR(Vec3, d_va);
    spos = DS_PTR(Vec3, s + 0x4u);
    func_0200d6d0((s32)tmp_va, (s32)arg1, DS_FIELD_R(s32, s, 0x08u));
    vec_sub(d, spos, tmp);

    DS_FIELD_W(ds_ptr, o_va, 0x00u, DS_ADDR(data_020fcd18));
    c = DS_PTR(Vec3, o_va + 0x4u);
    vec_sub(c, spos, d);

    DS_FIELD_W(s32, o_va, 0x10u, 0);
    DS_FIELD_W(s32, o_va, 0x14u, 0);
    DS_FIELD_W(s32, o_va, 0x18u, 0);
    DS_FIELD_W(s32, o_va, 0x1cu, 0);
    DS_FIELD_W(s32, o_va, 0x20u, 0);
    func_0200af88(o_va + 0x24u, -1);

    DS_FIELD_W(ds_ptr, o_va, 0x00u, DS_ADDR(data_020fe438));
    DS_FIELD_W(u8, o_va, 0x26u, 0u);
    DS_FIELD_W(s32, o_va, 0x28u, 0);
    DS_FIELD_W(s32, o_va, 0x2cu, 0);
    DS_FIELD_W(s32, o_va, 0x30u, 0);
    DS_FIELD_W(u8, o_va, 0x25u, (u8)OBJ_KIND_BOX);
    func_0204c594(o_va, s + 0x14u);

    box_words = DS_PTR(s32, box_va);
    p = box_words;
    do {
        *p++ = 0;
    } while (p < box_words + 6);
    func_0204c6e8(box_va, o_va);

    in = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68u);
    func_01ff9188(r_va, DS_FIELD_R(ds_ptr, in, 0x384u), box_va, d_va);
    if (DS_FIELD_R(s32, r_va, 0x04u) < MIN_OVERLAP) {
        func_02018f68(arg0, ACTION_RESET);
    }
    ds_stack_restore(mark);
}
