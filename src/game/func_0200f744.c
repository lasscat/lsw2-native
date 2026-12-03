/* Converted from lsw2-cpp (func_0200f744) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

class Vec3 {
public:
    s32 x;
    s32 y;
    s32 z;

    Vec3() {}
    Vec3(s32 vx, s32 vy, s32 vz) :
        x(vx),
        y(vy),
        z(vz) {}
    Vec3 operator+(const Vec3 &o) const {
        return Vec3(x + o.x, y + o.y, z + o.z);
    }
};

typedef struct Obj {
    ds_ptr vtable;
    u8 pad4[4];
    u32 flags;
    u8 padC[3];
    u8 fF;
    u8 pad10[0x50];
    Vec3 f60;
    u8 pad6C[0xC];
    Vec3 f78;
    u8 pad84[0x2C];
    Vec3 fB0;
    u8 padBC[0x15];
    u8 fD1;} Obj;

typedef struct Node {
    ds_ptr obj;
    ds_ptr next;} Node;

typedef struct {
    ds_ptr head;
    ds_ptr first;
    u8 pad8[0x30];} List;

typedef struct {
    u8 pad0[0x68];
    ds_ptr f68;
    u8 pad6C[0x924 - 0x6C];
    u8 f924;} Game;

typedef struct {
    u8 pad[0xFC];
    s32 fc;} Glb;

typedef struct {
    s32 v;} Fx;

static inline Fx fx(s32 v) {
    Fx r;
    r.v = v;
    return r;
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline s32 vec_ne(const Vec3 *a, const Vec3 *b) {
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        return 1;
    }
    return 0;
}

static inline Vec3 vec_add(const Vec3 *a, const Vec3 *b) {
    return Vec3(a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline u32 obj_live(const ds_ptr o) {
    return o->flags & 0x100000;
}

enum {
    FX32_ONE = 0x1000, /* 1.0 in 20.12 fixed point */
};

static inline List *cur_list(void) {
    return DS_ADDR(data_021019f4)[DS_GLOBAL(s32, data_027e02a4)];
}

static inline void *sub4(void) {
    u8 *p = func_020aaea8();
    return p != (u8 *) 0 ? p + 4 : p;
}

/*
 * Pass 1 (list): objects with flag 0x2 call slot 0x14 then slot 0x04 when fF is 1,
 * else set fF to 1; other objects call slot 0x0c unless a 0x240002 flag is set.
 * Pass 2 (DS_ADDR(data_021019f4)[DS_GLOBAL(s32, data_027e02a4)], flag 0x100000 set, no 0x240002 flag): flag 0x4
 * goes to func_02092b74, otherwise f60 is copied to f78, f78 is added to fB0 and fD1
 * is set when fB0 changes. Pass 3 (list): slot 0x10 when a 0x101000 flag is set and
 * (flags & 3) == 1. The tail runs only when DS_GLOBAL(s32, data_027e02a4) is 0.
 */
void func_0200f744(ds_ptr list_va) {
    List *list = (list_va != 0u) ? DS_PTR(List, list_va) : NULL;
    Node *node;
    Node *next;
    ds_ptr obj;

    node = list->first;
    while (node != (Node *) 0) {
        obj = node->obj;
        if ((obj->flags & 2) == 2) {
            next = node->next;
            if (obj->fF == 1) {
                DS_VCALL(obj, 0x14u, void (*)(ds_ptr), obj);
                if (obj != (ds_ptr) 0) {
                    DS_VCALL(obj, 0x04u, void (*)(ds_ptr), obj);
                }
            } else {
                obj->fF = 1;
            }
            node = next;
        } else {
            if ((obj->flags & 0x240002) == 0) {
                DS_VCALL(obj, 0x0cu, void (*)(ds_ptr, s32), obj, data_020ff9a0);
            }
            node = node->next;
        }
    }

    if (DS_GLOBAL(s32, data_027e02a4) == 0 && list == DS_ADDR(data_021019f4)[DS_GLOBAL(s32, data_027e02a4)]) {
        if ((DS_GLOBAL(s32, data_027e02a8) & 3) == 0) {
            func_01ff8874();
        }
        if (DS_GLOBAL(Game, data_0210930c).f924 != 0) {
            func_0208fbd8(DS_GLOBAL(Game, data_0210930c).f68);
        }
    }

    node = cur_list()->first;
    for (; node != (Node *) 0; node = node->next) {
        obj = node->obj;
        if (obj_live(obj) && !(obj->flags & 0x240002)) {
            if ((obj->flags & 4) == 4) {
                func_02092b74(DS_ADDR(data_0210930c), obj);
            } else {
                vec_set(&obj->f78, &obj->f60);
                const Vec3 *cur = &obj->fB0;
                Vec3 pos(cur->x + obj->f78.x, cur->y + obj->f78.y, cur->z + obj->f78.z);
                if (vec_ne(&obj->fB0, &pos)) {
                    vec_set(&obj->fB0, &pos);
                    obj->fD1 = 1;
                }
            }
        }
    }

    for (node = list->first; node != (Node *) 0; node = node->next) {
        obj = node->obj;
        if ((obj->flags & 0x101000) && (obj->flags & 3) == 1) {
            DS_VCALL(obj, 0x10u, void (*)(ds_ptr), obj);
        }
    }

    if (DS_GLOBAL(s32, data_027e02a4) != 0) {
        return;
    }
    func_02090d48(DS_ADDR(data_0210930c));
    func_0200fb9c(list);
    if ((DS_GLOBAL(s32, data_027e02a8) & 3) == 0) {
        func_020184dc(DS_ADDR(data_02101ae4));
        func_020bbaf8(0, fx(FX32_ONE));
        func_020c0f98(sub4(), 0);
    }
    MTX_Identity33_(DS_ADDR(data_027e0cd0));
    DS_GLOBAL(Glb, NNS_G3dGlb).fc &= ~0xA4;
    func_020c42dc(DS_ADDR(data_020ff9b4));
    Vec3 scale(FX32_ONE, FX32_ONE, FX32_ONE);
    func_020c4304(&scale);
    func_020c4234();
    func_020c0fb8(sub4());
}
