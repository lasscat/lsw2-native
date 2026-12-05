/* Converted from lsw2-cpp (func_02095bd0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    u16 v;} Ang;

enum {
    GRID_STEP = 0x4000
};      /* 4.0 in 20.12 fixed point: spacing between grid points */
enum {
    CIRCLE_POINTS = 12
};
enum {
    CIRCLE_ANGLE_STEP = 0x1555
}; /* 0x10000 / 12: one twelfth of a turn */
enum {
    MTX33_SIZE = 0x24
};       /* 3 x 3 s32 matrix */

/* o = a + b; a and b are read as s32[3], last component first (callers pass
 * DS addresses of the vectors). */
static inline void vec_add(ds_ptr o, ds_ptr a, ds_ptr b) {
    s32 *pa = DS_PTR(s32, a);
    s32 *pb = DS_PTR(s32, b);
    s32 *po = DS_PTR(s32, o);
    s32 x, y, z;
    // FAKE: backward pointer walk over the vectors as s32[3]; the inliner
    // makes a temp for &r that LICM hoists after &mtx: gives the late
    // add r6,sp,#0x1c and the ldmib r6 / ldr ip,[r6] reads.
    pa += 2;
    pb += 2;
    z    = *pa-- + *pb--;
    y    = *pa-- + *pb--;
    x    = *pa + *pb;
    po[0] = x;
    po[1] = y;
    po[2] = z;
}

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

static inline Ang ang_add(const Ang *a, Ang b) {
    Ang r;
    r.v = a->v + b.v;
    return r;
}

static inline void ang_inc(Ang *a, Ang b) {
    a->v = ang_add(a, b).v;
}

/* t holds s16 (sin, cos) pairs indexed by angle >> 4 (ldrsh). */
static inline void rot_matrix_t(ds_ptr m, ds_ptr t, Ang a) {
    const s16 *tv = DS_PTR(s16, t);
    func_020c8244(m, tv[(a.v >> 4) * 2], tv[(a.v >> 4) * 2 + 1]);
}

static inline void grid_fill(ds_ptr self, ds_ptr a2, s32 n, s32 minX, s32 y, s32 maxZ) {
    s32 i;
    s32 j;
    ds_ptr mark = ds_stack_mark();
    ds_ptr p = ds_stack_alloc(sizeof(Vec3));
    s32 a2_4 = (s32)DS_FIELD_R(u8, a2, 4);
    for (i = 0; i < n; i++) {
        DS_FIELD_W(s32, p, 0, minX);
        DS_FIELD_W(s32, p, 4, y);
        DS_FIELD_W(s32, p, 8, maxZ - i * GRID_STEP);
        for (j = 0; j < n; j++) {
            func_020949b8(self, p, a2_4, 0);
            DS_FIELD_W(s32, p, 0, DS_FIELD_R(s32, p, 0) + GRID_STEP);
        }
    }
    ds_stack_restore(mark);
}

/* int (not s32) position params: with them the minX/y/maxZ spill slots come out in the target order */
static inline void grid_border(ds_ptr self, ds_ptr a2, s32 n, int minX, int y, int maxZ) {
    s32 i;
    s32 j;
    ds_ptr mark = ds_stack_mark();
    ds_ptr p = ds_stack_alloc(sizeof(Vec3));
    s32 a2_4 = (s32)DS_FIELD_R(u8, a2, 4);
    for (i = 0; i < n; i++) {
        DS_FIELD_W(s32, p, 0, minX);
        DS_FIELD_W(s32, p, 4, y);
        DS_FIELD_W(s32, p, 8, maxZ - i * GRID_STEP);
        for (j = 0; j < n; j++) {
            if (j == 0 || j == n - 1 || i == 0 || i == n - 1) {
                func_020949b8(self, p, a2_4, 0);
            }
            DS_FIELD_W(s32, p, 0, DS_FIELD_R(s32, p, 0) + GRID_STEP);
        }
    }
    ds_stack_restore(mark);
}

static inline void ang_step(Ang *a, const Ang *s) {
    ang_inc(a, *s);
}

static inline void circle(ds_ptr self, ds_ptr pos, ds_ptr a2, s32 count) {
    ds_ptr tab = DS_ADDR(data_020f88c4);
    s32 i;
    Ang step;
    Ang ang;
    ds_ptr mark;
    ds_ptr r;
    ds_ptr p;
    ds_ptr mtx;
    ds_ptr radius;

    mark   = ds_stack_mark();
    r      = ds_stack_alloc(sizeof(Vec3));
    p      = ds_stack_alloc(sizeof(Vec3));
    mtx    = ds_stack_alloc(MTX33_SIZE);
    radius = ds_stack_alloc(sizeof(Vec3));

    DS_FIELD_W(s32, radius, 0, 0);
    DS_FIELD_W(s32, radius, 4, 0);
    DS_FIELD_W(s32, radius, 8, count << 12);
    ang.v = 0;
    for (i = 0; i < CIRCLE_POINTS; i++) {
        step.v = CIRCLE_ANGLE_STEP;
        rot_matrix_t(mtx, tab, ang);
        func_01ffa958(r, mtx, radius);
        vec_add(p, r, pos);
        func_020949b8(self, p, DS_FIELD_R(u8, a2, 4), 0);
        ang_step(&ang, &step);
    }
    ds_stack_restore(mark);
}

/* Calls func_020949b8(self, point, a2[4], 0) for each point of a pattern around pos.
  * a2[2] selects the pattern, a2[3] is its size:
  *   1: n x n grid, GRID_STEP apart (n = size rounded up to even), from x = pos->x - off,
  *      z = pos->z + off with off = (n / 2) * GRID_STEP; columns go +x, rows go -z;
  *   2: only the outer ring of that grid;
  *   3: CIRCLE_POINTS points, (0, 0, size) rotated by func_020c8244 matrices, added to pos. */
void func_02095bd0(ds_ptr self, ds_ptr pos_va, ds_ptr a2_va) {
    ds_ptr pos = (pos_va != 0u) ? pos_va : 0u;
    ds_ptr a2 = (a2_va != 0u) ? a2_va : 0u;
    s32 n;
    s32 count;
    s32 off;
    int minX; /* the int/s32 mix here and in grid_border sets the spill-slot order */
    s32 y;
    int maxZ;
    s32 mode;

    count = DS_FIELD_R(u8, a2, 3);
    n     = count;
    if (count & 1) {
        n = count + 1;
    }
    off  = fx_mul((n >> 1) << 12, GRID_STEP);
    minX = DS_FIELD_R(s32, pos, 0);
    maxZ = DS_FIELD_R(s32, pos, 8);
    minX -= off;
    maxZ += off;
    y    = DS_FIELD_R(s32, pos, 4);
    mode = DS_FIELD_R(u8, a2, 2);

    if (mode == 1) {
        grid_fill(self, a2, n, minX, y, maxZ);
    } else if (mode == 2) {
        grid_border(self, a2, n, minX, y, maxZ);
    } else if (mode == 3) {
        circle(self, pos, a2, count);
    }
}
