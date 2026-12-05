/* Converted from lsw2-cpp (func_0201d1e0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Virtual method of the object class whose vtable is data_020fd220
 * (func_0201cf70 installs that vtable and clears +0x1bc and +0x1c4).
 *
 * Follows a tracked object: the primary one at +0x1c4, else the fallback
 * at +0x1bc. When the tracked object passes the flag/type checks, its
 * position (or the position of its anchor at +0x30, unless its kind is
 * TRACK_KIND_DIRECT) is copied into this object's position and into the
 * position of the child object at +0x1c8 (created on demand by
 * func_0201d14c); each copy only happens when the vectors differ and then
 * sets that node's dirty byte. The child's byte at +0x39c is set to 1 while
 * tracking and to 0 otherwise. The fallback path also clears bit 0 of the
 * flags word at +8. Every path ends by calling func_02010384 with the same
 * arguments (arg1 is read back from the variadic register save area).
 */

typedef struct {
    s32 v;} UnkVal;

typedef struct {
    s32 x, y, z;} Vec3;

typedef struct {
    Vec3 pos;
    u8 pad0c[0x15];
    u8 dirty;
    u8 pad22[2];} Node;

typedef struct {
    u8 pad00[4];
    Vec3 pos;} Anchor;

typedef struct {
    u8 pad000[0xc];
    u16 type;
    u8 pad00e[0x22];
    ds_ptr anchor;
    u8 pad034[0x7c];
    Node node;
    u8 pad0d4[0xc0];
    u32 flags;
    u8 pad198[0x7a];
    u16 kind;} Obj;

typedef struct {
    u8 pad000[0x24];
    Node node;
    u8 pad048[0x354];
    u8 active;} Child;

typedef struct {
    u8 pad000[8];
    u32 flags;
    u8 pad00c[0xa4];
    Node node;
    u8 pad0d4[0xe8];
    ds_ptr alt;
    u8 pad1c0[4];
    ds_ptr target;
    ds_ptr child;} Self;

enum {
    TRACK_FLAGS_MASK  = 0x1400700,
    TRACK_TYPE        = 4,
    TRACK_KIND_DIRECT = 0x1a,
    FLAG_BIT0         = 1,
};

static inline int vec_ne(const Vec3 *a, const Vec3 *b) {
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        return 1;
    }
    return 0;
}

static inline void self_set_pos(Self *self, const Vec3 *v) {
    if (vec_ne(&self->node.pos, v)) {
        if (&self->node.pos != v) {
            self->node.pos.x = v->x;
            self->node.pos.y = v->y;
            self->node.pos.z = v->z;
        }
        self->node.dirty = 1;
    }
}

static inline void child_set_pos(Child *child, const Vec3 *v) {
    if (vec_ne(&child->node.pos, v)) {
        if (&child->node.pos != v) {
            child->node.pos.x = v->x;
            child->node.pos.y = v->y;
            child->node.pos.z = v->z;
        }
        child->node.dirty = 1;
    }
}

static inline s32 anchor_valid(ds_ptr a) {
    s32 r;
    if (a != 0u) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

void func_0201d1e0(ds_ptr self_va, s32 arg1, ...) {
    Self *self = (self_va != 0u) ? DS_PTR(Self, self_va) : NULL;
    ds_ptr target_va;
    ds_ptr alt_va;
    ds_ptr child_va;
    ds_ptr anchor_va;
    Obj *target;
    Obj *alt;
    Child *child;
    Anchor *anchor;

    target_va = self->target;
    if (target_va != 0u) {
        target = DS_PTR(Obj, target_va);
        if (target->flags & TRACK_FLAGS_MASK) {
            if (target->type == TRACK_TYPE) {
                if (target->kind == TRACK_KIND_DIRECT) {
                    self_set_pos(self, &target->node.pos);
                    func_0201d14c(self_va);
                    child_va = self->child;
                    child = DS_PTR(Child, child_va);
                    child_set_pos(child, &target->node.pos);
                    child->active = 1;
                } else {
                    anchor_va = target->anchor;
                    if (anchor_valid(anchor_va)) {
                        anchor = DS_PTR(Anchor, anchor_va);
                        self_set_pos(self, &anchor->pos);
                        func_0201d14c(self_va);
                        child_va = self->child;
                        child = DS_PTR(Child, child_va);
                        child_set_pos(child, &anchor->pos);
                    } else {
                        self_set_pos(self, &target->node.pos);
                        func_0201d14c(self_va);
                        child_va = self->child;
                        child = DS_PTR(Child, child_va);
                        child_set_pos(child, &target->node.pos);
                    }
                    func_0201d14c(self_va);
                    child_va = self->child;
                    child = DS_PTR(Child, child_va);
                    child->active = 1;
                }
            } else {
                self_set_pos(self, &target->node.pos);
                child_va = self->child;
                if (child_va != 0u) {
                    child = DS_PTR(Child, child_va);
                    child->active = 0;
                }
            }
        } else {
            child_va = self->child;
            if (child_va != 0u) {
                child = DS_PTR(Child, child_va);
                child->active = 0;
            }
        }
    } else {
        alt_va = self->alt;
        if (alt_va != 0u) {
            alt = DS_PTR(Obj, alt_va);
            if ((alt->flags & TRACK_FLAGS_MASK) && alt->type == TRACK_TYPE) {
                if (alt->kind == TRACK_KIND_DIRECT) {
                    self_set_pos(self, &alt->node.pos);
                    func_0201d14c(self_va);
                    child_va = self->child;
                    child = DS_PTR(Child, child_va);
                    child_set_pos(child, &alt->node.pos);
                } else {
                    anchor_va = alt->anchor;
                    if (anchor_valid(anchor_va)) {
                        anchor = DS_PTR(Anchor, anchor_va);
                        self_set_pos(self, &anchor->pos);
                        func_0201d14c(self_va);
                        child_va = self->child;
                        child = DS_PTR(Child, child_va);
                        child_set_pos(child, &anchor->pos);
                    } else {
                        self_set_pos(self, &alt->node.pos);
                        func_0201d14c(self_va);
                        child_va = self->child;
                        child = DS_PTR(Child, child_va);
                        child_set_pos(child, &alt->node.pos);
                    }
                }
                child_va = self->child;
                if (child_va != 0u) {
                    child = DS_PTR(Child, child_va);
                    child->active = 1;
                }
            } else {
                child_va = self->child;
                if (child_va != 0u) {
                    child = DS_PTR(Child, child_va);
                    child->active = 0;
                }
            }
        }
        self->flags &= ~FLAG_BIT0;
    }
    func_02010384(self_va, arg1);
}
