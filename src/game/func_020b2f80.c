/* Converted from lsw2-cpp (func_020b2f80) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec3;

typedef struct {
    u8 f00[4];
    Vec3 pos;
    u16 angX;
    u16 angY;
    u8 key;} Req;

typedef struct {
    u8 f00[0xc];
    u8 mtx[0xc];
    s32 f18;
    u8 f1c[4];
    u8 type;
    u8 f21;
    u8 f22;
    u8 f23;} Info;

typedef struct {
    u8 f00[0x60];
    Vec3 vec;
    u8 f6c[0x1bc - 0x6c];
    s32 f1bc;
    u8 f1c0;
    u8 f1c1;
    u8 f1c2;} Ent;

typedef struct {
    s32 f00;
    s32 state;} Mgr;

/* fx32 fixed point (20.12): multiply rounds with +0x800 then >> 12; 0x1000 = 1.0 */
enum {
    FX32_SHIFT = 12,
    FX32_HALF  = 0x800,
    FX32_ONE   = 0x1000
};

static inline Vec3 *vec_make(Vec3 *o, s32 x, s32 y, s32 z) {
    o->x = x;
    o->y = y;
    o->z = z;
    return o;
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

void func_020b2f80(ds_ptr self, ds_ptr req_va) {
    Req *req = (req_va != 0u) ? DS_PTR(Req, req_va) : NULL;
    ds_ptr mark;
    ds_ptr mgr;
    ds_ptr info_va;
    Info *info;
    u8 *objE;
    u16 angY;
    u16 angX;
    ds_ptr pos_va;
    Vec3 *pos;
    u8 *res;
    Ent *ent;
    u8 *obj;
    u8 *resE;

    mark = ds_stack_mark();
    mgr = DS_GLOBAL(ds_ptr, data_02102900);
    if ((mgr != 0u ? DS_PTR(Mgr, mgr)->state : 0) != 4) {
        ds_stack_restore(mark);
        return;
    }
    info_va = func_0208d36c(self + 4, req->key);
    if (info_va == 0u) {
        ds_stack_restore(mark);
        return;
    }
    info = DS_PTR(Info, info_va);
    pos_va = ds_stack_alloc((u32) sizeof(Vec3));
    pos = DS_PTR(Vec3, pos_va);
    vec_make(pos, req->pos.x, req->pos.y, req->pos.z);
    angY = req->angY;
    angX = req->angX;
    if (info->type == 0xd) {
        ds_ptr ang_va;
        ds_ptr scale_va;
        ds_ptr mtx_va;
        ds_ptr a_va;
        ds_ptr b_va;
        u16 *ang;
        s32 *scale;
        s32 *a;
        s32 *b;
        Vec3 v;
        s32 si, co;
        s32 x, z;
        s32 nx, nz;

        ang_va = ds_stack_alloc(sizeof(u16) * 3);
        scale_va = ds_stack_alloc(sizeof(s32) * 3);
        mtx_va = ds_stack_alloc(0x48);
        a_va = ds_stack_alloc(sizeof(s32));
        b_va = ds_stack_alloc(sizeof(s32));
        ang = DS_PTR(u16, ang_va);
        scale = DS_PTR(s32, scale_va);
        a = DS_PTR(s32, a_va);
        b = DS_PTR(s32, b_va);

        ang[0] = angY;
        ang[1] = angX;
        ang[2] = 0;
        {
            ds_ptr obj_va = func_0205e80c(0x1e0, 3, 4);
            obj = (obj_va != 0u) ? DS_PTR(u8, obj_va) : NULL;
        }
        if (obj != NULL) {
            scale[0] = FX32_ONE;
            scale[1] = FX32_ONE;
            scale[2] = FX32_ONE;
            func_020accac(mtx_va, pos_va, ang_va, scale_va);
            {
                ds_ptr obj2_va = func_0200cb48(ds_host_to_va(obj), 0x226, 0, (s32)mtx_va);
                obj = (obj2_va != 0u) ? DS_PTR(u8, obj2_va) : NULL;
            }
        }
        ent       = DS_PTR(Ent, ds_host_to_va(obj));
        ent->f1c2 = 1;
        res       = NULL;
        if (info->f23 == 0) {
            u32 key   = (u32) info->f18;
            ent->f1bc = (s32) key;
            {
                ds_ptr e = func_0200fdd8(key);
                if (e != 0u) {
                    res = DS_PTR(u8, e);
                }
            }
        } else {
            u32 idx;
            ent->f1c0 = 1;
            idx       = (u32) info->f22;
            ent->f1bc = (s32) idx;
            ds_ptr res_va = DS_PTR(ds_ptr, DS_ADDR(data_02109358))[idx];
            res       = (res_va != 0u) ? DS_PTR(u8, res_va) : NULL;
        }
        func_02007f24(a_va, 2.8);
        func_02007f24(b_va, 1.0);
        vec_set(&ent->vec, vec_make(&v, 0, *b, *a));
        /* rotate ent->vec about Y by angX: table holds s16 (sin, cos) pairs per (angle >> 4) */
        si = DS_PTR(s16, DS_ADDR(data_020f88c4))[(u32)(angX >> 4) * 2u];
        co = DS_PTR(s16, DS_ADDR(data_020f88c4))[(u32)(angX >> 4) * 2u + 1u];
        x  = ent->vec.x;
        z  = ent->vec.z;
        nz = (s32) (((s64) z * si + FX32_HALF) >> FX32_SHIFT);
        nx = (s32) (((s64) x * co + FX32_HALF) >> FX32_SHIFT);
        nx += nz;
        nz         = (s32) (((s64) x * si + FX32_HALF) >> FX32_SHIFT);
        nz         = (s32) (((s64) z * co + FX32_HALF) >> FX32_SHIFT) - nz;
        ent->vec.x = nx;
        ent->vec.z = nz;
        if (res != NULL) {
            func_0200d4c8(ds_host_to_va(ent), ds_host_to_va(res) + 0xb0);
        }
        func_0208d39c(self + 4, (s32) info_va);
    } else {
        ds_ptr ang2_va;
        ds_ptr mtx2_va;
        u16 *ang;

        ang2_va = ds_stack_alloc(sizeof(u16) * 3);
        mtx2_va = ds_stack_alloc(0x48);
        ang = DS_PTR(u16, ang2_va);

        {
            ds_ptr obj_va = func_0205e80c(0x1d4, 3, 4);
            objE = (obj_va != 0u) ? DS_PTR(u8, obj_va) : NULL;
        }
        if (objE != NULL) {
            ang[0] = angY;
            ang[1] = angX;
            ang[2] = 0;
            func_020accac(mtx2_va, pos_va, ang2_va, info_va + 0xcu);
            {
                ds_ptr obj2_va = func_020187d0(ds_host_to_va(objE), info->type, info->f21, info->f23, 0, (s32)mtx2_va, 0);
                objE = (obj2_va != 0u) ? DS_PTR(u8, obj2_va) : NULL;
            }
        }
        func_02018ad8(ds_host_to_va(objE), 1);
        resE = NULL;
        if (info->f22 == 4) {
            u32 key              = (u32) info->f18;
            ((Ent *) objE)->f1bc = (s32) key;
            {
                ds_ptr e = func_0200fdd8(key);
                if (e != 0u) {
                    resE = DS_PTR(u8, e);
                }
            }
        } else {
            u32 idx              = (u32) info->f22;
            ((Ent *) objE)->f1bc = (s32) idx;
            ds_ptr res_va = DS_PTR(ds_ptr, DS_ADDR(data_02109358))[idx];
            resE                 = (res_va != 0u) ? DS_PTR(u8, res_va) : NULL;
        }
        if (resE != NULL) {
            func_020192d8(ds_host_to_va(objE), ds_host_to_va(resE) + 0xb0);
        }
        func_0208d39c(self + 4, (s32) info_va);
    }
    ds_stack_restore(mark);
}
