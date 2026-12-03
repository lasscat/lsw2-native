/* Converted from lsw2-cpp (func_02030038) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32) (((s64) a * (s64) b + 0x800) >> 12);
}

// 20.12 fixed point.
class Fx {
public:
    s32 v;
    Fx() {}
    Fx(double d) { func_02007f24(&v, d); }
};

// Binary angle: 0x10000 is a full turn.
class Angle {
public:
    u16 v;
    Angle() {}
    Angle(u16 x) : v(x) {}
    Angle operator+(Angle b) const { return Angle(v + b.v); }
    bool operator==(Angle b) const { return v == b.v; }
    bool operator!=(Angle b) const { return v != b.v; }
};

class Vec3 {
public:
    s32 x;
    s32 y;
    s32 z;
    Vec3() {}
    Vec3(s32 ax, s32 ay, s32 az) : x(ax), y(ay), z(az) {}
    Vec3 &operator=(const Vec3 &b) {
        if (this != &b) {
            x = b.x;
            y = b.y;
            z = b.z;
        }
        return *this;
    }
    Vec3 operator*(const Fx &k) const { return Vec3(fx_mul(x, k.v), fx_mul(y, k.v), fx_mul(z, k.v)); }
    Vec3 operator+(const Vec3 &b) const { return Vec3(x + b.x, y + b.y, z + b.z); }
};

typedef struct AnimData {
    u8 pad0[4];
    u16 frames;} AnimData;

typedef struct AnimState {
    Fx time;
    u8 pad4[4];
    ds_ptr data;} AnimState;

typedef struct Bits {
    u16 b0 : 1;
    u16 b1 : 1;
    u16 b2 : 1;
    u16 rest : 13;} Bits;

// Partial interface: unknown virtuals keep their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
class Ent {
public:
    virtual void unknown00();
    virtual void unknown04();
    virtual void unknown08();
    virtual void unknown0c();
    virtual void unknown10();
    virtual void unknown14();
    virtual void unknown18();
    virtual void unknown1c();
    virtual void unknown20();
    virtual void unknown24(s32, s32, s32, s32); // Slot 0x24.

    u8 pad4[8];
    u16 fc;
    u8 pade[0x52];
    Vec3 pos;
    u8 pad6c[0x5e];
    Angle yaw;
    u8 padcc[4];
    u8 fd0;
    u8 padd1[0x77];
    AnimState *anim;
    u8 pad14c[2];
    Bits f14e;
    u8 pad150[0x32];
    u16 state;
    u8 pad184[2];
    Bits f186;
    u8 pad188[0x20];
    u16 f1a8;
    u8 pad1aa[0x50a];
    Angle f6b4;

    void SetYaw(Angle a) { if (yaw != a) { yaw.v = a.v; fd0 = 1; } }
    void SetF6b4(Angle a) { f6b4 = a; }
    Fx AnimTime() const {
        Fx t;
        if (anim) {
            t = anim->time;
        } else {
            t.v = 0;
        }
        return t;
    }
    s32 AnimLength() const {
        if (anim) {
            return anim->data->frames << 12;
        }
        return 0;
    }
};

typedef struct Obj {
    u8 pad0[4];
    ds_ptr f4;
    u8 pad8[8];
    s32 speed;
    s32 f14;
    u8 pad18[2];
    Angle f1a;
    u8 f1c;
    u8 f1d;
    u8 f1e;
} Obj;

static inline s32 mulby(Fx b) { return b.v; }
static inline s32 operator*(s32 a, const Fx &b) {
    return fx_mul(a, b.v);
}

static inline s32 SinIdx(int idx) {
    return DS_ADDR(data_020f88c4)[(idx >> 4) * 2];
}

static inline s32 CosIdx(int idx) {
    return DS_ADDR(data_020f88c4)[(idx >> 4) * 2 + 1];
}

// Moves the entity along its yaw at the current speed, keeping its height.
static inline void Glide(Obj *o) {
    s32 y = o->f4->pos.y;
    s32 dx = fx_mul(o->speed, SinIdx(o->f4->yaw.v));
    s32 dz = fx_mul(o->speed, CosIdx(o->f4->yaw.v));
    s32 q = Fx(0.25).v;
    dz = fx_mul(dz, q);
    dx = fx_mul(dx, q);
    o->f4->pos = o->f4->pos * Fx(0.75) + Vec3(dx, 0, dz);
    o->f4->pos.y = y;
}

static inline s32 Slow(s32 b, const Fx &k) { return fx_mul(b, mulby(k)); }

void func_02030038(ds_ptr o_va) {
    Obj *o = (o_va != 0u) ? DS_PTR(Obj, o_va) : NULL;
    s32 base = fx_mul(o->f14, data_02101b70);
    u16 state = o->f4->state;

    if (state == 0x31) {
        if (o->f4->f186.b2) {
            o->speed = o->speed * Fx(0.5) + base * Fx(0.5);
        } else {
            o->speed = o->speed * Fx(0.5) + base * Fx(-0.5);
        }
        if (o->f4->AnimTime().v >= o->f4->AnimLength() - 0x1000) {
            o->speed = -o->speed;
            o->f1c = !o->f1c;
            o->f4->SetYaw(o->f4->yaw + Angle(0x8000));
            o->f4->f186.b1 = 0;
            o->f4->unknown24(0x32, 0, 1, 0);
        }
    } else if (state == 0x32) {
        base = Slow(base, Fx(0.9));
        if (o->speed > base) {
            o->speed -= Fx(0.1).v;
            if (o->speed < base) {
                o->speed = base;
            }
        } else if (o->speed < base) {
            o->speed += Fx(0.1).v;
            if (o->speed > base) {
                o->speed = base;
            }
        }
        if (o->f4->f14e.b1 == 1) {
            o->f1e &= ~2;
            o->f4->f186.b1 = 1;
            if (o->f4->fc == 1) {
                o->f4->f1a8 &= ~0x10;
            }
        }
    } else {
        if (o->speed > base) {
            o->speed -= Fx(0.1).v;
            if (o->speed < base) {
                o->speed = base;
            }
        } else if (o->speed < base) {
            o->speed += Fx(0.1).v;
            if (o->speed > base) {
                o->speed = base;
            }
        }
        func_02018210(o->f4, o->f1a, Angle(0x71c));
        o->f4->SetF6b4(o->f4->yaw);
        if (o->f4->yaw == o->f1a) {
            o->f1e &= ~2;
            if (o->f4->fc == 1) {
                o->f4->f1a8 &= ~0x10;
            }
        }
    }
    Glide(o);
    func_02030d88(o);
}
