/* Converted from lsw2-cpp (func_0202ff38) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} Ang;

/* FAKE: one stack aggregate of halfword wrappers keeps the original per-step
   copies in the frame (technique of func_020a019c). */
typedef struct {
    Ang s3;
    Ang r3;
    Ang b3;
    Ang s2;
    Ang r2;
    Ang b2;
    Ang r1;
    Ang b1;
    Ang d3;
    Ang d2;
    Ang d1;
    Ang s1;} Loc;

typedef struct Ent Ent;
typedef void (*ActFn)(Ent *, s32, s32, s32, s32);
typedef struct {
    ds_ptr slot[9];
    ActFn action;} VTable;
typedef struct Ent {
    ds_ptr vt;} Ent;

/*INL*/
void func_0202ff38(ds_ptr arg0) {
    void *ent;
    Loc l;

    if (func_0202fb90(arg0, 1) != 0) {
        /*A*/
        Ent *e = *(Ent *volatile *) (arg0 + 4); // FAKE: volatile read blocks hoisting this load above the branch
        e->vt->action(e, 0x31, 0, 1, 0);
        /*A*/
    } else {
        /*S*/
        l.d1.v = 0x8000;
        l.b1.v = 0x8000; // FAKE: constant stored to the argument copy, not copied from d1
        l.s1.v = DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, arg0, 4), 0xCA) + 0x8000;
        l.r1 = l.s1;
        DS_FIELD_W(u16, arg0, 0x1A, l.r1.v);
        /*S*/
        /*C*/
        if (func_02062ae4(100) < 0x32) {
        /*C*/
            l.d2.v = 0x71C;
            l.b2 = l.d2;
            l.s2.v = DS_FIELD_R(u16, arg0, 0x1A) + l.b2.v;
            l.r2 = l.s2;
            DS_FIELD_W(u16, arg0, 0x1A, l.r2.v);
        } else {
            l.d3.v = 0x71C;
            l.b3 = l.d3;
            l.s3.v = DS_FIELD_R(u16, arg0, 0x1A) - l.b3.v;
            l.r3 = l.s3;
            DS_FIELD_W(u16, arg0, 0x1A, l.r3.v);
        }
    }
    DS_FIELD_R(u8, arg0, 0x1E) |= 2;
    ent = DS_FIELD_R(ds_ptr, arg0, 4);
    if (DS_FIELD_R(u16, ent, 0xC) == 1) {
        DS_FIELD_R(u16, ent, 0x1A8) |= 0x10;
    }
}
