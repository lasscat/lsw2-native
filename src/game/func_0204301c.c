/* Converted from lsw2-cpp (func_0204301c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    s32 z;} ZVec;

typedef struct {
    u16 v;} Ang;

typedef struct {
    s32 a;
    s32 b;} Res;

enum {
    NZ_INIT = -0x8000
};
enum {
    RES_B_MIN = 0x2000
};

static inline void vec_add(Vec3 *o, const Vec3 *a, const Vec3 *b) {
    s32 z = a->z + b->z;
    s32 y = a->y + b->y;
    s32 x = a->x + b->x;
    o->x  = x;
    o->y  = y;
    o->z  = z;
}

s32 func_0204301c(ds_ptr pos, u16 ang, s32 z, ...) {
    ZVec nz;
    ds_ptr mark;
    ds_ptr base;
    ds_ptr ang_va, nz_va, res_va, zero1_va, t4_va;
    ds_ptr zero2_va, t1_va, t2_va, t3_va;
    ds_ptr ctx_va, obj_va;
    s32 result;

    /* Every local below is passed to a callee as a DS address (ARM sp slots).
     * One scratch block reproduces those slots at the same relative offsets. */
    mark = ds_stack_mark();
    base = ds_stack_alloc(96u);
    ang_va   = (ds_ptr) ((u32) base + 0u);  /* sp-4  */
    nz_va    = (ds_ptr) ((u32) base + 8u);  /* sp+4  */
    res_va   = (ds_ptr) ((u32) base + 12u); /* sp+8  */
    zero1_va = (ds_ptr) ((u32) base + 20u); /* sp+16 */
    t4_va    = (ds_ptr) ((u32) base + 32u); /* sp+28 */
    zero2_va = (ds_ptr) ((u32) base + 44u); /* sp+40 */
    t1_va    = (ds_ptr) ((u32) base + 56u); /* sp+52 */
    t2_va    = (ds_ptr) ((u32) base + 68u); /* sp+64 */
    t3_va    = (ds_ptr) ((u32) base + 80u); /* sp+76 */

    nz.z = NZ_INIT;
    DS_FIELD_W(s32, nz_va, 0, nz.z);
    DS_FIELD_W(s32, zero1_va, 0, 0);
    DS_FIELD_W(s32, zero1_va, 4, 0);
    DS_FIELD_W(s32, zero1_va, 8, 0);
    DS_FIELD_W(s32, zero2_va, 0, 0);
    DS_FIELD_W(s32, zero2_va, 4, 0);
    DS_FIELD_W(s32, zero2_va, 8, 0);

    func_02042cdc(t1_va, zero2_va, z);

    /* ARM spills ang at sp-4, reloads it as a word and passes it by value. */
    DS_FIELD_W(u16, ang_va, 0, ang);
    func_02028fb0(t2_va, t1_va,
                  (u16) DS_FIELD_R(u32, ang_va, 0));

    ctx_va = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68);
    vec_add(DS_PTR(Vec3, t3_va), DS_PTR(Vec3, pos), DS_PTR(Vec3, t2_va));
    obj_va = DS_FIELD_R(ds_ptr, ctx_va, 0x384);

    func_0200d6d0(t4_va, zero1_va, DS_FIELD_R(s32, nz_va, 0));

    DS_FIELD_W(s32, res_va, 0, 0);
    func_01ff97c4(res_va, obj_va, t3_va, t4_va, 0);

    result = (DS_FIELD_R(s32, res_va, 4) >= RES_B_MIN);
    ds_stack_restore(mark);
    return result;
}
