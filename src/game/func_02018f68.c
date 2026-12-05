/* Converted from lsw2-cpp (func_02018f68) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} Fx;

enum {
    FX_SHIFT   = 12,    // 20.12 fixed point (func_02007f24 scales its f64 by 4096.0)
    FX_HALF    = 0x800, // half a unit: FxMul rounds to nearest
    ROW_STRIDE = 12,    // DS_ADDR(data_020f4d16) rows are 12 bytes, flags byte first
    ROW_FLAG_4 = 0x4,
    ROW_FLAG_8 = 0x8,
    MODE_1     = 1,
};

static inline s32 FxMul(s32 x, s32 y) {
    return (s32) (((s64) x * y + FX_HALF) >> FX_SHIFT);
}

static inline void FxSetTo(Fx *out, s32 v) {
    out->v = v;
}

static inline void set_b4(ds_ptr obj, Fx v) {
    Fx *p = DS_FIELD_PTR(Fx, obj, 0xb4);
    if (p->v != v.v) {
        *p                         = v;
        DS_FIELD_W(u8, obj, 0xd1, 1);
    }
}

/* mode is the code passed by func_020192d8 (2) and func_02019418 (byte +4 of its second
   argument); mode 1 sets byte +0x1c0. The flags byte comes from the 12-byte row of
   DS_ADDR(data_020f4d16) picked by byte +0x1c3. Row flag 0x4 with mode 1 returns at once. Row flag
   0x8 with mode 1: when s32 +0x64 is negative, +0xb4 grows by its magnitude (byte +0xd1 set
   when the value changes) and +0x64, +0x60, +0x68 are scaled by -0.75, 0.8, 0.8; it then
   returns unless |+0x64| (func_0200af6c) is negative, which only INT_MIN gives. Every other
   path ends in func_02019554(obj). */
void func_02018f68(ds_ptr obj, s32 mode) {
    Fx n;
    ds_ptr f1;
    ds_ptr f2;
    ds_ptr f3;
    ds_ptr absv;
    ds_ptr mark;
    u8 flags;
    s32 vy;
    ds_ptr pa;

    mark = ds_stack_mark();
    f1 = ds_stack_alloc(4);
    f2 = ds_stack_alloc(4);
    f3 = ds_stack_alloc(4);
    absv = ds_stack_alloc(4);

    if (mode == MODE_1) {
        DS_FIELD_W(u8, obj, 0x1c0, 1);
    }
    flags = DS_FIELD_R(u8, DS_ADDR(data_020f4d16), (u32) DS_FIELD_R(u8, obj, 0x1c3) * 12);
    if ((flags & ROW_FLAG_4) && mode == MODE_1) {
        ds_stack_restore(mark);
        return;
    }
    if ((flags & ROW_FLAG_8) && mode == MODE_1) {
        vy = DS_FIELD_R(s32, obj, 0x64);
        if (vy < 0) {
            FxSetTo(&n, DS_FIELD_R(s32, obj, 0xb4) - vy);
            set_b4(obj, n);
            func_02007f24(f1, -0.75);
            DS_FIELD_W(s32, obj, 0x64, FxMul(DS_FIELD_R(s32, obj, 0x64), DS_FIELD_R(s32, f1, 0)));
            func_02007f24(f2, 0.8);
            DS_FIELD_W(s32, obj, 0x60, FxMul(DS_FIELD_R(s32, obj, 0x60), DS_FIELD_R(s32, f2, 0)));
            func_02007f24(f3, 0.8);
            DS_FIELD_W(s32, obj, 0x68, FxMul(DS_FIELD_R(s32, obj, 0x68), DS_FIELD_R(s32, f3, 0)));
        }
        func_0200af6c(absv, obj + 0x64);
        pa = absv;
        // FAKE: always-true null test (pa = absv); the block split keeps add r0,sp,#4; ldr r0,[r0] after the call
        if (pa) {
            if (DS_FIELD_R(s32, pa, 0) >= 0) {
                ds_stack_restore(mark);
                return;
            }
        }
    }
    ds_stack_restore(mark);
    func_02019554(obj);
}
