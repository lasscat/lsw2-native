/* Converted from lsw2-cpp (func_02061f40) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02061f40 (0x108 bytes).
 *
 * The function fills a 0x2c byte object (the caller allocates 44 bytes with
 * func_0205e80c(44,3,4)) and bumps the byte counter DS_GLOBAL(u8, data_021042c4).
 */

/* Vector with the copy assignment operator of the original class: the
 * self check is what the ROM shows as "cmp / beq" around the three word
 * copies. Lowered to a plain C struct; the original vtables stay in the ROM data. */
typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec361F40;

typedef struct {
    u32 ptr; /* 0x00 */
    u16 a;   /* 0x04 */
    u16 b;   /* 0x06 */
    u32 c;   /* 0x08 */
    u16 d;   /* 0x0c */
    u8 e;    /* 0x0e */
    Vec361F40 v1; /* 0x10 */
    Vec361F40 v2; /* 0x1c */
    u32 f;   /* 0x28 */
} Obj61F40;

// Partial interface of the global object whose vtable slot 0x08 is used.
/* Lowered decl-only C++ vtable class Global61F40 to DS_VCALL */

// The result (the object pointer) is returned in r0; the caller ignores it.
ds_ptr func_02061f40(ds_ptr obj_va, u32 p, u16 x, u16 y, u32 z) {
    Obj61F40 *obj = (obj_va != 0u) ? DS_PTR(Obj61F40, obj_va) : NULL;
    obj->v1.x = 0;
    obj->v1.y = 0;
    obj->v1.z = 0;
    obj->v2.x = 0;
    obj->v2.y = 0;
    obj->v2.z = 0;
    obj->f    = 0;

    if (DS_GLOBAL(u8, data_021042c4) > 100u) {
        return obj_va;
    }

    obj->d   = y;
    obj->c   = z;
    obj->a   = x;
    obj->b   = 0;
    obj->ptr = p;
    obj->e   = 0;

    {
        Vec361F40 tmp;
        Vec361F40 *t = &tmp;
        tmp.x        = 0;
        tmp.y        = 0;
        tmp.z        = 0;
        if (&obj->v1 != t) {
            obj->v1.x = t->x;
            obj->v1.y = t->y;
            obj->v1.z = t->z;
        }
    }

    {
        Vec361F40 *q = DS_PTR(Vec361F40, DS_FIELD_R(u32, obj_va, 0x00u) + (u32) DS_FIELD_R(u16, obj_va, 0x06u) * 0x2cu);
        if (&obj->v2 != q) {
            obj->v2.x = q->x;
            obj->v2.y = q->y;
            obj->v2.z = q->z;
        }
    }

    /* ldr r2,[r0,#0] / ldr r2,[r2,#8] / blx r2 - slot 0x08, this=global. */
    DS_VCALL(DS_ADDR(data_027e03a0), 0x08u, void (*)(ds_ptr, ds_ptr), DS_ADDR(data_027e03a0), obj_va);
    func_02055700(DS_ADDR(data_027e0410), obj_va);
    DS_GLOBAL(u8, data_021042c4)++;
    return obj_va;
}
