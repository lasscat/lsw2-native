/* Converted from lsw2-cpp (func_02057330) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Key {
    u32 a, b, c;} Key;
typedef struct Item {
    u8 pad_0[4];
    Key key;
    u8 pad_10[0xc];
    u8 kind;
    u8 pad_1d;
    u8 val;
    u8 pad_1f[0xe];
    u8 tag;} Item;
typedef struct Node {
    ds_ptr item;
    ds_ptr next;} Node;
typedef struct Owner {
    u8 pad[0x804];
    ds_ptr sel;} Owner;
typedef struct Globals {
    u8 pad_0[4];
    ds_ptr list;
    u8 pad_8[0x60];
    ds_ptr p68;
    u8 pad_6c[0xe0];
    ds_ptr owners[4];} Globals;
typedef struct Tbl {
    u8 pad[0x430c];
    Key keys[4];
    u8 tags[4];} Tbl;

static inline int pair_eq(const Key *x, const Key *y) {
    return x->a == y->a && x->b == y->b;
}

static inline int key_eq(const Key *x, const Key *y) {
    int r = 0;
    if (pair_eq(x, y)) {
        if (x->c == y->c) {
            r = 1;
        }
    }
    return r;
}

static inline int is_current(u8 i) {
    const Key *k = DS_PTR(const Key, DS_ADDR(data_02104d90) + (u32) i * 12u + 0x430cu);
    if (DS_FIELD_R(u8, DS_ADDR(data_02104d90), 0x433cu + (u32) i) == 0xffu) {
        if (key_eq(DS_PTR(const Key, DS_ADDR(data_020ff9b4)), k)) {
            return 1;
        }
    }
    return 0;
}

void func_02057330(void) {
    u8 i;

    for (i = 0; i < 4; i++) {
        ds_ptr owner = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c) + (u32) i * 4u, 0x4cu);
        u8 tag;
        u32 pa, pb, pc;
        ds_ptr tp;
        ds_ptr n;

        if (owner == 0u) {
            continue;
        }
        if (DS_FIELD_R(u8, game_camera_get(), 0x4au) == 0u) {
            continue;
        }
        if (DS_FIELD_R(u8, game_camera_get(), 0x25cu) != 0u) {
            continue;
        }
        tp  = DS_ADDR(data_02104d90) + (u32) i + 0x433cu;
        tag = DS_FIELD_R(u8, tp, 0u);
        if (tag == 0xffu) {
            if (is_current(i)) {
                continue;
            }
        }
        n = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x4u);
        if (n != 0u) {
            ds_ptr tab  = DS_ADDR(data_02104d90) + (u32) i * 12u;
            ds_ptr p30c = tab + 0x30cu;
            ds_ptr p310 = tab + 0x310u;
            ds_ptr p314 = tab + 0x314u;
            pa = DS_FIELD_R(u32, p30c, 0x4000u);
            pb = DS_FIELD_R(u32, p310, 0x4000u);
            pc = DS_FIELD_R(u32, p314, 0x4000u);
            do {
                ds_ptr it = DS_FIELD_R(ds_ptr, n, 0u);
                u8 kind = DS_FIELD_R(u8, it, 0x1cu);
                if (((s32) kind >= 1) && ((s32) kind <= 4) &&
                    (pa == DS_FIELD_R(u32, it, 4u)) &&
                    (pb == DS_FIELD_R(u32, it, 8u)) &&
                    (pc == DS_FIELD_R(u32, it, 0xcu)) &&
                    (tag == DS_FIELD_R(u8, it, 0x2du))) {
                    ds_ptr p68;
                    ds_ptr p38c;
                    ds_ptr p4;

                    DS_FIELD_W(ds_ptr, owner, 0x804u, it);
                    func_0200e738(owner, it);
                    p68  = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68u);
                    p38c = DS_FIELD_R(ds_ptr, p68, 0x38cu);
                    p4   = DS_FIELD_R(ds_ptr, p38c, 4u);
                    func_020675d8(p4 + 0x28u, (s32) DS_FIELD_R(u8, it, 0x1eu));
                    break;
                }
                n = DS_FIELD_R(ds_ptr, n, 4u);
            } while (n != 0u);
        }
    }
}
