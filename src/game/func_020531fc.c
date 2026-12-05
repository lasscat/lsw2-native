/* Converted from lsw2-cpp (func_020531fc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct UnkTransform {
    s32 unk_00;
    volatile s32 flags;
    s32 x;
    s32 y;
    s32 dx;
    s32 dy;
    s32 scale;
    u16 angle;
    s16 off_x;
    s16 off_y;
    s16 m00;
    s16 m01;
    s16 m10;
    s16 m11;
    s32 out_x;
    s32 out_y;
    s32 flags2;} UnkTransform;

void func_020531fc(ds_ptr t_va) {
    UnkTransform *t = (t_va != 0u) ? DS_PTR(UnkTransform, t_va) : NULL;
    if (t->flags & 2) {
        t->flags = t->flags & ~2;
        t->flags2 |= 1;
    }
    if (t->flags & 4) {
        t->x += t->dx;
        t->y += t->dy;
        t->flags2 |= 1;
    }
    if (t->flags & 1) {
        u16 ang  = t->angle;
        s16 sinv = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)(ang >> 4) * 4u);
        s16 cosv = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (u32)(ang >> 4) * 4u + 2u);
        volatile s16 tmp;

        t->m00   = (s16) ((s32) ((((s64) cosv * t->scale) + 0x800) >> 12) >> 4);
        t->m01   = (s16) ((s32) ((((s64) sinv * t->scale) + 0x800) >> 12) >> 4);
        tmp      = ang;
        (void)tmp;
        t->m10   = (s16) ((s32) ((((s64) -sinv * t->scale) + 0x800) >> 12) >> 4);
        t->m11   = (s16) ((s32) ((((s64) cosv * t->scale) + 0x800) >> 12) >> 4);
        t->out_x = t->m00 * (t->x >> 12) + (t->off_x << 8) + t->m01 * (t->y >> 12);
        t->out_y = t->m10 * (t->x >> (0 + 12)) + (t->off_y << 8) + t->m11 * (t->y >> 12);
        t->flags2 |= 2;
        t->flags = t->flags & ~1;
    }
}
