/* Converted from lsw2-cpp (func_0200cef4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * ARM evidence (frozen objdump, func_0200cef4+0x00..0x320):
 *   push {r4,r5,r6,lr}; sub sp,sp,#16; mov r4,r0 (self)
 *   ldrb r0,[r4,#0x1c1]; cmp #0; popne -> early return when +0x1c1 set
 *   ldr r0,[pc,#736] @0x304 = data_02106d90; ldr r0,[r0,#0xad0]; ldr r0,[r0,#16]
 *   cmp r0,#0; ldrbne r1,[r4,#0x1c0]; cmpne r1,#0; beq @0x44
 *   ldr r1,[r4,#0x1bc]; and r1,r1,#0xff; bl func_0209d0e0(counters, r1)
 *   @0x44: r0=self, r1=0x35, r2=0, r3=1, [sp]=0;
 *          ldr r5,[self]; ldr r5,[r5,#0x24]; blx r5 (vtable slot 0x24)
 *   strb #1,[self,#0x1c1]; strb #2,[self,#0x1c6]
 *   func_020b9584(0x43, self+0xb0)
 *   pos = ldr words [self+0xb0/+0xb4/+0xb8] -> str [sp,#4/#8/#12]
 *   three times: p=func_0205e80c(0x3a0,3,4); movs rX,p; beq skip;
 *                p=func_020bbfe8(p) -> a=r4, b=r5, c=r6
 *   func_020bbeb0(a, func_0205ab44(0x8a4)); func_020bbf78(a,0x8a8,func_0205ab58(0x8a8),0)
 *   func_020bbeb0(b, func_0205ab44(0x8b8)); func_020bbf78(b,0x8a9,func_0205ab58(0x8a9),0)
 *   func_020bbeb0(c, func_0205ab44(0x8b5)); func_020bbf78(c,0x8b3,func_0205ab58(0x8b3),0)
 *   place(each): cmp [obj+0x24/0x28/0x2c] vs [sp+4/+8/+12]; if differ:
 *     guard &pos != &obj+0x24; copy three words; strb #1,[obj,#0x45]
 *     func_020bc4cc(obj,1); ldr r1,[obj,#0x384]; orr r1,#0x80000000; str [obj,#0x384]
 *     when equal: beq past the whole block (no func_020bc4cc, no 0x384 store)
 *
 * Literal pool: data_02106d90 @0x304 (rtype2, verified); 0x8a4 @0x308,
 * 0x8a8 @0x30c, 0x8b8 @0x310, 0x8a9 @0x314, 0x8b5 @0x318, 0x8b3 @0x31c.
 * Immediates from arm.txt: 0x3a0/0x43 (mov), 0x35/0x3/0x4, 0x1/0x2/0x45,
 * 0x24/0x28/0x2c/0xb0/0xb4/0xb8/0x1bc/0x1c0/0x1c1/0x1c6/0x384/0xad0/0x10,
 * and 0x80000000 (orr). Load widths: byte (0x1c1,0x1c0,0x45), word (all
 * vectors/counters/pointers/0x384). No MMIO.
 */
typedef struct Vec3 {
    s32 x, y, z;
} Vec3;

/* func_0205e80c(0x3a0,3,4) then func_020bbfe8 when the allocation succeeded. */
static inline ds_ptr make_obj(void) {
    ds_ptr o = func_0205e80c(0x3a0u, 3u, 4);
    if (o != 0u) {
        o = func_020bbfe8(o);
    }
    return o;
}

/* Move spawned object to pos; ARM runs func_020bc4cc and the 0x384 top-bit
 * store ONLY in the position-changed branch (the `beq` skips both). */
static inline void place(ds_ptr o, const Vec3 *pos) {
    /* Inlined vec_ne_ds: ldreq chain at 0x188..0x1ac, word fields 0x24/0x28/0x2c. */
    if (!(DS_FIELD_R(s32, o, 0x24) == pos->x &&
          DS_FIELD_R(s32, o, 0x28) == pos->y &&
          DS_FIELD_R(s32, o, 0x2c) == pos->z)) {
        /* Inlined vec_set_ds: str r0/r1/r0 -> [obj+0x24/0x28/0x2c],
         * with the d != s self-assignment guard from ARM cmp at 0x1b0. */
        Vec3 *d = DS_FIELD_PTR(Vec3, o, 0x24);
        if (d != pos) {
            DS_FIELD_W(s32, o, 0x24, pos->x);
            DS_FIELD_W(s32, o, 0x28, pos->y);
            DS_FIELD_W(s32, o, 0x2c, pos->z);
        }
        DS_FIELD_W(u8, o, 0x45, 1);
        func_020bc4cc(o, 1);
        DS_FIELD_W(s32, o, 0x384,
                   (s32) (DS_FIELD_R(u32, o, 0x384) | 0x80000000u));
    }
}

void func_0200cef4(ds_ptr self) {
    Vec3 pos;
    ds_ptr a, b, c;
    s32 counters;

    if (DS_FIELD_R(u8, self, 0x1c1) != 0u) {
        return;
    }
    counters = DS_FIELD_R(s32,
                          DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xad0),
                          0x10);
    if (counters != 0 && DS_FIELD_R(u8, self, 0x1c0) != 0u) {
        func_0209d0e0(counters, DS_FIELD_R(s32, self, 0x1bc) & 0xff);
    }
    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32),
             self, 0x35, 0, 1, 0);
    DS_FIELD_W(u8, self, 0x1c1, 1);
    DS_FIELD_W(u8, self, 0x1c6, 2);
    func_020b9584(0x43, self + 0xb0u);
    pos.x = DS_FIELD_R(s32, self, 0xb0);
    pos.y = DS_FIELD_R(s32, self, 0xb4);
    pos.z = DS_FIELD_R(s32, self, 0xb8);

    a = make_obj();
    b = make_obj();
    c = make_obj();
    func_020bbeb0(a, func_0205ab44(0x8a4u));
    func_020bbf78(a, 0x8a8, (s32) func_0205ab58(0x8a8u), 0);
    func_020bbeb0(b, func_0205ab44(0x8b8u));
    func_020bbf78(b, 0x8a9, (s32) func_0205ab58(0x8a9u), 0);
    func_020bbeb0(c, func_0205ab44(0x8b5u));
    func_020bbf78(c, 0x8b3, (s32) func_0205ab58(0x8b3u), 0);

    place(a, &pos);
    place(b, &pos);
    place(c, &pos);
}
