/* Converted from lsw2-cpp (func_0204b4b8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* 20.12 fixed point: func_02007f24 converts a double by multiplying by 4096. */
enum {
    FX_SHIFT = 12,
    FX_HALF  = 0x800
};

/* Per-kind numbers used below, as 20.12 values. */
enum {
    KIND_166_Y_ADD     = 0x7000,
    KIND_166_OFF_Z     = 0x6000,
    KIND_166_OFF_X_2ND = -0x2000,
    KIND_5D_68_OFF_Z   = 0x8000,
    KIND_OTHER_Y_ADD   = 0xa000,
    KIND_OTHER_OFF_Z   = 0xd000
};

/* Byte offsets of the DS structures touched here (matching frozen ARM). */
enum {
    OFF_OBJ_VEC60       = 0x60,
    OFF_OBJ_MTX         = 0x8c,
    OFF_OBJ_ROT         = 0xc8,
    OFF_OBJ_ROT_CHANGED = 0xd0,
    OFF_OBJ_MTX_REBUILT = 0xd1,
    OFF_OBJ_F5DA        = 0x5da,
    OFF_ORIGIN_POS      = 0xb0,
    OFF_ORIGIN_KIND     = 0x212,
    OFF_REC_ORIGIN      = 0x10,
    OFF_REC_ROT1_DEG    = 0x18,
    OFF_REC_ROT0_DEG    = 0x1c,
    OFF_REC_F3D         = 0x3d,
    OFF_REC_COUNT       = 0x4e
};

/* *out = value as a 20.12 fixed-point number (value written via its DS address). */
static s32 fx_from_double(ds_ptr tmp_va, f64 value) {
    func_02007f24(tmp_va, value);
    return DS_FIELD_R(s32, tmp_va, 0);
}

static void vec_copy(ds_ptr d, ds_ptr s) {
    DS_FIELD_W(s32, d, 0, DS_FIELD_R(s32, s, 0));
    DS_FIELD_W(s32, d, 4, DS_FIELD_R(s32, s, 4));
    DS_FIELD_W(s32, d, 8, DS_FIELD_R(s32, s, 8));
}

static void vec_add(ds_ptr d, ds_ptr s) {
    s32 x = DS_FIELD_R(s32, d, 0) + DS_FIELD_R(s32, s, 0);
    s32 y = DS_FIELD_R(s32, d, 4) + DS_FIELD_R(s32, s, 4);
    s32 z = DS_FIELD_R(s32, d, 8) + DS_FIELD_R(s32, s, 8);
    DS_FIELD_W(s32, d, 0, x);
    DS_FIELD_W(s32, d, 4, y);
    DS_FIELD_W(s32, d, 8, z);
}

/* Rotates *v in place by obj's matrix, rebuilding the matrix when stale. */
static void obj_rotate(ds_ptr obj, ds_ptr v, ds_ptr t) {
    if (DS_FIELD_R(u8, obj, OFF_OBJ_ROT_CHANGED)) {
        DS_FIELD_W(u8, obj, OFF_OBJ_MTX_REBUILT, 1);
        DS_FIELD_W(u8, obj, OFF_OBJ_ROT_CHANGED, 0);
        func_01ffa6f8(obj + (u32)OFF_OBJ_MTX, obj + (u32)OFF_OBJ_ROT);
    }
    func_01ffa958(t, obj + (u32)OFF_OBJ_MTX, v);
    if (v != t) {
        vec_copy(v, t);
    }
}

/* Degrees (20.12) to binary angle (factor 65536/360, 32 fraction bits). */
static u16 deg_to_ang(s32 deg) {
    return (u16) (((s64) deg * 0xb60b60b60bLL + 0x80000000000LL) >> 44);
}

/* Store rot[i] only when it differs, flagging the matrix stale. */
static void set_rot_deg(ds_ptr obj, int i, s32 deg) {
    u32 off = OFF_OBJ_ROT + (u32) i * 2u;
    u16 a = deg_to_ang(deg);
    if (DS_FIELD_R(u16, obj, off) != a) {
        DS_FIELD_W(u16, obj, off, a);
        DS_FIELD_W(u8, obj, OFF_OBJ_ROT_CHANGED, 1);
    }
}

/* *v *= *factor, each product using its own rounded 20.12 multiply. */
static void vec_scale(ds_ptr v, ds_ptr factor) {
    s32 f = DS_FIELD_R(s32, factor, 0);
    s32 x = (s32) (((s64) DS_FIELD_R(s32, v, 0) * f + FX_HALF) >> FX_SHIFT);
    s32 y = (s32) (((s64) DS_FIELD_R(s32, v, 4) * f + FX_HALF) >> FX_SHIFT);
    s32 z = (s32) (((s64) DS_FIELD_R(s32, v, 8) * f + FX_HALF) >> FX_SHIFT);
    DS_FIELD_W(s32, v, 0, x);
    DS_FIELD_W(s32, v, 4, y);
    DS_FIELD_W(s32, v, 8, z);
}

/* One func_02010c6c call with *pos, then rot[1]/rot[0] set from the record's
   angles and vec60 multiplied by *factor. */
static void call_and_adjust(ds_ptr obj, ds_ptr rec, u8 code, ds_ptr pos, ds_ptr factor) {
    ds_ptr res = func_02010c6c(obj, (s32) code, 0,
        DS_VCALL(obj, 0x44u, s32 (*)(ds_ptr), obj),
        (s32) DS_FIELD_R(u8, obj, OFF_OBJ_F5DA),
        pos, (ds_ptr) 0, (u8) 1);
    set_rot_deg(res, 1, DS_FIELD_R(s32, rec, OFF_REC_ROT1_DEG));
    set_rot_deg(res, 0, DS_FIELD_R(s32, rec, OFF_REC_ROT0_DEG));
    vec_scale(res + (u32) OFF_OBJ_VEC60, factor);
}

void func_0204b4b8(ds_ptr rec_va, ds_ptr obj) {
    ds_ptr origin = DS_FIELD_R(ds_ptr, rec_va, OFF_REC_ORIGIN);
    ds_ptr pos_base = origin + (u32) OFF_ORIGIN_POS;
    ds_ptr mark = ds_stack_mark();
    ds_ptr factor_va = ds_stack_alloc(4);
    ds_ptr pos_va = ds_stack_alloc(12);
    ds_ptr off_va = ds_stack_alloc(12);
    ds_ptr t_va = ds_stack_alloc(12);
    ds_ptr tmp_va = ds_stack_alloc(4);
    s32 code = 10;
    u16 kind;

    func_02007f24(factor_va, 2.0);
    vec_copy(pos_va, pos_base);

    if (DS_FIELD_R(u8, rec_va, OFF_REC_COUNT) < 2) {
        DS_FIELD_W(u8, rec_va, OFF_REC_F3D, 3);
        DS_FIELD_W(u8, rec_va, OFF_REC_COUNT,
                   DS_FIELD_R(u8, rec_va, OFF_REC_COUNT) + 1u);
    } else {
        DS_FIELD_W(u8, rec_va, OFF_REC_COUNT, 0);
        DS_FIELD_W(u8, rec_va, OFF_REC_F3D, 12);
    }

    kind = DS_FIELD_R(u16, origin, OFF_ORIGIN_KIND);
    switch (kind) {
        case 0x166:
            DS_FIELD_W(s32, pos_va, 4, DS_FIELD_R(s32, pos_va, 4) + KIND_166_Y_ADD);
            code = 1;
            DS_FIELD_W(s32, off_va, 0, fx_from_double(tmp_va, 2.0));
            DS_FIELD_W(s32, off_va, 4, 0);
            DS_FIELD_W(s32, off_va, 8, KIND_166_OFF_Z);
            obj_rotate(obj, off_va, t_va);
            vec_add(pos_va, off_va);
            break;
        case 0x5d:
        case 0x68:
            code = 1;
            DS_FIELD_W(s32, pos_va, 4,
                       DS_FIELD_R(s32, pos_va, 4) + fx_from_double(tmp_va, 5.0));
            DS_FIELD_W(s32, off_va, 0, fx_from_double(tmp_va, 1.0));
            DS_FIELD_W(s32, off_va, 4, 0);
            DS_FIELD_W(s32, off_va, 8, KIND_5D_68_OFF_Z);
            obj_rotate(obj, off_va, t_va);
            vec_add(pos_va, off_va);
            break;
        default:
            DS_FIELD_W(s32, pos_va, 4, DS_FIELD_R(s32, pos_va, 4) + KIND_OTHER_Y_ADD);
            DS_FIELD_W(s32, off_va, 0, fx_from_double(tmp_va, 1.0));
            DS_FIELD_W(s32, off_va, 4, 0);
            DS_FIELD_W(s32, off_va, 8, KIND_OTHER_OFF_Z);
            obj_rotate(obj, off_va, t_va);
            vec_add(pos_va, off_va);
            break;
    }
    call_and_adjust(obj, rec_va, (u8) code, pos_va, factor_va);

    /* Second call with the x offset negated; pos restarts from origin->pos. */
    switch (kind) {
        case 0x166:
            vec_copy(pos_va, pos_base);
            DS_FIELD_W(s32, pos_va, 4, DS_FIELD_R(s32, pos_va, 4) + KIND_166_Y_ADD);
            DS_FIELD_W(s32, off_va, 0, KIND_166_OFF_X_2ND);
            DS_FIELD_W(s32, off_va, 4, 0);
            DS_FIELD_W(s32, off_va, 8, KIND_166_OFF_Z);
            obj_rotate(obj, off_va, t_va);
            vec_add(pos_va, off_va);
            call_and_adjust(obj, rec_va, (u8) code, pos_va, factor_va);
            break;
        case 0x5d:
        case 0x68:
            vec_copy(pos_va, pos_base);
            DS_FIELD_W(s32, pos_va, 4,
                       DS_FIELD_R(s32, pos_va, 4) + fx_from_double(tmp_va, 5.0));
            DS_FIELD_W(s32, off_va, 0, fx_from_double(tmp_va, -1.0));
            DS_FIELD_W(s32, off_va, 4, 0);
            DS_FIELD_W(s32, off_va, 8, KIND_5D_68_OFF_Z);
            obj_rotate(obj, off_va, t_va);
            vec_add(pos_va, off_va);
            call_and_adjust(obj, rec_va, (u8) code, pos_va, factor_va);
            break;
    }
    ds_stack_restore(mark);
}
