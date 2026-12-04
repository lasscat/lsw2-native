/* Converted from lsw2-cpp (func_02050f24) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02050f24 (152 bytes).
 *
 * Builds a position vector and a colour vector (both in 4.12 fixed point)
 * out of an input descriptor and hands them, together with two extra
 * scalars, to func_02060fa4.
 *
 * The packed colour field is split into three 5 bit channels; the two
 * remaining unsigned fields are scaled by 4096 as well.
 */

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 unused;
    u16 a;
    u16 b;
    u16 c;} InColor;

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    s32 v;} UnkVal;

void func_02050f24(ds_ptr s_va) {
    InColor *s = (s_va != 0u) ? DS_PTR(InColor, s_va) : NULL;
    ds_ptr sp_mark;
    ds_ptr frame;
    u16 g;

    sp_mark = ds_stack_mark();
    frame = ds_stack_alloc(0x20u);

    /* Position vector at frame+0x14: three 4.12 fixed-point words. */
    DS_FIELD_W(s32, frame, 0x14, 0);
    DS_FIELD_W(s32, frame, 0x18, 0);
    DS_FIELD_W(s32, frame, 0x1c, 0);
    DS_FIELD_W(s32, frame, 0x14, (s32)((u32)s->x << 12));
    DS_FIELD_W(s32, frame, 0x18, (s32)((u32)s->y << 12));
    DS_FIELD_W(s32, frame, 0x1c, (s32)((u32)s->z << 12));

    /* Colour vector at frame+0x8: three 5-bit channels scaled to 4.12. */
    g = s->c;
    DS_FIELD_W(s32, frame, 0x8,  (s32)((u32)(g & 0x1fu) << 12));
    DS_FIELD_W(s32, frame, 0xc,  (s32)((u32)((g >> 5) & 0x1fu) << 12));
    DS_FIELD_W(s32, frame, 0x10, (s32)((u32)((g >> 10) & 0x1fu) << 12));

    /* Two extra scalars at frame+0x0 and frame+0x4 (ARM str order). */
    DS_FIELD_W(s32, frame, 0x0, (s32)((u32)s->b << 12));
    DS_FIELD_W(s32, frame, 0x4, (s32)((u32)s->a << 12));

    func_02060fa4((s32)(frame + 0x14u), (s32)(frame + 0x8u),
                  (s32)((u32)s->a << 12), (s32)((u32)s->b << 12));
    ds_stack_restore(sp_mark);
}
