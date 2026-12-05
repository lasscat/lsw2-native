/* Converted from lsw2-cpp (func_020196d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} UnkVal;
typedef struct {
    u16 v;} HalfVal;
typedef struct {
    s32 x, y, z;} Vec3;
typedef struct {
    s32 x, y, z;} Pos;
typedef struct {
    s32 v;} Fx;
typedef struct {
    Fx qy;
    Fx qx;
    Fx qz;} Q;
typedef struct {
    Fx dx;
    Fx dy;
    Fx dz;} D;
typedef struct {
    u16 a : 1;
    u16 b : 1;
    u16 rest : 14;} Bits;

typedef struct Obj {
    u8 pad0[8];
    u32 flags;
    u8 pad1[0x54];
    Vec3 dir;
    u8 pad2[0x20];
    u8 mtx[0x24];
    Pos pos;
    u8 pad3[0xc];
    u16 rotX;
    u16 rotY;
    u8 pad4[4];
    u8 dirty;
    u8 changed;
    u8 pad5[0x7c];
    Bits bits;
    u8 pad6[0x71];
    u8 frozen;
    u8 pad7;
    u8 type;
    u8 pad8[2];
    u16 timer;
    u8 pad9[8];
    ds_ptr target;} Obj;

/* Byte offsets of the DS Obj record (frozen ARM layout). */
#define O_FLAGS   0x08u
#define O_DIR     0x60u
#define O_MTX     0x8Cu
#define O_POS     0xB0u
#define O_ROTX    0xC8u
#define O_ROTY    0xCAu
#define O_DIRTY   0xD0u
#define O_CHANGED 0xD1u
#define O_BITS    0x14Eu
#define O_FROZEN  0x1C1u
#define O_TYPE    0x1C3u
#define O_TIMER   0x1C6u
#define O_TARGET  0x1D0u

/* Nintendo DS ARM9 math coprocessor registers (hardware MMIO, 0x0400xxxx). */
#define REG_SQRTCNT    0x040002B0u
#define REG_SQRT_RESULT 0x040002B4u
#define REG_SQRT_PARAM 0x040002B8u
#define SQRT_MODE_64BIT 1u
#define SQRT_BUSY       0x8000u
#define TARGET_DROP_FLAGS 0x802u
#define ROT_STEP        0x38Eu

static inline void vec_set(ds_ptr d, ds_ptr s) {
    if (d != s) {
        DS_FIELD_W(s32, d, 0, DS_FIELD_R(s32, s, 0));
        DS_FIELD_W(s32, d, 4, DS_FIELD_R(s32, s, 4));
        DS_FIELD_W(s32, d, 8, DS_FIELD_R(s32, s, 8));
    }
}

static inline void obj_set_rot_y(ds_ptr o, u16 a) {
    if (DS_FIELD_R(u16, o, O_ROTY) != a) {
        DS_FIELD_W(u16, o, O_ROTY, a);
        DS_FIELD_W(u8, o, O_DIRTY, 1);
    }
}

static inline void obj_set_rot_x(ds_ptr o, u16 a) {
    if (DS_FIELD_R(u16, o, O_ROTX) != a) {
        DS_FIELD_W(u16, o, O_ROTX, a);
        DS_FIELD_W(u8, o, O_DIRTY, 1);
    }
}

void func_020196d4(ds_ptr self_va, s32 arg1, ...) {
    ds_ptr self = self_va;
    ds_ptr target;
    ds_ptr mark;
    ds_ptr rot;
    ds_ptr look;
    ds_ptr tmp;
    s32 scale;
    HalfVal h1, h2, h3, h4;
    D d;
    Vec3 look_v;
    Q q;
    s32 v0, v1, v2;
    u16 bits;
    u16 timer;
    u8 type;

    func_02010384(self, arg1);
    if (DS_FIELD_R(u8, self, O_FROZEN) != 0) {
        bits = DS_FIELD_R(u16, self, O_BITS);
        if ((bits & 1u) == 1u && ((bits >> 1) & 1u) == 1u) {
            DS_FIELD_W(u32, self, O_FLAGS, DS_FIELD_R(u32, self, O_FLAGS) | 2u);
        }
        return;
    }
    target = DS_FIELD_R(u32, self, O_TARGET);
    if (target != 0u) {
        if ((DS_FIELD_R(u32, target, 8) & TARGET_DROP_FLAGS) != 0) {
            DS_FIELD_W(u32, self, O_TARGET, 0u);
        } else {
            mark = ds_stack_mark();
            rot  = ds_stack_alloc(4);
            look = ds_stack_alloc(sizeof(Vec3));
            tmp  = ds_stack_alloc(sizeof(Vec3));

            type  = DS_FIELD_R(u8, self, O_TYPE);
            scale = (s32)(DS_FIELD_R(u8, DS_ADDR(data_020f4d10), (u32)type * 12u) << 8);
            v2 = DS_FIELD_R(s32, target, O_POS + 8) - DS_FIELD_R(s32, self, O_POS + 8);
            v1 = DS_FIELD_R(s32, target, O_POS + 4) - DS_FIELD_R(s32, self, O_POS + 4);
            v0 = DS_FIELD_R(s32, target, O_POS + 0) - DS_FIELD_R(s32, self, O_POS + 0);
            DS_FIELD_W(u16, rot, 2, DS_FIELD_R(u16, self, O_ROTY));
            d.dx.v = v0;
            d.dy.v = v1;
            d.dz.v = v2;
            DS_FIELD_W(u16, rot, 0, DS_FIELD_R(u16, self, O_ROTX));
            q.qz = d.dz;
            q.qx = d.dx;
            h2.v = ROT_STEP;
            h1.v = (u16)func_020985d8(q.qx.v, q.qz.v);
            func_02098504(rot + 2, h1.v, h2.v);
            /* rounded horizontal distance: hardware sqrt of 4 * (dx * dx + dz * dz), then halved */
            {
                s64 t;
                u64 prod;
                t = (s64) d.dx.v * d.dx.v;
                t += (s64) d.dz.v * d.dz.v;
                prod = (u64)(t << 2);
                DS_MMIO_W16(REG_SQRTCNT, SQRT_MODE_64BIT);
                DS_MMIO_W32(REG_SQRT_PARAM, (u32)prod);
                DS_MMIO_W32(REG_SQRT_PARAM + 4u, (u32)(prod >> 32));
            }
            while (DS_MMIO_R16(REG_SQRTCNT) & SQRT_BUSY) {
            }
            q.qy = d.dy;
            h3.v = -(u16)func_020985d8(q.qy.v, ((s32)DS_MMIO_R32(REG_SQRT_RESULT) + 1) >> 1);
            h4.v = ROT_STEP;
            func_02098504(rot, h3.v, h4.v);
            obj_set_rot_y(self, DS_FIELD_R(u16, rot, 2));
            obj_set_rot_x(self, DS_FIELD_R(u16, rot, 0));
            if (DS_FIELD_R(u8, self, O_DIRTY) != 0) {
                DS_FIELD_W(u8, self, O_CHANGED, 1);
                DS_FIELD_W(u8, self, O_DIRTY, 0);
                func_01ffa6f8(self + O_MTX, self + O_ROTX);
            }
            look_v.x = 0;
            look_v.y = 0;
            look_v.z = scale;
            DS_FIELD_W(s32, look, 0, look_v.x);
            DS_FIELD_W(s32, look, 4, look_v.y);
            DS_FIELD_W(s32, look, 8, look_v.z);
            func_01ffa958(tmp, self + O_MTX, look);
            vec_set(self + O_DIR, tmp);
            ds_stack_restore(mark);
        }
    }
    switch (DS_FIELD_R(u8, self, O_TYPE)) {
        case 7:
            timer = DS_FIELD_R(u16, self, O_TIMER) - 1u;
            DS_FIELD_W(u16, self, O_TIMER, timer);
            if (timer == 0) {
                func_02019554(self);
            }
            break;
        default:
            timer = DS_FIELD_R(u16, self, O_TIMER) - 1u;
            DS_FIELD_W(u16, self, O_TIMER, timer);
            if (timer == 0) {
                DS_FIELD_W(u32, self, O_FLAGS, DS_FIELD_R(u32, self, O_FLAGS) | 2u);
            }
            break;
    }
}
