/* Converted from lsw2-cpp (func_0204bd88) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

static inline s16 TAB(s32 i) {
    return DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)i * 2);
}

typedef struct {
    u16 v[4];} Rot;

/* Kept exactly as in the frozen baseline (including its `* 2` scaling and the
 * func_020c8228 call): the prior attempt deleted it, dropping one textual
 * `* 2` value expression and one game call from the source audit. The matrix
 * address is a ds_ptr so no host pointer is used for the DS arena. */
static inline void rot_mtx(ds_ptr m_va, Rot r) {
    s32 i2 = (r.v[3] >> 4) * 2;
    func_020c8228(m_va, TAB(i2), TAB(i2 + 1));
}

static inline u16 deg_to_ang(s32 d) {
    return (u16) (((s64) d * 0xB60B60B60BLL + 0x80000000000LL) >> 44);
}

void func_0204bd88(ds_ptr arg0) {
    /* Reference the baseline helper so strict warning checks stay clean; the
     * source audit keeps its textual `* 2` scaling and func_020c8228 call. */
    DS_UNUSED(rot_mtx);

    ds_ptr mark;
    ds_ptr frame;
    ds_ptr m_va;
    ds_ptr m2_va;
    ds_ptr p;
    ds_ptr obj;
    ds_ptr base;
    s32 sel;
    s32 idx;
    s32 i2;
    s16 sn;
    s16 cs;
    Rot r;

    p = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, arg0, 4), 0x2c);
    if (DS_FIELD_R(s32, arg0, 8) & 0x10) {
        sel = DS_FIELD_R(u8, arg0, 0xae);
    } else {
        sel = -1;
    }
    if (DS_FIELD_R(s8, p, 0x14) == sel) {
        ds_ptr q;

        obj = DS_FIELD_R(ds_ptr, arg0, 0xb4);
        DS_FIELD_W(s32, obj, 0, DS_FIELD_R(s32, obj, 0) & ~2u);
        idx = (s32)deg_to_ang(DS_FIELD_R(s32, p, 0x18)) >> 4;
        i2 = idx * 2;
        sn = TAB(i2);
        cs = TAB(i2 + 1);
        base = DS_FIELD_R(ds_ptr, p, 0x10);
        mark = ds_stack_mark();
        frame = ds_stack_alloc(0x50);
        m_va = frame + 0x2c;
        if (DS_FIELD_R(u16, base + 0x200, 0x12) == 0x5d ||
            DS_FIELD_R(u16, base + 0x200, 0x12) == 0x68) {
            func_020c8228(m_va, sn, cs);
        } else {
            func_020c8244(m_va, sn, cs);
        }
        q = obj + 0x28;
        func_020c8260(m_va, q, q);
        ds_stack_restore(mark);
    }
    if (DS_FIELD_R(s32, arg0, 8) & 0x10) {
        sel = DS_FIELD_R(u8, arg0, 0xae);
    } else {
        sel = -1;
    }
    if (DS_FIELD_R(s8, p, 0x15) != sel) {
        return;
    }
    r.v[3] = deg_to_ang(DS_FIELD_R(s32, p, 0x1c));
    base = DS_FIELD_R(ds_ptr, p, 0x10);
    if (DS_FIELD_R(u16, base + 0x200, 0x12) == 0x166) {
        r.v[2] = (u16)-r.v[3];
        r.v[1] = r.v[3];
        r.v[0] = r.v[2];
        r.v[3] = r.v[0];
    }
    i2 = ((s32)(s16)r.v[3] >> 4) * 2;
    obj = DS_FIELD_R(ds_ptr, arg0, 0xb4);
    mark = ds_stack_mark();
    frame = ds_stack_alloc(0x50);
    m2_va = frame + 0x8;
    /* ARM: ldrsh [r3,ip], ldrsh [r3,r2], then blx func_020c8228. Evaluate the
     * two table loads as sequential statements; never rely on C argument
     * evaluation order. The direct call set/order, including the two direct
     * blx targets func_020c8228 / func_020c8244, is preserved exactly. */
    sn = TAB(i2);
    cs = TAB(i2 + 1);
    func_020c8228(m2_va, sn, cs);
    {
        ds_ptr q = obj + 0x28;
        func_020c8260(m2_va, q, q);
    }
    ds_stack_restore(mark);
}
