/* Converted from lsw2-cpp (func_02041dbc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Fixed-point vector with a self-checking assignment.
struct Vec3 {
    s32 x, y, z;
    Vec3(s32 ax, s32 ay, s32 az) {
        x = ax;
        y = ay;
        z = az;
    }
    Vec3 &operator=(const Vec3 &o) {
        if (this != &o) {
            x = o.x;
            y = o.y;
            z = o.z;
        }
        return *this;
    }
};

struct Ctrl;

// Declaration-only parent class: slot 9 is the observed call.
typedef struct Parent {
    ds_ptr vtable;
    u8 pad4[4];
    u32 flags;
    u8 padc[0xa4];
    s32 px, py, pz;
    u8 padbc[0x690 - 0xbc];
    ds_ptr ctrl;} Parent;

typedef struct Ptr {
    ds_ptr p;} Ptr;

typedef struct Node {
    s32 f0;
    ds_ptr owner;
    ds_ptr parent;
    Vec3 pos;
    u32 pad18;
    Ptr arr[2];
    Vec3 vel;
    u8 pad30[8];

    void Init(Ctrl *o);} Node;

typedef struct Ctrl {
    ds_ptr vptr;
    ds_ptr parent;
    u32 f8;
    u8 c;
    u8 d;
    ds_ptr node;} Ctrl;

inline void Node::Init(Ctrl *o) {
    owner = o;
    pos.x = 0;
    pos.y = 0;
    pos.z = 0;
    func_020e46bc(arr, 2, 4, (void *) func_020402d0, (void *) func_02040078);
    vel.x = 0;
    vel.y = 0;
    vel.z = 0;
}

// Plain-name constructor (binary shows C++: two vptr stores, then the allocator veneer and an inlined node
// constructor). The vptr stores and the ctor/dtor callbacks of the 2-element Ptr array
// (__construct_array) are spelled with plain data_/func_ names so that no vtable or .ctor/.init is emitted.
ds_ptr func_02041dbc(ds_ptr self_va, ds_ptr parent) {
    Ctrl *self = (self_va != 0u) ? DS_PTR(Ctrl, self_va) : NULL;
    self->vptr   = DS_ADDR(data_020fdbc4);
    self->parent = parent;
    self->c      = 0;
    self->d      = 0;
    self->vptr   = DS_ADDR(data_020fe21c);
    Node *n      = (Node *) func_0205e824(0x38);
    if (n != 0) {
        n->Init(self);
        n->parent = n->owner->parent;
        n->parent->flags &= ~0x20;
        func_02004acc(n->parent);
        n->f0 = 0;
        Vec3 v(n->parent->px, n->parent->py + DS_GLOBAL(s32, data_020fe208), n->parent->pz);
        n->pos = v;
        DS_VCALL(n->parent, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), n->parent, 189, 1, 1, 0);
    }
    self->node         = n;
    self->parent->ctrl = self;
    return self;
}
