/* Converted from lsw2-cpp (func_020a6bb4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s16 x, y, z;} Pt16;

typedef struct {
    s32 x, y, z;} Vec3;

void func_020a6bb4(ds_ptr self, ds_ptr list, ds_ptr o1_va, ds_ptr o2_va, ds_ptr o3_va, u8 idx1, u8 idx2) {
    Vec3 *o1 = (o1_va != 0u) ? DS_PTR(Vec3, o1_va) : NULL;
    Vec3 *o2 = (o2_va != 0u) ? DS_PTR(Vec3, o2_va) : NULL;
    Vec3 *o3 = (o3_va != 0u) ? DS_PTR(Vec3, o3_va) : NULL;
    ds_ptr p1;
    ds_ptr p2;
    Vec3 t;
    Vec3 u;
    Vec3 w;
    Vec3 *pt;
    Vec3 *pu;
    s32 a, b, c;
    s32 u0, u1, u2;
    s32 w0, w1, w2;

    p1 = func_02067b48(list, idx1);
    p2 = func_02067b48(list, idx2);

    c   = DS_PTR(Pt16, p1)->z << 12;
    b   = DS_PTR(Pt16, p1)->y << 12;
    a   = DS_PTR(Pt16, p1)->x << 12;
    t.x = a;
    t.y = b;
    t.z = c;
    pt  = &t;
    if (o1 != pt) {
        o1->x = pt->x;
        o1->y = pt->y;
        o1->z = pt->z;
    }

    u2  = DS_PTR(Pt16, p2)->z << 12;
    u1  = DS_PTR(Pt16, p2)->y << 12;
    u0  = DS_PTR(Pt16, p2)->x << 12;
    u.x = u0;
    u.y = u1;
    u.z = u2;
    pu  = &u;
    if (o2 != pu) {
        o2->x = pu->x;
        o2->y = pu->y;
        o2->z = pu->z;
    }

    w2  = o2->z - o1->z;
    w1  = o2->y - o1->y;
    w0  = o2->x - o1->x;
    w.x = w0;
    w.y = w1;
    w.z = w2;
    if (o3 != &w) {
        o3->x = w0;
        o3->y = w1;
        o3->z = w2;
    }
}
