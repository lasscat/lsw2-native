/* Converted from lsw2-cpp (func_01ffaf7c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec;

typedef struct {
    /* 0x00 */ u32 flag;
    /* 0x04 */ Vec scale;
    /* 0x10 */ Vec scaleEx0;
    /* 0x1C */ Vec scaleEx1;
    /* 0x28 */ s32 rot[9];
    /* 0x4C */ Vec trans;} JntResult;

/* All AnmObj pointer/function-pointer fields are 32-bit DS addresses. */
typedef struct AnmObj {
    /* 0x00 */ s32 frame;
    /* 0x04 */ s32 ratio;
    /* 0x08 */ ds_ptr resAnm;
    /* 0x0C */ ds_ptr funcAnm;
    /* 0x10 */ ds_ptr next;
    /* 0x14 */ ds_ptr resTex;
    /* 0x18 */ u8 priority;
    /* 0x19 */ u8 numMapData;
    /* 0x1A */ u16 mapData[1];} AnmObj;

/* Native ABI of the vtable-style animation callback: (result_va, anm_va, index). */
typedef void (*AnmFunc)(ds_ptr, ds_ptr, u32);

enum {
    MAP_STATE_MASK   = 0x300,     /* mapData state bits */
    MAP_STATE_ACTIVE = 0x100,   /* state value that selects the object for this joint */
    MAP_INDEX_MASK   = 0xFF,      /* per-object data index passed to funcAnm */
    FX_ONE           = 0x1000,            /* 1.0 in 20.12 fixed point */
    FX_SHIFT         = 12,
};

enum {
    RESULT_SCALE_ONE    = 0x1,     /* scale is (1,1,1): blend adds the weight */
    RESULT_ROT_IDENTITY = 0x2,  /* rot is identity: blend adds the weight to the diagonal */
    RESULT_TRANS_ZERO   = 0x4,    /* trans is zero: nothing to blend */
    RESULT_SCALEEX0_ONE = 0x8,
    RESULT_SCALEEX1_ONE = 0x10,
};

/* Byte offsets inside AnmObj (exact ARM offsets). */
enum {
    ANM_RATIO    = 0x04,
    ANM_FUNCANM  = 0x0C,
    ANM_NEXT     = 0x10,
    ANM_MAPDATA  = 0x1A,
};

/* Byte offsets inside JntResult rot[9] (exact ARM offsets). */
enum {
    ROT0 = 0x28, ROT3 = 0x34, ROT6 = 0x40,
};

/* Default joint-animation blend (NNS_G3dFuncBlendJntDefault). */
s32 func_01ffaf7c(ds_ptr res_va, ds_ptr anm_va, u32 idx) {
    JntResult *res = (res_va != 0u) ? DS_PTR(JntResult, res_va) : NULL;
    ds_ptr p_va = anm_va;
    ds_ptr last_va = 0u;
    s32 sum = 0;
    s32 num = 0;
    u32 map;

    if (DS_FIELD_R(ds_ptr, p_va, ANM_NEXT) == 0u) {
        map = DS_FIELD_R(u16, p_va, ANM_MAPDATA + (u32)idx * 2u);
        if ((map & MAP_STATE_MASK) != MAP_STATE_ACTIVE) {
            return 0;
        }
        DS_ICALL(DS_FIELD_R(ds_ptr, p_va, ANM_FUNCANM), AnmFunc,
                 res_va, p_va, map & MAP_INDEX_MASK);
        return 1;
    }

    do {
        map = DS_FIELD_R(u16, p_va, ANM_MAPDATA + (u32)idx * 2u);
        if ((map & MAP_STATE_MASK) == MAP_STATE_ACTIVE) {
            sum += DS_FIELD_R(s32, p_va, ANM_RATIO);
            num++;
            last_va = p_va;
        }
        p_va = DS_FIELD_R(ds_ptr, p_va, ANM_NEXT);
    } while (p_va != 0u);

    if (sum == 0) {
        return 0;
    }

    if (num == 1) {
        map = DS_FIELD_R(u16, last_va, ANM_MAPDATA + (u32)idx * 2u);
        DS_ICALL(DS_FIELD_R(ds_ptr, last_va, ANM_FUNCANM), AnmFunc,
                 res_va, last_va, map & MAP_INDEX_MASK);
        return 1;
    }

    {
        ds_ptr mark = ds_stack_mark();
        ds_ptr r_va = ds_stack_alloc((u32)sizeof(JntResult));
        JntResult *r = (JntResult *)ds_va_to_host(r_va);

        p_va = anm_va;
        MIi_CpuClearFast(0u, res_va, (u32)sizeof(JntResult));
        res->flag = (u32) -1;
        do {
            map = DS_FIELD_R(u16, p_va, ANM_MAPDATA + (u32)idx * 2u);
            if ((map & MAP_STATE_MASK) == MAP_STATE_ACTIVE &&
                DS_FIELD_R(s32, p_va, ANM_RATIO) > 0) {
                s32 ratio;
                s32 p_ratio;
                DS_ICALL(DS_FIELD_R(ds_ptr, p_va, ANM_FUNCANM), AnmFunc,
                         r_va, p_va, map & MAP_INDEX_MASK);
                p_ratio = DS_FIELD_R(s32, p_va, ANM_RATIO);
                if (sum == FX_ONE) {
                    ratio = p_ratio;
                } else {
                    ratio = FX_Div(p_ratio, sum);
                }

                if (r->flag & RESULT_SCALE_ONE) {
                    res->scale.x += ratio;
                    res->scale.y += ratio;
                    res->scale.z += ratio;
                } else {
                    res->scale.x += (ratio * r->scale.x) >> FX_SHIFT;
                    res->scale.y += (ratio * r->scale.y) >> FX_SHIFT;
                    res->scale.z += (ratio * r->scale.z) >> FX_SHIFT;
                }
                if (r->flag & RESULT_SCALEEX0_ONE) {
                    res->scaleEx0.x += ratio;
                    res->scaleEx0.y += ratio;
                    res->scaleEx0.z += ratio;
                } else {
                    res->scaleEx0.x += (ratio * r->scaleEx0.x) >> FX_SHIFT;
                    res->scaleEx0.y += (ratio * r->scaleEx0.y) >> FX_SHIFT;
                    res->scaleEx0.z += (ratio * r->scaleEx0.z) >> FX_SHIFT;
                }
                if (r->flag & RESULT_SCALEEX1_ONE) {
                    res->scaleEx1.x += ratio;
                    res->scaleEx1.y += ratio;
                    res->scaleEx1.z += ratio;
                } else {
                    res->scaleEx1.x += (ratio * r->scaleEx1.x) >> FX_SHIFT;
                    res->scaleEx1.y += (ratio * r->scaleEx1.y) >> FX_SHIFT;
                    res->scaleEx1.z += (ratio * r->scaleEx1.z) >> FX_SHIFT;
                }
                if (!(r->flag & RESULT_TRANS_ZERO)) {
                    res->trans.x += (s32) (((s64) ratio * r->trans.x) >> FX_SHIFT);
                    res->trans.y += (s32) (((s64) ratio * r->trans.y) >> FX_SHIFT);
                    res->trans.z += (s32) (((s64) ratio * r->trans.z) >> FX_SHIFT);
                }
                if (!(r->flag & RESULT_ROT_IDENTITY)) {
                    res->rot[0] += (ratio * r->rot[0]) >> FX_SHIFT;
                    res->rot[1] += (ratio * r->rot[1]) >> FX_SHIFT;
                    res->rot[2] += (ratio * r->rot[2]) >> FX_SHIFT;
                    res->rot[3] += (ratio * r->rot[3]) >> FX_SHIFT;
                    res->rot[4] += (ratio * r->rot[4]) >> FX_SHIFT;
                    res->rot[5] += (ratio * r->rot[5]) >> FX_SHIFT;
                } else {
                    res->rot[0] += ratio;
                    res->rot[4] += ratio;
                }
                res->flag &= r->flag;
            }
            p_va = DS_FIELD_R(ds_ptr, p_va, ANM_NEXT);
        } while (p_va != 0u);

        VEC_CrossProduct(res_va + ROT0, res_va + ROT3, res_va + ROT6);
        VEC_Normalize(res_va + ROT0, res_va + ROT0);
        VEC_Normalize(res_va + ROT6, res_va + ROT6);
        VEC_CrossProduct(res_va + ROT6, res_va + ROT0, res_va + ROT3);
        ds_stack_restore(mark);
        return 1;
    }
}
