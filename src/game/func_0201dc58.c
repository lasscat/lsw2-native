/* Converted from lsw2-cpp (func_0201dc58) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} Fx;

typedef struct {
    Fx x;
    Fx y;
    Fx z;} V3;

typedef struct {
    s32 m[9];} Mtx33;

typedef struct {
    u16 v;} Ang;

typedef struct {
    s32 v;} WordArg;

typedef struct {
    s32 v;} UnkVal;

typedef struct Obj {
    u8 pad000[0x8];
    u32 flags;
    u8 pad00C[0xA4];
    V3 pos;
    u8 pad0BC[0xE];
    Ang heading;
    u8 pad0CC[0xF0];
    u8 mode;
    u8 pad1BD[0x57];
    u8 kind;
    u8 pad215[3];
    ds_ptr rotA;
    ds_ptr rotB;
    Ang yaw;
    Ang pitch;
    Ang pitchCur;} Obj;

typedef struct {
    u8 pad000[0x4C];
    ds_ptr slots[4];} Globals;

typedef struct {
    u16 mode;
    u16 pad;
    u32 result;
    u64 input;} CPRegs;

/* Halfword temporaries of one turn step (ang_turn), in stack order. */
typedef struct {
    Ang goal;
    Ang stepA;
    Ang snapA;
    Ang stepB;
    Ang retB;
    Ang sumB;
    Ang stepC;
    Ang snapC;
    Ang stepD;
    Ang retD;
    Ang sumD;} TurnTmp;

/* Halfword temporaries of one angle add/sub, in stack order. */
typedef struct {
    Ang sum;
    Ang ret;
    Ang arg;} OpTmp;

/* Stack aggregate of halfword wrappers: keeps the copies as real stores. */
typedef struct {
    Ang pitchGoal;
    TurnTmp pitchTurn;
    Ang clampSet;
    Ang clampLim;
    Ang clampCur;} PTmp;

typedef struct {
    TurnTmp yawTurn;
    OpTmp aim;
    OpTmp dec;
    OpTmp inc;
    Ang lostZero;
    Ang exitZero;
    Ang exitLim;
    Ang coneHi;
    Ang coneNegIn;
    Ang coneLo;
    Ang yawArg;} Tmp;

/* Named halfword values of the frame, in stack order. */
typedef struct {
    Ang lim2;
    Ang lim1;
    Ang pnew;
    Ang zero2;
    Ang zero1;
    Ang c000;
    Ang negv;
    Ang lo2;
    Ang lo1;
    Ang target;
    Ang step;
    Ang spare;} Work;

/* Named word values of the frame, in stack order. */
typedef struct {
    Fx d2y;
    Fx d2x;
    Fx d2z;
    Fx dx;
    Fx dz;
    WordArg range;
    s32 dist;
    Mtx33 rotX;
    Mtx33 rot;
    V3 d2;
    V3 d;} Words;

static inline void vec_sub(V3 *o, const V3 *a, const V3 *b) {
    s32 x, y;
    o->z.v = a->z.v - b->z.v;
    y = a->y.v - b->y.v;
    x = a->x.v - b->x.v;
    o->x.v = x;
    o->y.v = y;
}

void func_0201dc58(ds_ptr self_va, s32 arg1) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    Words v;
    Work w;
    Tmp l;
    PTmp p;
    Obj *best;
    ds_ptr best_va;
    u32 slot_va;
    u32 i;
    Obj *e;
    s32 minDist;
    s32 found;
    s32 inCone;
    u16 yawTo;
    u16 rel;
    u16 diff;
    s32 idx;
    s64 sq;
    u32 res;
    ds_ptr mark;
    ds_ptr dist_va;
    ds_ptr rot_va;
    ds_ptr rotX_va;
    s32 *dist;
    Mtx33 *rot;

    mark = ds_stack_mark();
    dist_va = ds_stack_alloc((u32) sizeof(s32));
    rot_va = ds_stack_alloc((u32) sizeof(Mtx33));
    rotX_va = ds_stack_alloc((u32) sizeof(Mtx33));
    dist = DS_PTR(s32, dist_va);
    rot = DS_PTR(Mtx33, rot_va);

    if (self->kind == 0x19) {
        func_020140f8(self_va);
        func_02016248(self_va);
        func_02016664(self_va);
        self->flags |= 2;
        ds_stack_restore(mark);
        return;
    }

    best = 0;
    best_va = 0;
    minDist = 0x3e8000;
    for (i = 0; i < 4; i++) {
        slot_va = DS_GLOBAL(Globals, data_0210930c).slots[i];
        e = DS_PTR(Obj, slot_va);
        if (slot_va != 0u && (e->flags & 0x803) == 1) {
            func_02007eb4(dist_va, self_va + 0xb0u, slot_va + 0xb0u);
            if (*dist < minDist) {
                best = e;
                best_va = slot_va;
            }
            if (*dist < minDist) {
                minDist = *dist;
            }
        }
    }

    found = 0;
    if (best != 0) {
        v.range.v = 0x23000;
        if (func_0200aef8(best_va + 0xb0u, self_va + 0xb0u, v.range.v) != 0) {
            found = 1;
        }
    }

    if (found) {
        vec_sub(&v.d, &best->pos, &self->pos);
        v.dz = v.d.z;
        v.dx = v.d.x;
        yawTo = func_020985d8(v.dx.v, v.dz.v);
        l.yawArg = self->yaw;
        rel = (u16)(self->heading.v + l.yawArg.v) - yawTo;
        w.lo1.v = 0x2aaa;
        l.coneLo = w.lo1;
        inCone = 1;
        if (rel >= l.coneLo.v) {
            w.lo2.v = 0x2aaa;
            l.coneNegIn = w.lo2;
            w.negv.v = -l.coneNegIn.v;
            l.coneHi = w.negv;
            if (rel <= l.coneHi.v) {
                inCone = 0;
            }
        }
        if (inCone) {
            self->mode = 2;
        } else if (self->mode == 2) {
            u16 lim = 0xc000;

            w.c000.v = lim;
            l.exitLim.v = lim;
            self->mode = rel > lim ? 1 : 0;
            w.zero1.v = 0;
            l.exitZero = w.zero1;
            self->pitch = l.exitZero;
        }
    } else if (self->mode == 2) {
        self->mode = 0;
        w.zero2.v = 0;
        l.lostZero = w.zero2;
        self->pitch = l.lostZero;
    }

    w.step.v = 0x222;
    switch (self->mode) {
    case 0:
        l.inc.arg = w.step;
        l.inc.sum.v = self->yaw.v + l.inc.arg.v;
        l.inc.ret = l.inc.sum;
        self->yaw = l.inc.ret;
        if ((s16)self->yaw.v > 0x4000) {
            self->mode = 1;
        }
        break;
    case 1:
        l.dec.arg = w.step;
        l.dec.sum.v = self->yaw.v - l.dec.arg.v;
        l.dec.ret = l.dec.sum;
        self->yaw = l.dec.ret;
        if ((s16)self->yaw.v < -0x4000) {
            self->mode = 0;
        }
        break;
    case 2:
        {
            s32 x, y, z;
            y = self->pos.y.v + 0xf000;
            z = best->pos.z.v - self->pos.z.v;
            y = best->pos.y.v - y;
            x = best->pos.x.v - self->pos.x.v;
            v.d2.y.v = y;
            v.d2.x.v = x;
            v.d2.z.v = z;
        }
        v.d2z = v.d2.z;
        v.d2x = v.d2.x;
        yawTo = func_020985d8(v.d2x.v, v.d2z.v);
        l.aim.arg = self->heading;
        l.aim.sum.v = yawTo - l.aim.arg.v;
        l.aim.ret = l.aim.sum;
        w.target = l.aim.ret;
        l.yawTurn.goal.v = w.target.v;
        diff = self->yaw.v - l.yawTurn.goal.v;
        if ((s16)diff < 0) {
            l.yawTurn.stepA.v = w.step.v;
            if ((s16)(u16)(diff + l.yawTurn.stepA.v) > 0) {
                l.yawTurn.snapA = l.yawTurn.goal;
                self->yaw = l.yawTurn.snapA;
            } else {
                l.yawTurn.stepB.v = w.step.v;
                l.yawTurn.sumB.v = self->yaw.v + l.yawTurn.stepB.v;
                l.yawTurn.retB = l.yawTurn.sumB;
                self->yaw = l.yawTurn.retB;
            }
        } else if ((s16)diff > 0) {
            l.yawTurn.stepC.v = w.step.v;
            if ((s16)(u16)(diff - l.yawTurn.stepC.v) < 0) {
                l.yawTurn.snapC = l.yawTurn.goal;
                self->yaw = l.yawTurn.snapC;
            } else {
                l.yawTurn.stepD.v = w.step.v;
                l.yawTurn.sumD.v = self->yaw.v - l.yawTurn.stepD.v;
                l.yawTurn.retD = l.yawTurn.sumD;
                self->yaw = l.yawTurn.retD;
            }
        }
        sq = (s64)v.d2.x.v * v.d2.x.v;
        sq += (s64)v.d2.z.v * v.d2.z.v;
        DS_MMIO_W16(0x040002B0u, 1);
        DS_MMIO_W64(0x040002B8u, (u64)(sq << 2));
        while (DS_MMIO_R16(0x040002B0u) & 0x8000) {
        }
        res = DS_MMIO_R32(0x040002B4u);
        v.d2y = v.d2.y;
        w.pnew.v = -(u16)func_020985d8(v.d2y.v, (s32)(res + 1) >> 1);
        self->pitch = w.pnew;
        p.clampCur = self->pitch;
        w.lim1.v = 0x2000;
        p.clampLim = w.lim1;
        if (p.clampCur.v > 0x2000) {
            w.lim2.v = 0x2000;
            p.clampSet = w.lim2;
            self->pitch = p.clampSet;
        }
        break;
    }

    p.pitchGoal = self->pitch;
    p.pitchTurn.goal.v = p.pitchGoal.v;
    diff = self->pitchCur.v - p.pitchTurn.goal.v;
    if ((s16)diff < 0) {
        p.pitchTurn.stepA.v = w.step.v;
        if ((s16)(u16)(diff + p.pitchTurn.stepA.v) > 0) {
            p.pitchTurn.snapA = p.pitchTurn.goal;
            self->pitchCur = p.pitchTurn.snapA;
        } else {
            p.pitchTurn.stepB.v = w.step.v;
            p.pitchTurn.sumB.v = self->pitchCur.v + p.pitchTurn.stepB.v;
            p.pitchTurn.retB = p.pitchTurn.sumB;
            self->pitchCur = p.pitchTurn.retB;
        }
    } else if ((s16)diff > 0) {
        p.pitchTurn.stepC.v = w.step.v;
        if ((s16)(u16)(diff - p.pitchTurn.stepC.v) < 0) {
            p.pitchTurn.snapC = p.pitchTurn.goal;
            self->pitchCur = p.pitchTurn.snapC;
        } else {
            p.pitchTurn.stepD.v = w.step.v;
            p.pitchTurn.sumD.v = self->pitchCur.v - p.pitchTurn.stepD.v;
            p.pitchTurn.retD = p.pitchTurn.sumD;
            self->pitchCur = p.pitchTurn.retD;
        }
    }
    idx = (self->yaw.v >> 4) * 2;
    func_020c8244(rot_va,
                  DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32) idx << 1),
                  DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)(idx + 1) << 1));
    if ((s16)self->pitchCur.v != 0) {
        idx = (self->pitchCur.v >> 4) * 2;
        func_020c8228(rotX_va,
                      DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32) idx << 1),
                      DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)(idx + 1) << 1));
        func_020c8260(rotX_va, rot_va, rot_va);
    }
    DS_FIELD_W(s16, self->rotA, 2, (s16) rot->m[0]);
    DS_FIELD_W(s16, self->rotB, 0, (s16) rot->m[1]);
    DS_FIELD_W(s16, self->rotB, 2, (s16) rot->m[2]);
    DS_FIELD_W(s16, self->rotB, 4, (s16) rot->m[3]);
    DS_FIELD_W(s16, self->rotB, 6, (s16) rot->m[4]);
    DS_FIELD_W(s16, self->rotB, 8, (s16) rot->m[5]);
    DS_FIELD_W(s16, self->rotB, 10, (s16) rot->m[6]);
    DS_FIELD_W(s16, self->rotB, 12, (s16) rot->m[7]);
    DS_FIELD_W(s16, self->rotB, 14, (s16) rot->m[8]);
    func_02010384(self_va, arg1);
    ds_stack_restore(mark);
}
