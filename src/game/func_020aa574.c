/* Converted from lsw2-cpp (func_020aa574) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Pt;   /* 20.12 fixed-point position */
typedef struct {
    s32 v;} Cost;

enum {
    OBJ_POINTS = 0x21C,   /* path point list handle (caller: Obj.points) */
    OBJ_WRAPS  = 0x241    /* nonzero: indices wrap around the point list */
};

/* Number of points in the path list. */
static inline u32 point_count(ds_ptr self) {
    return func_02067b54(DS_FIELD_R(ds_ptr, self, OBJ_POINTS));
}

static inline int cost_lt(const Cost *a, const Cost *b) {
    return a->v < b->v;
}
static inline void cost_set(Cost *d, const Cost *s) {
    d->v = s->v;
}

/* Refresh the path point index pair (x, y) (called by func_020a542c with
 * near_idx/next_idx).
 * Fetch the reference position (func_020aa794), then cost the current pair,
 * the pair advanced by one and the pair moved back by one with func_020a9dd4
 * (positions from func_020a9d78). A shifted pair is only tried when both
 * indices stay inside the list or the list wraps; out-of-range indices wrap
 * to 0 / count - 1. The pair with the lowest cost is written to
 * *out_x / *out_y (ties keep the earlier pair). */
void func_020aa574(ds_ptr self, u8 x, u8 y, ds_ptr out_x_va, ds_ptr out_y_va) {
    u8 *out_x = (out_x_va != 0u) ? DS_PTR(u8, out_x_va) : NULL;
    u8 *out_y = (out_y_va != 0u) ? DS_PTR(u8, out_y_va) : NULL;
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr ref_pos_va = ds_stack_alloc(sizeof(Pt));
    ds_ptr x_pos_va = ds_stack_alloc(sizeof(Pt));
    ds_ptr y_pos_va = ds_stack_alloc(sizeof(Pt));
    ds_ptr best_cost_va = ds_stack_alloc(sizeof(Cost));
    ds_ptr next_cost_va = ds_stack_alloc(sizeof(Cost));
    ds_ptr prev_cost_va = ds_stack_alloc(sizeof(Cost));
    Pt *ref_pos = DS_PTR(Pt, ref_pos_va);
    Cost *best_cost = DS_PTR(Cost, best_cost_va);
    Cost *next_cost = DS_PTR(Cost, next_cost_va);
    Cost *prev_cost = DS_PTR(Cost, prev_cost_va);
    u32 next;
    u8 nx, ny;
    s16 px, py;

    ref_pos->x = 0;
    ref_pos->y = 0;
    ref_pos->z = 0;
    func_020aa794(self, ref_pos_va);
    func_020a9d78(x_pos_va, self, x);
    func_020a9d78(y_pos_va, self, y);
    func_020a9dd4(best_cost_va, (s32)self, ref_pos_va, x_pos_va, y_pos_va);
    *out_x = x;
    *out_y = y;
    next   = (u32)x + 1u;
    if ((next < point_count(self) && (u32)y + 1u < point_count(self)) || DS_FIELD_R(u8, self, OBJ_WRAPS) != 0) {
        ds_ptr nx_pos_va = ds_stack_alloc(sizeof(Pt));
        ds_ptr ny_pos_va = ds_stack_alloc(sizeof(Pt));
        nx = (u8)next;
        ny = (u8)(y + 1u);
        if (nx >= point_count(self)) {
            nx = 0;
        }
        if (ny >= point_count(self)) {
            ny = 0;
        }
        func_020a9d78(nx_pos_va, self, nx);
        func_020a9d78(ny_pos_va, self, ny);
        func_020a9dd4(next_cost_va, (s32)self, ref_pos_va, nx_pos_va, ny_pos_va);
        if (cost_lt(next_cost, best_cost)) {
            cost_set(best_cost, next_cost);
            *out_x = nx;
            *out_y = ny;
        }
    }
    if ((x != 0 && y != 0) || DS_FIELD_R(u8, self, OBJ_WRAPS) != 0) {
        ds_ptr px_pos_va = ds_stack_alloc(sizeof(Pt));
        ds_ptr py_pos_va = ds_stack_alloc(sizeof(Pt));
        px = (s16)(x - 1);
        py = (s16)(y - 1);
        if (px < 0) {
            px = (s16)(point_count(self) - 1u);
        }
        if (py < 0) {
            py = (s16)(point_count(self) - 1u);
        }
        func_020a9d78(px_pos_va, self, (u8)px);
        func_020a9d78(py_pos_va, self, (u8)py);
        func_020a9dd4(prev_cost_va, (s32)self, ref_pos_va, px_pos_va, py_pos_va);
        if (cost_lt(prev_cost, best_cost)) {
            cost_set(best_cost, prev_cost);
            *out_x = (u8)px;
            *out_y = (u8)py;
        }
    }
    ds_stack_restore(sp_mark);
}
