/* Converted from lsw2-cpp (func_01ffbf00) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    /* 0x00 */ u32 flag;
    /* 0x04 */ s32 scale[9];
    /* 0x28 */ s32 rot[9];
    /* 0x4C */ s32 trans[3];} JntResult; /* 0x58 */

typedef struct Rs Rs;

typedef struct {
    /* 0x00 */ u8 pad00[0x10];
    /* 0x10 */ ds_ptr anmJnt;
    /* 0x14 */ ds_ptr funcBlendJnt;
    /* 0x18 */ u8 pad18[0x34 - 0x18];
    /* 0x34 */ ds_ptr recJntAnm;} RenderObj;

typedef struct {
    u16 flag;
    s16 m0;} Srt;

typedef struct Rs {
    /* 0x00 */ ds_ptr c;
    /* 0x04 */ ds_ptr pRenderObj;
    /* 0x08 */ u32 flag;
    /* 0x0C */ u8 pad0C[0x24 - 0x0C];
    /* 0x24 */ ds_ptr cbFunc;
    /* 0x28 */ u8 pad28[0x92 - 0x28];
    /* 0x92 */ u8 cbTiming;
    /* 0x93 */ u8 pad93[0xAE - 0x93];
    /* 0xAE */ u8 currentNodeDesc;
    /* 0xAF */ u8 padAF[0xB4 - 0xAF];
    /* 0xB4 */ ds_ptr pJntAnmResult;
    /* 0xB8 */ u8 padB8[0xD4 - 0xB8];
    /* 0xD4 */ ds_ptr pResNodeInfo;
    /* 0xD8 */ u8 padD8[0xE8 - 0xD8];
    /* 0xE8 */ ds_ptr funcJntScale;
    /* 0xEC */ ds_ptr funcJntMtx;
    /* 0xF0 */ u8 padF0[0x12C - 0xF0];
    /* 0x12C */ JntResult tmpJntAnmResult;} Rs;

enum {
    RSFLAG_NODEDESC_SEEN = 0x10,
    RSFLAG_CB_SKIP       = 0x40,
    RSFLAG_RECORD        = 0x80,
    RSFLAG_NO_GECMD      = 0x100,
    RSFLAG_SKIP_NODE     = 0x400,
};

enum {
    OPT_RESTORE       = 0x40,
    OPT_STORE         = 0x20,
    OPT_RESTORE_STORE = 0x60,
};

enum {
    GEOP_MTX_STORE   = 0x13,
    GEOP_MTX_RESTORE = 0x14,
};

enum {
    CB_TIMING_NONE = 0,
    CB_TIMING_A    = 1,
    CB_TIMING_B    = 2,
    CB_TIMING_C    = 3,
};

enum {
    SRTFLAG_TRANS_ZERO  = 0x1,
    SRTFLAG_ROT_ZERO    = 0x2,
    SRTFLAG_PIVOT       = 0x8,
    SRTFLAG_PIVOT_MASK  = 0xF0,
    SRTFLAG_PIVOT_SHIFT = 4,
    SRTFLAG_PIVOT_MINUS = 0x100,
    SRTFLAG_NEG_C       = 0x200,
    SRTFLAG_NEG_D       = 0x400,
};

enum {
    RESULTFLAG_ROT_ZERO   = 0x2,
    RESULTFLAG_TRANS_ZERO = 0x4,
};

enum {
    FX32_ONE       = 0x1000,
    NODE_INFO_DICT = 0x6,
    BASE_CMD_LEN   = 4,
};

static inline u32 cb_timing(Rs *rs) {
    return rs->cbFunc ? rs->cbTiming : 0;
}

static inline u32 cb_check(Rs *rs, u32 *timing, u32 want) {
    if (*timing == want) {
        rs->flag &= ~RSFLAG_CB_SKIP;
        DS_ICALL(rs->cbFunc, void (*)(ds_ptr), ds_host_to_va(rs));
        *timing = cb_timing(rs);
        return rs->flag & RSFLAG_CB_SKIP;
    }
    return 0;
}

void func_01ffbf00(ds_ptr rs_va, u32 opt) {
    Rs *rs = DS_PTR(Rs, rs_va);
    u32 cmdLen = BASE_CMD_LEN;
    u32 idx    = DS_FIELD_R(u8, rs->c, 1);
    u32 timing;
    JntResult *res;
    ds_ptr arg_mark = ds_stack_mark();
    ds_ptr arg_va = ds_stack_alloc((u32)sizeof(u32));

    DS_FIELD_W(u8, rs_va, 0xAE, idx);
    rs->flag |= RSFLAG_NODEDESC_SEEN;

    if (rs->flag & RSFLAG_SKIP_NODE) {
        if (opt == OPT_RESTORE || opt == OPT_RESTORE_STORE) {
            cmdLen++;
        }
        if (opt == OPT_STORE || opt == OPT_RESTORE_STORE) {
            cmdLen++;
            if (!(rs->flag & RSFLAG_NO_GECMD)) {
                DS_PTR(u32, arg_va)[0] = DS_FIELD_R(u8, rs->c, 4);
                NNS_G3dGeBufferOP_N(GEOP_MTX_RESTORE, arg_va, 1);
            }
        }
        rs->c = (ds_ptr)((u32)rs->c + cmdLen);
        ds_stack_restore(arg_mark);
        return;
    }

    if (opt == OPT_RESTORE || opt == OPT_RESTORE_STORE) {
        u32 arg;
        cmdLen++;
        if (opt == OPT_RESTORE) {
            arg = DS_FIELD_R(u8, rs->c, 4);
        } else {
            arg = DS_FIELD_R(u8, rs->c, 5);
        }
        if (!(rs->flag & RSFLAG_NO_GECMD)) {
            DS_PTR(u32, arg_va)[0] = arg;
            NNS_G3dGeBufferOP_N(GEOP_MTX_RESTORE, arg_va, 1);
        }
    }

    rs->pJntAnmResult = ds_host_to_va(&rs->tmpJntAnmResult);
    timing            = cb_timing(rs);
    if (!cb_check(rs, &timing, CB_TIMING_A)) {
        u32 useRec;
        RenderObj *ro = DS_PTR(RenderObj, rs->pRenderObj);
        if (ro->recJntAnm) {
            res    = DS_PTR(JntResult, ro->recJntAnm + (u32)idx * 0x58u);
            useRec = !(rs->flag & RSFLAG_RECORD);
        } else {
            res    = &rs->tmpJntAnmResult;
            useRec = 0;
        }
        if (!useRec) {
            res->flag = 0;
            if (!ro->anmJnt ||
                !DS_ICALL(ro->funcBlendJnt, s32 (*)(ds_ptr, ds_ptr, u32), ds_host_to_va(res), ro->anmJnt, idx)) {
                ds_ptr data_va  = rs->pResNodeInfo;
                ds_ptr dict_va  = (ds_ptr)((u32)data_va + DS_FIELD_R(u16, data_va, NODE_INFO_DICT));
                ds_ptr srt_va   = (ds_ptr)((u32)data_va +
                                            DS_FIELD_R(u32, dict_va, 4 + DS_FIELD_R(u16, dict_va, 0) * idx));
                Srt *srt = DS_PTR(Srt, srt_va);
                u8 *p    = (u8 *)(srt + 1);

                if (srt->flag & SRTFLAG_TRANS_ZERO) {
                    res->flag |= RESULTFLAG_TRANS_ZERO;
                } else {
                    res->trans[0] = ((s32 *) p)[0];
                    res->trans[1] = ((s32 *) p)[1];
                    res->trans[2] = ((s32 *) p)[2];
                    p += 12;
                }

                if (srt->flag & SRTFLAG_ROT_ZERO) {
                    res->flag |= RESULTFLAG_ROT_ZERO;
                } else if (srt->flag & SRTFLAG_PIVOT) {
                    s32 idxPivot = (srt->flag & SRTFLAG_PIVOT_MASK) >> SRTFLAG_PIVOT_SHIFT;
                    s32 B;
                    s32 A;
                    A = ((s16 *) p)[0];
                    B = ((s16 *) p)[1];
                    DS_ICALL(DS_ADDR(func_020cf518), void (*)(ds_ptr), ds_host_to_va(res->rot));
                    res->rot[idxPivot]                   = (srt->flag & SRTFLAG_PIVOT_MINUS) ? -FX32_ONE : FX32_ONE;
                    res->rot[DS_FIELD_R(u8, DS_ADDR(pivotUtil_), (u32)idxPivot * 4u)]    = A;
                    res->rot[DS_FIELD_R(u8, DS_ADDR(data_020f88a1), (u32)idxPivot * 4u)] = B;
                    res->rot[DS_FIELD_R(u8, DS_ADDR(data_020f88a2), (u32)idxPivot * 4u)] = (srt->flag & SRTFLAG_NEG_C) ? -B : B;
                    res->rot[DS_FIELD_R(u8, DS_ADDR(data_020f88a3), (u32)idxPivot * 4u)] = (srt->flag & SRTFLAG_NEG_D) ? -A : A;
                    p += 4;
                } else {
                    res->rot[0] = srt->m0;
                    res->rot[1] = ((s16 *) p)[0];
                    res->rot[2] = ((s16 *) p)[1];
                    res->rot[3] = ((s16 *) p)[2];
                    res->rot[4] = ((s16 *) p)[3];
                    res->rot[5] = ((s16 *) p)[4];
                    res->rot[6] = ((s16 *) p)[5];
                    res->rot[7] = ((s16 *) p)[6];
                    res->rot[8] = ((s16 *) p)[7];
                    p += 16;
                }
                DS_ICALL(rs->funcJntScale, void (*)(ds_ptr, ds_ptr, ds_ptr, u32), ds_host_to_va(res), ds_host_to_va(p), rs->c, srt->flag);
            }
        }
        rs->pJntAnmResult = ds_host_to_va(res);
    }

    if (!cb_check(rs, &timing, CB_TIMING_B) && !(rs->flag & RSFLAG_NO_GECMD)) {
        DS_ICALL(rs->funcJntMtx, void (*)(ds_ptr), rs->pJntAnmResult);
    }
    rs->pJntAnmResult = 0;

    {
        u32 skip = 0;
        if (timing == CB_TIMING_C) {
            rs->flag &= ~RSFLAG_CB_SKIP;
            DS_ICALL(rs->cbFunc, void (*)(ds_ptr), rs_va);
            skip = rs->flag & RSFLAG_CB_SKIP;
        }
        if (opt == OPT_STORE || opt == OPT_RESTORE_STORE) {
            cmdLen++;
            if (!skip && !(rs->flag & RSFLAG_NO_GECMD)) {
                DS_PTR(u32, arg_va)[0] = DS_FIELD_R(u8, rs->c, 4);
                NNS_G3dGeBufferOP_N(GEOP_MTX_STORE, arg_va, 1);
            }
        }
    }
    {
        u32 arg = DS_FIELD_R(u32, DS_ADDR(data_027e02bc), idx * 4u);
        if (arg) {
            DS_PTR(u32, arg_va)[0] = arg;
            NNS_G3dGeBufferOP_N(GEOP_MTX_STORE, arg_va, 1);
        }
    }
    rs->c = (ds_ptr)((u32)rs->c + cmdLen);
    ds_stack_restore(arg_mark);
}
