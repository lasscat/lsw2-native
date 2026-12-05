/* Converted from lsw2-cpp (func_02027124) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    s32 v;} WordArg;

typedef struct {
    u8 pad0[0x14];
    Vec3 pos;
    s32 radius;} Node;

typedef struct {
    u8 pad[0x20];
    ds_ptr cur;} Iter;

typedef struct {
    s32 node;
    s32 dist;} SearchResult;

enum {
    LIFT_Y         = 0x1000,      /* probe points are raised by 1.0 (fixed point 20.12) */
    MIN_CLEARANCE  = 0x2000,
    MAX_CANDIDATES = 8,
};

/* Walks up to 8 nearby candidates around pos (raised by LIFT_Y) and returns the first one that is
 * within its radius or has a clear line of sight (distance >= MIN_CLEARANCE); 0 if none. */
u32 func_02027124(ds_ptr obj_va, ds_ptr pos_va) {
    s32 *obj = (obj_va != 0u) ? DS_PTR(s32, obj_va) : NULL;
    Vec3 *pos = (pos_va != 0u) ? DS_PTR(Vec3, pos_va) : NULL;
    ds_ptr res;
    ds_ptr d;
    ds_ptr it;
    ds_ptr p;
    ds_ptr mark;
    WordArg r;
    s32 i;
    ds_ptr n;

    if (*obj == 0) {
        *obj = DS_FIELD_R(s32, DS_ADDR(data_0210930c), 0x3c);
    }
    mark = ds_stack_mark();
    res = ds_stack_alloc(8);   /* SearchResult, ARM sp+0x8 */
    d = ds_stack_alloc(12);    /* Vec3, ARM sp+0x10 */
    it = ds_stack_alloc(0x24); /* Iter, ARM sp+0x1c */
    p = ds_stack_alloc(12);    /* Vec3, ARM sp+0x40 */

    DS_FIELD_W(s32, p, 0, pos->x);
    DS_FIELD_W(s32, p, 4, pos->y + LIFT_Y);
    DS_FIELD_W(s32, p, 8, pos->z);
    func_02074c9c(it);
    func_02074cd0(it, *obj, p);
    for (i = 0; i < MAX_CANDIDATES; i++) {
        n = DS_FIELD_R(ds_ptr, it, 0x20);
        if (n == 0) {
            break;
        }
        r.v = DS_FIELD_R(s32, n, 0x20);
        if (func_0200aef8(p, n + 0x14, r.v) != 0) {
            ds_stack_restore(mark);
            return n;
        }
        DS_FIELD_W(s32, d, 0, DS_FIELD_R(s32, n, 0x14));
        DS_FIELD_W(s32, d, 4, DS_FIELD_R(s32, n, 0x18) + LIFT_Y);
        DS_FIELD_W(s32, d, 8, DS_FIELD_R(s32, n, 0x1c));
        func_0204f9bc(res,
                      DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x384),
                      p, d, 0);
        if (DS_FIELD_R(s32, res, 4) >= MIN_CLEARANCE) {
            ds_stack_restore(mark);
            return n;
        }
        func_02074d1c(it);
    }
    ds_stack_restore(mark);
    return 0;
}
