/* Converted from lsw2-cpp (func_02094b30) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;
typedef struct {
    u8 pad[0xc];
    s32 x;
    s32 y;
    s32 z;
    u8 pad2[8];
    u16 flags;
    u8 b22;} Cmd;

void func_02094b30(ds_ptr self, ds_ptr pos_va, ds_ptr src_va) {
    Vec3 *pos = (pos_va != 0u) ? DS_PTR(Vec3, pos_va) : NULL;
    Vec3 *src = (src_va != 0u) ? DS_PTR(Vec3, src_va) : NULL;
    ds_ptr v;
    s32 x;
    s32 y;
    s32 z;
    s32 t0;
    s32 t1;
    s32 t2;
    u32 i = 0;
    s32 a;
    s32 b;
    Cmd *res;

    v = ds_stack_alloc(3 * (u32)sizeof(s32));

    do {
        a    = func_02062a7c(1, 4);
        b    = func_02062a7c(-5, 5);
        x    = pos->x;
        y    = pos->y;
        z    = pos->z;
        t0   = x + (b << 12);
        t1   = y + (a << 12);
        t2   = z;
        DS_PTR(s32, v)[0] = t0;
        DS_PTR(s32, v)[1] = t1;
        DS_PTR(s32, v)[2] = t2;
        res  = DS_PTR(Cmd, func_020949b8(self, v, 5, 1));
        if ((u8 *) res + 0xc != (u8 *) src) {
            res->x = src->x;
            res->y = src->y;
            res->z = src->z;
        }
        if (DS_FIELD_R(u8, self, 0xf7) != 0) {
            res->y = 0;
        }
        res->flags |= 8;
        res->b22 = 0x96;
        i++;
    } while (i < 5);
}
