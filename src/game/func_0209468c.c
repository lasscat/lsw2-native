/* Converted from lsw2-cpp (func_0209468c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Frozen-ARM byte offsets:
 *   Spawner.ids_used = 0xf0, Spawner.id_mode = 0xf8
 *   PointList        = self + 0x70 (count @ +0x0c, head @ +0x04)
 *   data_02107700    = next_base (u16 @ +0x00), base[idx] (u16 @ +0x02 + idx*2)
 */
enum {
    FX32_SHIFT       = 12,
    BASE_UNASSIGNED  = 0xffff,
    SPAWNER_IDS_USED = 0xf0,
    SPAWNER_ID_MODE  = 0xf8
};

void func_0209468c(ds_ptr self_va, u8 assign_ids)
{
    ds_ptr points = self_va + (u32)0x70u;
    ds_ptr mark;
    ds_ptr pos_va;
    ds_ptr start;

    if (assign_ids != 0u) {
        DS_FIELD_W(u8, self_va, SPAWNER_ID_MODE, 1u);
    }
    mark = ds_stack_mark();
    pos_va = ds_stack_alloc(12u);

    while ((start = func_020948c0(self_va)) != 0) {
        ds_ptr cmd;
        ds_ptr end;
        s32 link_id;
        s32 count;
        s32 kind;
        s32 pos_x, pos_y, pos_z;

        pos_x = DS_FIELD_R(s32, start, 0u);
        pos_y = DS_FIELD_R(s32, start, 4u);
        pos_z = DS_FIELD_R(s32, start, 8u);
        cmd = DS_FIELD_R(ds_ptr, start, 0xcu);
        count = (s32)DS_FIELD_R(u8, cmd, 0x3u);
        kind = (s32)DS_FIELD_R(u8, cmd, 0x4u);
        link_id = (s32)DS_FIELD_R(u8, cmd, 0x1u);
        end = func_020948f4(self_va, link_id);

        if (end != 0) {
            s32 scale = count << FX32_SHIFT;
            s32 step_x, step_y, step_z;
            s32 i;

            step_x = FX_Div(DS_FIELD_R(s32, end, 0u) - pos_x, scale);
            step_y = FX_Div(DS_FIELD_R(s32, end, 4u) - pos_y, scale);
            step_z = FX_Div(DS_FIELD_R(s32, end, 8u) - pos_z, scale);

            DS_FIELD_W(s32, pos_va, 0u, pos_x);
            DS_FIELD_W(s32, pos_va, 4u, pos_y);
            DS_FIELD_W(s32, pos_va, 8u, pos_z);
            for (i = 0; i < count; i++) {
                func_020949b8(self_va, pos_va, kind, 1u);
                DS_FIELD_W(s32, pos_va, 0u, DS_FIELD_R(s32, pos_va, 0u) + step_x);
                DS_FIELD_W(s32, pos_va, 4u, DS_FIELD_R(s32, pos_va, 4u) + step_y);
                DS_FIELD_W(s32, pos_va, 8u, DS_FIELD_R(s32, pos_va, 8u) + step_z);
            }
            DS_VCALL(points, 0x0cu, void (*)(ds_ptr, ds_ptr), points, end);
            if (end != 0) {
                func_0205e84c((s32)end);
            }
        }
        DS_VCALL(points, 0x0cu, void (*)(ds_ptr, ds_ptr), points, start);
        if (start != 0) {
            func_0205e84c((s32)start);
        }
    }

    if (DS_FIELD_R(u16, points, 0x0cu) != 0u &&
        DS_FIELD_R(ds_ptr, points, 0x4u) != 0) {
        do {
            ds_ptr head = DS_FIELD_R(ds_ptr, points, 0x4u);
            ds_ptr point = DS_FIELD_R(ds_ptr, head, 0u);
            DS_VCALL(points, 0x0cu, void (*)(ds_ptr, ds_ptr), points, point);
            if (point != 0) {
                func_0205e84c((s32)point);
            }
        } while (DS_FIELD_R(ds_ptr, points, 0x4u) != 0);
    }
    DS_VCALL(points, 0x18u, void (*)(ds_ptr), points);

    if (assign_ids != 0u) {
        u16 ids_used;
        u8 index;
        u32 base_entry;

        DS_FIELD_W(u8, self_va, SPAWNER_ID_MODE, 0u);
        ids_used = DS_FIELD_R(u16, self_va, SPAWNER_IDS_USED);
        index = game_world_get_level_id(DS_ADDR(data_0210930c));
        base_entry = 2u + (u32)index * 2u; /* 0x02107702 + index * 2 (ARM: @228 + lsl #1) */
        if (DS_FIELD_R(u16, DS_ADDR(data_02107700), base_entry) == BASE_UNASSIGNED) {
            DS_FIELD_W(u16, DS_ADDR(data_02107700), base_entry,
                       DS_FIELD_R(u16, DS_ADDR(data_02107700), 0u));
            DS_FIELD_W(u16, DS_ADDR(data_02107700), 0u,
                       (u16)(DS_FIELD_R(u16, DS_ADDR(data_02107700), 0u) +
                             ids_used));
        }
    }
    ds_stack_restore(mark);
}
