/* Converted from lsw2-cpp (func_0208d294) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Partial interface: unknown virtuals retain their observed vtable slots.
 * Lowered decl-only C++ vtable class Owner8D294 to DS_VCALL. */

/* Twelve-byte sub object copied from the third argument. */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Sub8D294;

/* The object created by the function. */
typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    Sub8D294 f0c;
    s32 f18;
    u16 f1c;
    u16 f1e;
    u8 f20;
    u8 f21;
    u8 f22;
    u8 f23;
    u8 f24;
    u8 pad[3];
} Object8D294;

u8 func_0208d294(ds_ptr self, u32 a1, ds_ptr a2, u16 a3, u16 a4, u8 a5, u8 a6, u8 a7, u8 a8) {
    ds_ptr obj = func_0205e80c(0x28u, 3u, 4);

    if (obj != 0) {
        DS_FIELD_W(u32, obj, 0x00, 0);
        DS_FIELD_W(u32, obj, 0x04, 0);
        DS_FIELD_W(u32, obj, 0x08, 0);
        DS_FIELD_W(u32, obj, 0x0c, 0);
        DS_FIELD_W(u32, obj, 0x10, 0);
        DS_FIELD_W(u32, obj, 0x14, 0);
    }

    DS_FIELD_W(u32, obj, 0x18, a1);
    DS_FIELD_W(u16, obj, 0x1c, a3);
    DS_FIELD_W(u16, obj, 0x1e, a4);
    DS_FIELD_W(u8, obj, 0x20, a5);
    DS_FIELD_W(u8, obj, 0x21, a6);
    DS_FIELD_W(u8, obj, 0x22, a7);
    DS_FIELD_W(u8, obj, 0x23, a8);

    /* inlined Sub8D294 assignment: keep the ARM self-assignment guard
     * (cmp r0, r5 / beq) and the three word copies at 0x0c/0x10/0x14. */
    {
        Sub8D294 *dst = DS_FIELD_PTR(Sub8D294, obj, 0x0c);
        Sub8D294 *src = DS_PTR(Sub8D294, a2);

        if (dst != src) {
            dst->f0 = src->f0;
            dst->f4 = src->f4;
            dst->f8 = src->f8;
        }
    }

    DS_FIELD_W(u8, self, 0x39, (u8) (DS_FIELD_R(u8, self, 0x39) + 1u));
    DS_FIELD_W(u8, obj, 0x24, DS_FIELD_R(u8, self, 0x39));

    DS_VCALL(self, 0x08u, void (*)(ds_ptr, ds_ptr), self, obj);
    return DS_FIELD_R(u8, obj, 0x24);
}
