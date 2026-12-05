/* Converted from lsw2-cpp (func_020bc190) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Exact ARM32 layouts; fields are accessed only through DS_FIELD_R/W. */
typedef struct Node {
    ds_ptr owner;   /* +0x00 */
    ds_ptr next;    /* +0x04 */
    ds_ptr prev;    /* +0x08 */
} Node;

typedef struct Res {
    ds_ptr vtable;  /* +0x00 */
    s32 pad[2];     /* +0x04 */
    s32 refs;       /* +0x0c */
    s32 users;      /* +0x10 */
    u8 flag;        /* +0x14 */
} Res;

typedef struct Ent {
    u8 pad0[0x48];
    s32 cleared;    /* +0x48 */
    u8 pad1[0x04];
    ds_ptr res;     /* +0x50 */
    u8 pad2[0x3c];
    ds_ptr next;    /* +0x90 */
    ds_ptr prev;    /* +0x94 */
} Ent;

typedef struct Obj {
    u8 pad0[0x48];
    s32 res48;      /* +0x48 */
    s32 res4c[6];   /* +0x4c */
    ds_ptr res64;   /* +0x64 */
    u8 pad2[0x30c];
    s32 count;      /* +0x374 */
    ds_ptr head;    /* +0x378 */
    ds_ptr sentinel;/* +0x37c */
    ds_ptr free;    /* +0x380 */
} Obj;

typedef struct Glob {
    u8 pad[0x4f8];
    s32 count;      /* +0x4f8 */
    ds_ptr head;    /* +0x4fc */
    ds_ptr sentinel;/* +0x500 */
    ds_ptr free;    /* +0x504 */
} Glob;

enum {
    HANDLE_SLOTS = 6
};

/* Inline the exact tail of the node-drain loop: unlink m from o's list and
 * push it onto o's free chain, decrementing the count (ARM 0x1ac..0x1f0). */
static inline void node_release(ds_ptr o, ds_ptr m) {
    if (DS_FIELD_R(ds_ptr, m, 0x8) != 0) {
        DS_FIELD_W(ds_ptr, DS_FIELD_R(ds_ptr, m, 0x8), 0x4, DS_FIELD_R(ds_ptr, m, 0x4));
    }
    if (DS_FIELD_R(ds_ptr, m, 0x4) != 0) {
        DS_FIELD_W(ds_ptr, DS_FIELD_R(ds_ptr, m, 0x4), 0x8, DS_FIELD_R(ds_ptr, m, 0x8));
    }
    if (m == DS_FIELD_R(ds_ptr, o, 0x378)) {
        DS_FIELD_W(ds_ptr, o, 0x378, DS_FIELD_R(ds_ptr, m, 0x4));
    }
    DS_FIELD_W(ds_ptr, m, 0x4, DS_FIELD_R(ds_ptr, o, 0x380));
    DS_FIELD_W(ds_ptr, o, 0x380, m);
    DS_FIELD_W(s32, o, 0x374, DS_FIELD_R(s32, o, 0x374) - 1);
}

ds_ptr func_020bc190(ds_ptr self_va) {
    ds_ptr self = self_va;
    ds_ptr g;
    ds_ptr n;
    ds_ptr m;
    ds_ptr e;
    ds_ptr r;
    ds_ptr r64;
    ds_ptr ph;
    ds_ptr pf;
    ds_ptr pc;
    s32 i;

    /* 1. Release handle at +0x48, then the leading non-zero +0x4c handles. */
    if (DS_FIELD_R(s32, self, 0x48) != 0) {
        func_0205e84c(DS_FIELD_R(s32, self, 0x48));
        DS_FIELD_W(s32, self, 0x48, 0);
    }
    i = 0;
    do {
        s32 handle = DS_FIELD_R(s32, self + (u32)i * 4u, 0x4c);
        if (handle == 0) {
            break;
        }
        func_0205e84c(handle);
        DS_FIELD_W(s32, self + (u32)i * 4u, 0x4c, 0);
        i++;
    } while (i < HANDLE_SLOTS);

    /* 2. Unlink the node owned by self from the global list at data_0210e1ec. */
    g = DS_ADDR(data_0210e1ec);
    n = DS_FIELD_R(s32, g, 0x4f8) != 0 ? DS_FIELD_R(ds_ptr, g, 0x4fc)
                                      : DS_FIELD_R(ds_ptr, g, 0x500);
    while (n != DS_FIELD_R(ds_ptr, g, 0x500)) {
        if (DS_FIELD_R(ds_ptr, n, 0x0) == self) {
            ds_ptr prev = DS_FIELD_R(ds_ptr, n, 0x8);
            ds_ptr next = DS_FIELD_R(ds_ptr, n, 0x4);
            if (prev != 0) {
                DS_FIELD_W(ds_ptr, prev, 0x4, next);
            }
            if (next != 0) {
                DS_FIELD_W(ds_ptr, next, 0x8, prev);
            }
            if (n == DS_FIELD_R(ds_ptr, g, 0x4fc)) {
                DS_FIELD_W(ds_ptr, g, 0x4fc, next);
            }
            DS_FIELD_W(ds_ptr, n, 0x4, DS_FIELD_R(ds_ptr, g, 0x504));
            DS_FIELD_W(ds_ptr, g, 0x504, n);
            DS_FIELD_W(s32, g, 0x4f8, DS_FIELD_R(s32, g, 0x4f8) - 1);
            break;
        }
        n = DS_FIELD_R(ds_ptr, n, 0x4);
    }

    /* 3. Drain self's own node list. */
    if (DS_FIELD_R(s32, self, 0x374) != 0) {
        ph = DS_ADDR(data_02111790);
        pf = DS_ADDR(data_02111798);
        pc = DS_ADDR(data_0211178c);
        do {
            m = DS_FIELD_R(s32, self, 0x374) != 0 ? DS_FIELD_R(ds_ptr, self, 0x378)
                                                  : DS_FIELD_R(ds_ptr, self, 0x37c);
            e = DS_FIELD_R(ds_ptr, m, 0x0);
            DS_FIELD_W(s32, e, 0x48, 0);
            r = DS_FIELD_R(ds_ptr, e, 0x50);
            DS_FIELD_W(s32, r, 0xc, DS_FIELD_R(s32, r, 0xc) - 1);
            if (DS_FIELD_R(s32, r, 0xc) == 0 && DS_FIELD_R(u8, r, 0x14) == 0) {
                /* ldr r1,[r0] ; ldr r1,[r1,#8] -> vtable slot 0x08. */
                DS_VCALL(r, 0x08u, void (*)(ds_ptr), r);
            }
            if (DS_FIELD_R(s32, r, 0xc) == 0 && DS_FIELD_R(s32, r, 0x10) == 0) {
                func_020c099c(r);
            }
            /* The owner is reloaded from m after the ref calls (ARM 0x158). */
            e = DS_FIELD_R(ds_ptr, m, 0x0);
            if (DS_FIELD_R(ds_ptr, e, 0x94) != 0) {
                DS_FIELD_W(ds_ptr, DS_FIELD_R(ds_ptr, e, 0x94), 0x90, DS_FIELD_R(ds_ptr, e, 0x90));
            }
            if (DS_FIELD_R(ds_ptr, e, 0x90) != 0) {
                DS_FIELD_W(ds_ptr, DS_FIELD_R(ds_ptr, e, 0x90), 0x94, DS_FIELD_R(ds_ptr, e, 0x94));
            }
            if (e == DS_FIELD_R(ds_ptr, ph, 0x0)) {
                DS_FIELD_W(ds_ptr, ph, 0x0, DS_FIELD_R(ds_ptr, e, 0x90));
            }
            DS_FIELD_W(ds_ptr, e, 0x90, DS_FIELD_R(ds_ptr, pf, 0x0));
            DS_FIELD_W(ds_ptr, pf, 0x0, e);
            DS_FIELD_W(s32, pc, 0x0, DS_FIELD_R(s32, pc, 0x0) - 1);
            node_release(self, m);
        } while (DS_FIELD_R(s32, self, 0x374) != 0);
    }

    /* 4. Drop one user on the Res at +0x64, freeing it when unused. */
    r64 = DS_FIELD_R(ds_ptr, self, 0x64);
    if (r64 != 0) {
        DS_FIELD_W(s32, r64, 0x10, DS_FIELD_R(s32, r64, 0x10) - 1);
        if (DS_FIELD_R(s32, r64, 0xc) == 0 && DS_FIELD_R(s32, r64, 0x10) == 0) {
            func_020c099c(r64);
        }
    }
    return self;
}
