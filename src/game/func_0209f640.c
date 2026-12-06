/* Converted from lsw2-cpp (func_0209f640) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v; /* 0x00 */
    u16 a; /* 0x04 */
    u16 b; /* 0x06 */} Slot;

typedef struct {
    s32 f00;             /* 0x00 */
    s32 f04;             /* 0x04 */
    ds_ptr f08; /* 0x08 */
    u8 pad0c[0x74 - 0x0c]; /* 0x0c */
    Slot slots[5];       /* 0x74 */
    s32 f9c;             /* 0x9c */
    s32 fa0;             /* 0xa0 */
    s32 fa4;             /* 0xa4 */
    s32 fa8;             /* 0xa8 */
    u16 fac;             /* 0xac */
    u16 fae;             /* 0xae */
    u16 fb0;             /* 0xb0 */
    u16 fb2;             /* 0xb2 */
    s32 fb4;             /* 0xb4 */
    s32 fb8;             /* 0xb8 */} Obj;

enum {
    RENDER_CTX_OFF = 0x20,  /* ARM r7 + 0x20: render object context */
    SLOT_BASE_OFF  = 0x74,  /* ARM r7 + 0x74: slots */
    SLOT_STRIDE    = 8,     /* ARM r4 lsl #3 */
    ARG_F2         = 2,     /* ARM [r6, #2] */
    ARG_F6         = 6,     /* ARM [r6, #6] */
    ARG_F8         = 8,     /* ARM [r6, #8] */
    BASE_OFFSET_OFF = 0xe,  /* ARM [base, #0xe] */
    BASE_DATA_OFF   = 0xc,  /* ARM [base + off, #0xc] */
};

void func_0209f640(ds_ptr obj_va, s32 arg1, s32 arg2, s32 arg3, u8 arg4) {
    Obj *obj = (obj_va != 0u) ? DS_PTR(Obj, obj_va) : NULL;
    ds_ptr arg1_va = (ds_ptr)arg1;
    ds_ptr render_ctx_va = (ds_ptr)((u32)obj_va + RENDER_CTX_OFF);
    s32 temp_r4;
    ds_ptr base;
    s32 off;

    if (DS_FIELD_R(u16, arg1_va, 0) >= 0x78 && DS_FIELD_R(u16, arg1_va, 0) <= 0xa0) {
        ds_ptr slot_va;

        temp_r4 = 3;
        if (DS_FIELD_R(u16, arg1_va, 0) < 0x8a) {
            temp_r4 = 2;
        } else if (DS_FIELD_R(u16, arg1_va, 0) >= 0x9c) {
            temp_r4 = 4;
        }
        slot_va = (ds_ptr)((u32)obj_va + SLOT_BASE_OFF + (u32)temp_r4 * SLOT_STRIDE);
        if (DS_FIELD_R(ds_ptr, slot_va, 0) != 0) {
            NNS_G3dRenderObjRemoveAnmObj(render_ctx_va, DS_FIELD_R(s32, slot_va, 0));
        }
        base = obj->f08;
        off  = DS_FIELD_R(s32, base, (u32)DS_FIELD_R(u16, base, BASE_OFFSET_OFF) + BASE_DATA_OFF);
        if (func_0209f1b0(slot_va, DS_FIELD_R(u16, arg1_va, ARG_F2),
                         (s32)((u32)base + (u32)off), (u8)arg2, arg4, 0) == 0) {
            return;
        }
        func_020c3af4((s32)((u32)obj_va + RENDER_CTX_OFF), DS_FIELD_R(s32, slot_va, 0));
        return;
    }
    if (arg3 == 0 && DS_FIELD_R(u16, arg1_va, 0) == obj->fae) {
        u32 flag = (u32)((u32)obj->slots[0].b << 0x1c) >> 0x1f;

        if (arg4 == (flag == 1 ? 1 : 0)) {
            obj->slots[0].b = (u16)((obj->slots[0].b & ~1) | 1);
            obj->slots[0].b = (u16)(obj->slots[0].b & ~2);
            return;
        }
    }
    func_0209f844((s32)obj_va);
    obj->f9c = arg1;
    obj->fae = DS_FIELD_R(u16, arg1_va, 0);
    if (DS_FIELD_R(u16, arg1_va, ARG_F8) != 0xffff) {
        obj->fb4 = (s32)func_02061194(DS_ADDR(data_027e03a0), (u32)DS_FIELD_R(u16, arg1_va, ARG_F8),
                                      (ds_ptr)((u32)obj_va + 0xb8));
    }
    if (DS_FIELD_R(u16, arg1_va, ARG_F6) != 0xffff) {
        obj->fa0 = (s32)func_0205ab1c(DS_FIELD_R(u16, arg1_va, ARG_F6));
    }
    obj->fb2 = (u16)(obj->fb2 & ~4);
    obj->fb2 = (u16)(obj->fb2 & ~8);
    obj->fb2 = (u16)(obj->fb2 & ~0x10);
    obj->fb2 = (u16)(obj->fb2 & ~0x20);
    obj->fb2 = (u16)(obj->fb2 & ~0x40);
    obj->fb2 = (u16)(obj->fb2 & ~0x80);
    base = obj->f08;
    off  = DS_FIELD_R(s32, base, (u32)DS_FIELD_R(u16, base, BASE_OFFSET_OFF) + BASE_DATA_OFF);
    if (func_0209f1b0((ds_ptr)((u32)obj_va + SLOT_BASE_OFF), DS_FIELD_R(u16, arg1_va, ARG_F2),
                     (s32)((u32)base + (u32)off), (u8)arg2, arg4, 1) == 0) {
        return;
    }
    if (obj->slots[1].v == obj->slots[0].v) {
        return;
    }
    func_020c3af4((s32)render_ctx_va, obj->slots[0].v);
}
