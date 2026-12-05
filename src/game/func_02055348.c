/* Converted from lsw2-cpp (func_02055348) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* grid is 16 x 16 cells, coordinates wrap */
enum {
    GRID_CELL_MASK = 0xf
};

typedef struct Node {
    u32 value;
    ds_ptr next;} Node;

typedef struct Grid {
    u8 pad[0x24];
    ds_ptr cells[16][16];} Grid;

/* Collects the distinct values stored in grid cells covering the given x/y ranges into out[] (up to cap entries); returns the
 * count. */
u32 func_02055348(ds_ptr grid_va, ds_ptr x_min_va, ds_ptr x_max_va, ds_ptr y_min_va, ds_ptr y_max_va, ds_ptr out_va, u32 cap) {
    Grid *grid = (grid_va != 0u) ? DS_PTR(Grid, grid_va) : NULL;
    s32 *x_min = (x_min_va != 0u) ? DS_PTR(s32, x_min_va) : NULL;
    s32 *x_max = (x_max_va != 0u) ? DS_PTR(s32, x_max_va) : NULL;
    s32 *y_min = (y_min_va != 0u) ? DS_PTR(s32, y_min_va) : NULL;
    s32 *y_max = (y_max_va != 0u) ? DS_PTR(s32, y_max_va) : NULL;
    u32 *out = (out_va != 0u) ? DS_PTR(u32, out_va) : NULL;
    u32 widx  = 0;
    u32 count = 0;
    s32 y;
    s32 x;
    for (y = *y_min; y <= *y_max; y++) {
        for (x = *x_min; x <= *x_max; x++) {
            Node *n = DS_PTR(Node, grid->cells[x & GRID_CELL_MASK][y & GRID_CELL_MASK]);
            for (; n != NULL; n = DS_PTR(Node, n->next)) {
                if (count < cap) {
                    u32 found = 0;
                    u32 i;
                    u32 v = n->value;
                    for (i = 0; i < count; i++) {
                        u32 cur = out[i];
                        if (cur == v) {
                            found = 1;
                            break;
                        }
                    }
                    if (!found) {
                        out[widx] = v;
                        count++;
                        widx++;
                    }
                } else {
                    return count;
                }
            }
        }
    }
    return count;
}
