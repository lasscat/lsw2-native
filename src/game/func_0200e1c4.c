/* Converted from lsw2-cpp (func_0200e1c4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Byte offsets inside Obj (ARM: ldrb/ldrh/ldr [r4,#...], r4 = self). */
enum {
    OBJ_F30  = 0x030,
    OBJ_FB0X = 0x0b0,
    OBJ_FB0Y = 0x0b4,
    OBJ_FB0Z = 0x0b8,
    OBJ_F5D2 = 0x5d2,
    OBJ_F5DA = 0x5da,
    OBJ_F6AC = 0x6ac,
    OBJ_F6B4 = 0x6b4,
    OBJ_F6BB = 0x6bb,
    OBJ_F6C1 = 0x6c1,
    OBJ_F6C2 = 0x6c2,
    OBJ_F6C3 = 0x6c3,
    OBJ_F6C4 = 0x6c4,
    OBJ_F6EA = 0x6ea
};

/* Offset inside the object reached through f6ac (ARM: ldr r1,[f6ac,#404]). */
enum { OTHER_FLAGS = 0x194 };

/* 0x24-byte rows of the four read-only tables (data_020f6bab/bac/bc0/bc2). */
typedef struct {
    u8 v;
    u8 pad[0x23];
} Row8;

typedef struct {
    u16 v;
    u8 pad[0x22];
} Row16;

DS_STATIC_ASSERT(sizeof(Row8) == 0x24, "Row8 stride must be 0x24");
DS_STATIC_ASSERT(sizeof(Row16) == 0x24, "Row16 stride must be 0x24");

/* Local DS-arena block: out_a(+0), out_b(+4), out_c(+8), pos(+12). */
enum {
    LOC_OUT_A = 0x00,
    LOC_OUT_B = 0x04,
    LOC_OUT_C = 0x08,
    LOC_POS   = 0x0c,
    LOC_SIZE  = 0x18
};

/* Steps: count down f6c1; when f6ea is 0x47, clear f6c2 unless flag 0x800 is set
 * in the DS_ADDR(data_021027f8) record chosen by f5da. Flag bit 1 in f6c4 skips the
 * body; bit 2 (without bit 4) only calls func_020049cc when f5d2 has 0x800. If the
 * row's first column is 1 and the 0x800 flag stays set while f6ea is 0x47, f6c2
 * counts up and at 10 calls func_02004b78(self,0x28), func_02004758 and resets it.
 * Otherwise, with 0x800 in f5d2 and the row column equal to 1, func_02007914 fills
 * three outputs: a nonzero second output calls func_02004b78(self,10); else, once
 * f6c1 reaches 0, values 0x54..0x63 in f6bb call func_02010c6c with a position
 * (fb0, or the Vec3 at f30 + 4) and the slot-0x44 virtual result, other values call
 * func_02005854 with 5 (and 4 when the row's halfword has 0x20), and f6c1 is
 * reloaded from the row. With bit 1 of f5d2 instead, func_02004908 runs unless
 * f6ac has any of 0x1400700 set or f6c4 has bit 4. func_02004758 always ends it.
 */
void func_0200e1c4(ds_ptr self) {
    u8 flags;
    u8 idx;
    u8 f6bb;
    u8 ctr;
    u16 f5d2;
    u16 f6ea;
    ds_ptr other;
    ds_ptr mark;
    ds_ptr loc;

    mark = ds_stack_mark();
    loc  = ds_stack_alloc(LOC_SIZE);

    /* f6c1 countdown (ldrb [r4,#1729]; subne; strbne). */
    ctr = DS_FIELD_R(u8, self, OBJ_F6C1);
    if (ctr != 0) {
        DS_FIELD_W(u8, self, OBJ_F6C1, (u8)(ctr - 1));
    }

    /* f6ea == 0x47 -> check the 0x800 mask and clear f6c2 on failure. */
    f6ea = DS_FIELD_R(u16, self, OBJ_F6EA);
    if (f6ea == 0x47) {
        if (game_input_is_held((s32)DS_ADDR(data_021027f8), 0x800,
                          (s32)DS_FIELD_R(u8, self, OBJ_F5DA)) == 0) {
            DS_FIELD_W(u8, self, OBJ_F6C2, 0);
        }
    }

    flags = DS_FIELD_R(u8, self, OBJ_F6C4);
    if ((flags & 1u) != 0) {
        goto done;
    }
    if ((flags & 4u) == 0 && (flags & 2u) != 0) {
        f5d2 = DS_FIELD_R(u16, self, OBJ_F5D2);
        if ((f5d2 & 0x800u) != 0) {
            func_020049cc(self, 0);
        }
        goto done;
    }

    idx = DS_FIELD_R(u8, self, OBJ_F6C3);
    if (DS_PTR(Row8, DS_ADDR(data_020f6bab))[idx].v == 1 &&
        f6ea == 0x47 &&
        game_input_is_held((s32)DS_ADDR(data_021027f8), 0x800,
                      (s32)DS_FIELD_R(u8, self, OBJ_F5DA)) != 0) {
        ctr = (u8)(DS_FIELD_R(u8, self, OBJ_F6C2) + 1);
        DS_FIELD_W(u8, self, OBJ_F6C2, ctr);
        if (ctr >= 10) {
            func_02004b78(self, 0x28);
            func_02004758(self);
            DS_FIELD_W(u8, self, OBJ_F6C2, 0);
            ds_stack_restore(mark);
            return;
        }
    }

    f5d2 = DS_FIELD_R(u16, self, OBJ_F5D2);
    if ((f5d2 & 0x800u) != 0) {
        if (DS_PTR(Row8, DS_ADDR(data_020f6bab))[idx].v == 1) {
            s32 out_b;
            s32 out_c;
            s32 slot44_result;

            /* func_02007914(self, (s32)(u16)f6b4, 0, 3, &out_c, &out_b, &out_a)
             * (the three outputs live in the DS-arena block). */
            DS_FIELD_W(s32, loc, LOC_OUT_A, 0);
            DS_FIELD_W(s32, loc, LOC_OUT_B, 0);
            DS_FIELD_W(s32, loc, LOC_OUT_C, 0);
            func_02007914(self, (s32)DS_FIELD_R(u16, self, OBJ_F6B4), 0, 3,
                          loc + LOC_OUT_C, loc + LOC_OUT_B, loc + LOC_OUT_A);
            out_b = DS_FIELD_R(s32, loc, LOC_OUT_B);
            out_c = DS_FIELD_R(s32, loc, LOC_OUT_C);

            if (out_b != 0) {
                func_02004b78(self, 10);
            } else if (DS_FIELD_R(u8, self, OBJ_F6C1) == 0) {
                f6bb = DS_FIELD_R(u8, self, OBJ_F6BB);
                if (f6bb >= 0x54 && f6bb <= 0x63) {
                    /* pos = fb0; if (f30 != NULL) pos = *(Vec3 *)((u8 *)f30 + 4). */
                    DS_FIELD_W(s32, loc, LOC_POS + 0, DS_FIELD_R(s32, self, OBJ_FB0X));
                    DS_FIELD_W(s32, loc, LOC_POS + 4, DS_FIELD_R(s32, self, OBJ_FB0Y));
                    DS_FIELD_W(s32, loc, LOC_POS + 8, DS_FIELD_R(s32, self, OBJ_FB0Z));
                    other = DS_FIELD_R(ds_ptr, self, OBJ_F30);
                    if (other != 0) {
                        DS_FIELD_W(s32, loc, LOC_POS + 0, DS_FIELD_R(s32, other, 4));
                        DS_FIELD_W(s32, loc, LOC_POS + 4, DS_FIELD_R(s32, other, 8));
                        DS_FIELD_W(s32, loc, LOC_POS + 8, DS_FIELD_R(s32, other, 12));
                    }
                    /* ldr r1,[vtable,#68] (slot 0x44) then msr SP_hyp == blx r1. */
                    slot44_result = DS_VCALL(self, 0x44u, s32 (*)(ds_ptr), self);
                    func_02010c6c(self,
                                  (s32)DS_PTR(Row8, DS_ADDR(data_020f6bac))[idx].v,
                                  0, slot44_result,
                                  (s32)DS_FIELD_R(u8, self, OBJ_F5DA),
                                  loc + LOC_POS, out_c, 0);
                } else {
                    s32 col = (s32)DS_PTR(Row8, DS_ADDR(data_020f6bac))[idx].v;
                    func_02005854(self, (u8)col, 0, 5, out_c);
                    if ((DS_PTR(Row16, DS_ADDR(data_020f6bc2))[idx].v & 0x20u) != 0) {
                        func_02005854(self, (u8)col, 0, 4, out_c);
                    }
                }
                DS_FIELD_W(u8, self, OBJ_F6C1,
                           DS_PTR(Row8, DS_ADDR(data_020f6bc0))[idx].v);
            }
        }
    } else if ((f5d2 & 1u) != 0) {
        other = DS_FIELD_R(ds_ptr, self, OBJ_F6AC);
        if (other == 0 || (DS_FIELD_R(u32, other, OTHER_FLAGS) & 0x1400700u) == 0) {
            if ((DS_FIELD_R(u8, self, OBJ_F6C4) & 4u) == 0) {
                func_02004908(self, 0);
            }
        }
    }

done:
    func_02004758(self);
    ds_stack_restore(mark);
}
