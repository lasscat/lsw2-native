/* Converted from lsw2-cpp (func_0206b934) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Obj byte offsets (ARM: strh/ldrh/ldr [self,#...]). */
enum {
    OBJ_POSX = 0x44,
    OBJ_POSY = 0x48,
    OBJ_SUB54 = 0x54,
    OBJ_STATE = 0x60,
    OBJ_F64 = 0x64,
    OBJ_F68 = 0x68,
    OBJ_F6C = 0x6c,
    OBJ_F70 = 0x70,
    OBJ_FLAGS = 0x880,
    OBJ_F82 = 0x882,
    OBJ_F84 = 0x884,
    OBJ_F86 = 0x886,
    OBJ_F8C = 0x88c,
    OBJ_F8E = 0x88e,
    OBJ_F90 = 0x890,
    OBJ_SLOT_STRIDE = 0x20,
    OBJ_SLOT_OBJ = 0x00,
    OBJ_SLOT_F18 = 0x18,
    OBJ_SLOT_F1A = 0x1a,
    OBJ_SLOT_F1C = 0x1c
};

/* Bits of the u16 flags word at Obj+0x80 (ARM bic/orr masks). */
enum {
    FLAG_F0  = 1u << 0,
    FLAG_F1  = 1u << 1,
    FLAG_F2  = 1u << 2,
    FLAG_F3  = 1u << 3,
    FLAG_F4  = 1u << 4,
    FLAG_F5  = 1u << 5,
    FLAG_F6  = 1u << 6,
    FLAG_F7  = 1u << 7,
    FLAG_F8  = 1u << 8,
    FLAG_F9  = 1u << 9,
    FLAG_F10 = 1u << 10
};

/* One DS-arena block mirroring the original 0x40-byte frame:
 * pos (Vec2) at +0x00, vec (Vec2) at +0x08, local[12] at +0x10. */
enum {
    LOC_POS   = 0x00,
    LOC_VEC   = 0x08,
    LOC_LOCAL = 0x10,
    LOC_SIZE  = 0x40
};

void func_0206b934(ds_ptr self, s32 index, s32 a2, s32 a3, s32 a4, s32 a5) {
    ds_ptr mark;
    ds_ptr loc;
    ds_ptr slot;
    ds_ptr obj;
    ds_ptr pp;
    ds_ptr vt;
    ds_ptr sub54_va;
    u16 flags;
    u32 gate;
    s32 r;
    s32 v;

    mark     = ds_stack_mark();
    loc      = ds_stack_alloc(LOC_SIZE);
    slot     = self + (u32) index * (u32) OBJ_SLOT_STRIDE;
    sub54_va = self + OBJ_SUB54;

    /* Header fields (strh r2/r3,[r0,#140/142]; a4/a5 from [sp,#80/84]). */
    DS_FIELD_W(u16, self, OBJ_F8C, (u16) a2);
    DS_FIELD_W(u16, self, OBJ_F8E, (u16) a3);
    DS_FIELD_W(u16, self, OBJ_F84, (u16) a4);
    DS_FIELD_W(u16, self, OBJ_F90, (u16) a5);
    DS_FIELD_W(u16, slot, OBJ_SLOT_F18, 0);
    DS_FIELD_W(u16, slot, OBJ_SLOT_F1C, 0);
    DS_FIELD_W(u16, slot, OBJ_SLOT_F1A, 0);

    /* *data_027e02a8 & 0x30 -> state = 1; f10 = (index != 0); return. */
    gate = DS_GLOBAL(s32, data_027e02a8);
    if ((gate & 0x30u) != 0) {
        flags = DS_FIELD_R(u16, self, OBJ_FLAGS);
        flags = (u16) ((flags & (u16) ~FLAG_F10) |
                       (u16) ((index != 0 ? 1u : 0u) << 10));
        DS_FIELD_W(u16, self, OBJ_FLAGS, flags);
        DS_FIELD_W(s32, self, OBJ_STATE, 1);
        ds_stack_restore(mark);
        return;
    }

    /* f9 = (*data_027e02a8 & 3) != 0. */
    flags = DS_FIELD_R(u16, self, OBJ_FLAGS);
    flags = (u16) ((flags & (u16) ~FLAG_F9) |
                   (u16) (((gate & 3u) != 0 ? 1u : 0u) << 9));
    DS_FIELD_W(u16, self, OBJ_FLAGS, flags);

    /* pp = *data_02107864; f5 = func_0206af20(pp) != 0; on true, aecc(pp)
     * (ldr r0,[r4] then bl func_0206af20 / func_0206aecc). */
    pp = DS_FIELD_R(ds_ptr, DS_ADDR(data_02107864), 0);
    if (func_0206af20(pp) != 0) {
        func_0206aecc(pp);
        r = 1;
    } else {
        r = 0;
    }
    flags = DS_FIELD_R(u16, self, OBJ_FLAGS);
    flags = (u16) ((flags & (u16) ~FLAG_F5) | (u32) r << 5);
    DS_FIELD_W(u16, self, OBJ_FLAGS, flags);

    /* ARM: obj=[slot+0]; r3=[obj]; r3=[r3]; blx r3 with (obj, 1, -1).
     * vcall_slots is empty, so read the vtable and slot explicitly with
     * DS_FIELD_R and dispatch with DS_ICALL (no unevidenced vcall slot). */
    obj = DS_FIELD_R(ds_ptr, slot, OBJ_SLOT_OBJ);
    if (obj != 0) {
        vt = DS_FIELD_R(ds_ptr, obj, 0);
        DS_ICALL(DS_FIELD_R(ds_ptr, vt, 0), void (*)(ds_ptr, s32, s32), obj, 1, -1);
    }

    func_0206d0a8(self, index);

    /* f3 = func_02053940(&sub54) bit 0 (lsl #31 / lsr #28 -> bit 3). */
    r = func_02053940(sub54_va);
    flags = DS_FIELD_R(u16, self, OBJ_FLAGS);
    flags = (u16) ((flags & (u16) ~FLAG_F3) | (u16) ((r & 1) << 3));
    DS_FIELD_W(u16, self, OBJ_FLAGS, flags);

    /* func_02053aac(pos, (s32) sub54_va); pos.x/y -> Obj+0x44/+0x48. */
    func_02053aac(loc + LOC_POS, (s32) sub54_va);
    DS_FIELD_W(s32, self, OBJ_POSX, DS_FIELD_R(s32, loc, LOC_POS + 0));
    DS_FIELD_W(s32, self, OBJ_POSY, DS_FIELD_R(s32, loc, LOC_POS + 4));

    func_020536a8(sub54_va, 0);
    r = DS_FIELD_R(s32, self, OBJ_SUB54);
    func_02053d90(DS_ADDR(data_02101b78) + (u32) r * 0x20u);
    func_0206ce44(self);

    func_0206549c(loc + LOC_LOCAL);
    func_02065600(loc + LOC_LOCAL, 3);
    func_0206574c(loc + LOC_LOCAL, 0, -1);
    func_0206bc7c(self, loc + LOC_LOCAL);

    /* f84 != 4 && !f9 -> func_0206d00c((s32) self, 1). */
    if (DS_FIELD_R(u16, self, OBJ_F84) != 4 &&
        (DS_FIELD_R(u16, self, OBJ_FLAGS) & FLAG_F9) == 0) {
        func_0206d00c((s32) self, 1);
    }

    /* state=2; f86=3; f6c=-1; clear f0/f4/f2/f6/f7/f8. */
    DS_FIELD_W(s32, self, OBJ_STATE, 2);
    DS_FIELD_W(u16, self, OBJ_F86, 3);
    DS_FIELD_W(s32, self, OBJ_F6C, -1);
    flags = DS_FIELD_R(u16, self, OBJ_FLAGS);
    flags &= (u16) ~ (FLAG_F0 | FLAG_F4 | FLAG_F2 | FLAG_F6 | FLAG_F7 | FLAG_F8);
    DS_FIELD_W(u16, self, OBJ_FLAGS, flags);

    /* f1 = !(func_0205d088(base,1) || func_0205d088(base,2)) - keep the
     * original short-circuit control-flow shape of the source. */
    flags = DS_FIELD_R(u16, self, OBJ_FLAGS);
    flags = (u16) ((flags & (u16) ~FLAG_F1) |
                   (u16) ((!(game_input_is_any_held((s32) DS_ADDR(data_021027f8), 1u) ||
                             game_input_is_any_held((s32) DS_ADDR(data_021027f8), 2u))) ? 1u : 0u) << 1);
    DS_FIELD_W(u16, self, OBJ_FLAGS, flags);

    if (DS_FIELD_R(u16, self, OBJ_F84) < 3) {
        DS_FIELD_W(u16, self, OBJ_F82, 0);
    } else {
        DS_FIELD_W(u16, self, OBJ_F82, 0x5a);
    }

    /* f68 = f64*4 - 0x60; if (a5 == 1) f68 = f64*8 - 0xb4 and set f8. */
    DS_FIELD_W(s32, self, OBJ_F68, DS_FIELD_R(s32, self, OBJ_F64) * 4 - 0x60);
    if (a5 == 1) {
        DS_FIELD_W(s32, self, OBJ_F68, DS_FIELD_R(s32, self, OBJ_F64) * 8 - 0xb4);
        flags = DS_FIELD_R(u16, self, OBJ_FLAGS);
        flags |= FLAG_F8;
        DS_FIELD_W(u16, self, OBJ_FLAGS, flags);
    }

    /* vec = { (f70 >> 1) - 0x80, f68 } << 12; func_020536ec((s32) sub54_va, vec). */
    v = DS_FIELD_R(s32, self, OBJ_F70) >> 1;
    DS_FIELD_W(s32, loc, LOC_VEC + 0, (v - 0x80) << 12);
    DS_FIELD_W(s32, loc, LOC_VEC + 4, DS_FIELD_R(s32, self, OBJ_F68) << 12);
    func_020536ec((s32) sub54_va, loc + LOC_VEC);

    func_020536a8(sub54_va, 1);
    func_020654a8((s32) (loc + LOC_LOCAL));

    ds_stack_restore(mark);
}
