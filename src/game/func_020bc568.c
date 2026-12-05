/* Converted from lsw2-cpp (func_020bc568) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    CB_COUNT = 6,
    FX_HALF  = 0x800,
    FX_ONE   = 0x1000
};

/* Rounded 20.12 fixed-point multiply (signed 64-bit product + 0x800 >> 12). */
static inline s32 fx_mul(s32 a, s32 b) {
    s64 t = (s64) a * b;
    t = (t + FX_HALF) >> 12;
    return (s32) t;
}

/* Only write position components when they actually change, then set dirty. */
static inline void set_pos(ds_ptr p, s32 x, s32 y, s32 z) {
    if (DS_FIELD_R(s32, p, 0x24) != x ||
        DS_FIELD_R(s32, p, 0x28) != y ||
        DS_FIELD_R(s32, p, 0x2c) != z) {
        DS_FIELD_W(s32, p, 0x24, x);
        DS_FIELD_W(s32, p, 0x28, y);
        DS_FIELD_W(s32, p, 0x2c, z);
        DS_FIELD_W(u8, p, 0x45, 1);
    }
}

/* Drop one reference on o; call RefObj::release (vtable byte slot 0x08) when
 * refs reaches 0 with hold clear, and free via func_020c099c when refs and
 * weak are both 0. */
static inline void obj_release(ds_ptr o) {
    DS_FIELD_W(s32, o, 0xc, DS_FIELD_R(s32, o, 0xc) - 1);
    if (DS_FIELD_R(s32, o, 0xc) == 0 && DS_FIELD_R(u8, o, 0x14) == 0) {
        DS_VCALL(o, 0x08u, void (*)(ds_ptr), o);
    }
    if (DS_FIELD_R(s32, o, 0xc) == 0 && DS_FIELD_R(s32, o, 0x10) == 0) {
        func_020c099c(o);
    }
}

/* Unlink p from the global particle pool (head data_02111790, free data_02111798). */
static inline void pool_unlink(ds_ptr p) {
    ds_ptr next = DS_FIELD_R(ds_ptr, p, 0x94);
    ds_ptr back = DS_FIELD_R(ds_ptr, p, 0x90);
    ds_ptr head_va = DS_ADDR(data_02111790);
    ds_ptr free_va = DS_ADDR(data_02111798);

    if (next != 0) {
        DS_FIELD_W(ds_ptr, next, 0x90, back);
    }
    if (back != 0) {
        DS_FIELD_W(ds_ptr, back, 0x94, next);
    }
    if (p == DS_FIELD_R(ds_ptr, head_va, 0)) {
        DS_FIELD_W(ds_ptr, head_va, 0, back);
    }
    DS_FIELD_W(ds_ptr, p, 0x90, DS_FIELD_R(ds_ptr, free_va, 0));
    DS_FIELD_W(ds_ptr, free_va, 0, p);
}

/* Unlink emitter node n (layout: [0] particle, [4] next, [8] prev). */
static inline void node_unlink(ds_ptr e, ds_ptr n) {
    ds_ptr prev = DS_FIELD_R(ds_ptr, n, 8);
    ds_ptr next = DS_FIELD_R(ds_ptr, n, 4);
    if (prev != 0) {
        DS_FIELD_W(ds_ptr, prev, 4, next);
    }
    if (next != 0) {
        DS_FIELD_W(ds_ptr, next, 8, prev);
    }
    if (n == DS_FIELD_R(ds_ptr, e, 0x378)) {
        DS_FIELD_W(ds_ptr, e, 0x378, next);
    }
    DS_FIELD_W(ds_ptr, n, 4, DS_FIELD_R(ds_ptr, e, 0x380));
    DS_FIELD_W(ds_ptr, e, 0x380, n);
    DS_FIELD_W(s32, e, 0x374, DS_FIELD_R(s32, e, 0x374) - 1);
}

/* Advances all active particles on an emitter by one 20.12 fixed-point step.
 * 1. Runs up to CB_COUNT leading non-null filter callbacks (func_020bdfcc) on
 *    the emitter's list at +0x68.
 * 2. Walks the emitter's node list: accumulates dt into each particle's
 *    lifetime (+0x70) and recycles expired particles (deferring removal of the
 *    head node until after the loop). Active particles start an async divide
 *    (+0x70 / +0x74), add velocity (unscaled + step counter update when
 *    dt == FX_ONE, else scaled by dt) to pos (+0x24), and store the rounded
 *    division result in +0x78.
 * 3. Recycles the deferred head node if it expired during the pass. */
void func_020bc568(ds_ptr self_va, s32 dt) {
    s32 i;
    s32 deferred = 0;
    ds_ptr tail;
    ds_ptr n;
    ds_ptr p;
    s32 f70;
    s32 f74;

    for (i = 0; i < CB_COUNT; i++) {
        ds_ptr cb = DS_FIELD_R(ds_ptr, self_va, 0x4c + (u32) i * 4u);
        if (cb == 0) {
            break;
        }
        func_020bdfcc(cb, self_va + 0x68u, dt);
    }

    tail = DS_FIELD_R(ds_ptr, self_va, 0x37c);
    n = (DS_FIELD_R(s32, self_va, 0x374) != 0)
            ? DS_FIELD_R(ds_ptr, self_va, 0x378) : tail;

    while (n != tail) {
        p = DS_FIELD_R(ds_ptr, n, 0);
        f70 = DS_FIELD_R(s32, p, 0x70) + dt;
        DS_FIELD_W(s32, p, 0x70, f70);
        f74 = DS_FIELD_R(s32, p, 0x74);
        if (f70 >= f74) {
            ds_ptr first = (DS_FIELD_R(s32, self_va, 0x374) != 0)
                               ? DS_FIELD_R(ds_ptr, self_va, 0x378) : tail;
            if (n == first) {
                deferred = 1;
            } else {
                ds_ptr prev = DS_FIELD_R(ds_ptr, n, 8);
                ds_ptr m = DS_FIELD_R(ds_ptr, prev, 4);
                p = DS_FIELD_R(ds_ptr, m, 0);
                DS_FIELD_W(ds_ptr, p, 0x48, 0);
                obj_release(DS_FIELD_R(ds_ptr, p, 0x50));
                pool_unlink(p);
                DS_FIELD_W(s32, DS_ADDR(data_0211178c), 0,
                           DS_FIELD_R(s32, DS_ADDR(data_0211178c), 0) - 1);
                node_unlink(self_va, m);
                n = prev;
            }
        } else {
            FX_DivAsync(f70, f74);
            if (dt == FX_ONE) {
                set_pos(p,
                        DS_FIELD_R(s32, p, 0x24) + DS_FIELD_R(s32, p, 0x54),
                        DS_FIELD_R(s32, p, 0x28) + DS_FIELD_R(s32, p, 0x58),
                        DS_FIELD_R(s32, p, 0x2c) + DS_FIELD_R(s32, p, 0x5c));
                if (DS_FIELD_R(u8, self_va, 0x395) != 0) {
                    u8 counter = (u8) (DS_FIELD_R(u8, p, 0x8e) - 1u);
                    DS_FIELD_W(u8, p, 0x8e, counter);
                    if (counter == 0xff) {
                        u16 frame = (u16) (DS_FIELD_R(u16, p, 0x8c) + 1u);
                        u16 limit = DS_FIELD_R(u16, self_va + 0x300u, 0x90);
                        DS_FIELD_W(u16, p, 0x8c, frame);
                        if (frame >= limit) {
                            DS_FIELD_W(u16, p, 0x8c,
                                       DS_FIELD_R(u8, self_va, 0x396) != 0
                                           ? 0 : (u16) (limit - 1u));
                        }
                        DS_FIELD_W(u8, p, 0x8e, DS_FIELD_R(u8, self_va, 0x394));
                        DS_FIELD_W(u8, p, 0x8f, 1);
                    }
                }
            } else {
                set_pos(p,
                        DS_FIELD_R(s32, p, 0x24) + fx_mul(DS_FIELD_R(s32, p, 0x54), dt),
                        DS_FIELD_R(s32, p, 0x28) + fx_mul(DS_FIELD_R(s32, p, 0x58), dt),
                        DS_FIELD_R(s32, p, 0x2c) + fx_mul(DS_FIELD_R(s32, p, 0x5c), dt));
            }
            DS_FIELD_W(s32, p, 0x78, func_020c930c());
        }
        n = DS_FIELD_R(ds_ptr, n, 4);
        tail = DS_FIELD_R(ds_ptr, self_va, 0x37c);
    }

    if (deferred != 0) {
        ds_ptr m = (DS_FIELD_R(s32, self_va, 0x374) != 0)
                       ? DS_FIELD_R(ds_ptr, self_va, 0x378) : tail;
        p = DS_FIELD_R(ds_ptr, m, 0);
        DS_FIELD_W(ds_ptr, p, 0x48, 0);
        obj_release(DS_FIELD_R(ds_ptr, p, 0x50));
        pool_unlink(p);
        DS_FIELD_W(s32, DS_ADDR(data_021111ec), 0x5a0,
                   DS_FIELD_R(s32, DS_ADDR(data_021111ec), 0x5a0) - 1);
        node_unlink(self_va, m);
    }
}
