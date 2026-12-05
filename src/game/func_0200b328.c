/* Converted from lsw2-cpp (func_0200b328) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0200b328(ds_ptr self_va) {
    u16 timer = DS_FIELD_R(u16, self_va, 0xf0u);
    s32 radius = 0x12c000;
    u32 all_done = 1u;
    s32 i;
    u8 link_count;
    ds_ptr link_va;

    if (timer != 0u) {
        DS_FIELD_W(u16, self_va, 0xf0u, (u16)(timer - 1u));
    }

    link_count = DS_FIELD_R(u8, self_va, 0xf4u);
    if (link_count != 0u) {
        link_va = self_va + 0xd8u;
        for (i = 0; i < (s32)link_count; i++) {
            u32 link_off = 0xd8u + (u32)i * 8u;
            ds_ptr head = DS_FIELD_R(ds_ptr, self_va, link_off);
            ds_ptr node = (head != 0u) ? (head - 4u) : 0u;

            if (node == 0u) {
                link_va += 8u;
                continue;
            }

            if ((DS_FIELD_R(u32, node, 8u) & 2u) != 0u) {
                ds_ptr cur = DS_FIELD_R(ds_ptr, self_va, link_off);
                if (cur != 0u) {
                    ds_ptr slot = cur;
                    ds_ptr p = DS_FIELD_R(ds_ptr, cur, 0u);
                    if (p != link_va) {
                        do {
                            slot = p + 4u;
                            p = DS_FIELD_R(ds_ptr, p, 4u);
                        } while (p != link_va);
                    }
                    DS_FIELD_W(ds_ptr, slot, 0u, DS_FIELD_R(ds_ptr, self_va, link_off + 4u));
                }
                DS_FIELD_W(ds_ptr, self_va, link_off, 0u);
                DS_FIELD_W(ds_ptr, self_va, link_off + 4u, 0u);
            } else {
                u32 all_ok = 1u;
                u32 j = 0u;
                ds_ptr tab = DS_ADDR(data_0210930c) + 0x4cu;

                while (j < (u32)DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x29u)) {
                    ds_ptr head2 = DS_FIELD_R(ds_ptr, self_va, link_off);
                    ds_ptr node2 = (head2 != 0u) ? (head2 - 4u) : 0u;
                    ds_ptr entry;

                    if (node2 == 0u) {
                        break;
                    }
                    entry = DS_FIELD_R(ds_ptr, tab, j * 4u);
                    if (func_0200aef8(node2 + 0xb0u, entry + 0xb0u, radius) != 0) {
                        all_ok = 0u;
                    }
                    j++;
                }

                if (all_ok == 0u) {
                    all_done = 0u;
                } else {
                    ds_ptr head2 = DS_FIELD_R(ds_ptr, self_va, link_off);
                    ds_ptr node2 = (head2 != 0u) ? (head2 - 4u) : 0u;
                    ds_ptr cur;

                    DS_FIELD_W(u32, node2, 8u, DS_FIELD_R(u32, node2, 8u) | 2u);
                    cur = DS_FIELD_R(ds_ptr, self_va, link_off);
                    if (cur != 0u) {
                        ds_ptr slot = cur;
                        ds_ptr p = DS_FIELD_R(ds_ptr, cur, 0u);
                        if (p != link_va) {
                            do {
                                slot = p + 4u;
                                p = DS_FIELD_R(ds_ptr, p, 4u);
                            } while (p != link_va);
                        }
                        DS_FIELD_W(ds_ptr, slot, 0u, DS_FIELD_R(ds_ptr, self_va, link_off + 4u));
                    }
                    DS_FIELD_W(ds_ptr, self_va, link_off, 0u);
                    DS_FIELD_W(ds_ptr, self_va, link_off + 4u, 0u);
                }
            }
            link_va += 8u;
        }
    }

    if (all_done == 0u) {
        if (DS_FIELD_R(u16, self_va, 0xf0u) < 0x1eu) {
            DS_FIELD_W(u16, self_va, 0xf0u, 0x1eu);
        }
        return;
    }

    if (DS_FIELD_R(u8, self_va, 0xf6u) == 0u) {
        return;
    }

    {
        ds_ptr prev_obj = DS_FIELD_R(ds_ptr, self_va, 0xd4u);
        if (prev_obj != 0u) {
            DS_FIELD_W(u32, prev_obj, 8u, DS_FIELD_R(u32, prev_obj, 8u) | 2u);
            DS_FIELD_W(ds_ptr, self_va, 0xd4u, 0u);
        }
    }

    if (DS_FIELD_R(u16, self_va, 0xf0u) != 0u) {
        return;
    }

    DS_FIELD_W(u16, self_va, 0xf0u, 0x12cu);

    {
        u8 cnt = DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x29u);
        u32 best = 0xffffffffu;
        u32 k = 0u;
        u8 f0f2 = DS_FIELD_R(u8, self_va, 0xf2u);
        ds_ptr p_mgr;
        ds_ptr p_sub;
        ds_ptr arr_base;
        ds_ptr list_va;
        u32 idx0;
        ds_ptr p0_va;
        ds_ptr p1_va;
        s32 p0_x, p0_y, p0_z;
        s32 p1_x, p1_y, p1_z;
        s32 dx, dy, dz;
        u16 angle;
        ds_ptr obj_mem;
        ds_ptr mark;
        ds_ptr v0_va;
        ds_ptr v1_va;
        ds_ptr rot_va;
        ds_ptr scale_va;
        ds_ptr mtx_va;
        u8 count_m;

        while (k < (u32)cnt) {
            ds_ptr entry = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x4cu + k * 4u);
            u32 val = (u32)func_020935f8(DS_ADDR(data_0210930c), (s32)f0f2, entry + 0xb0u);
            if (val < best) {
                best = val;
            }
            cnt = DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x29u);
            k++;
        }

        p_mgr = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68u);
        p_sub = DS_FIELD_R(ds_ptr, p_mgr, 0x38cu);
        p_sub = DS_FIELD_R(ds_ptr, p_sub, 4u);
        arr_base = DS_FIELD_R(ds_ptr, p_sub, 0x34u);
        list_va = arr_base + (u32)f0f2 * 8u;

        if (best != 0u) {
            idx0 = best - 1u;
        } else {
            idx0 = 0u;
            best = 1u;
        }

        p0_va = (ds_ptr)func_02067b0c(list_va, (s32)idx0);
        p1_va = (ds_ptr)func_02067b0c(list_va, (s32)best);

        p0_x = (s32)((u32)(s32)DS_FIELD_R(s16, p0_va, 0u) << 12);
        p0_y = (s32)((u32)(s32)DS_FIELD_R(s16, p0_va, 2u) << 12);
        p0_z = (s32)((u32)(s32)DS_FIELD_R(s16, p0_va, 4u) << 12);

        p1_x = (s32)((u32)(s32)DS_FIELD_R(s16, p1_va, 0u) << 12);
        p1_y = (s32)((u32)(s32)DS_FIELD_R(s16, p1_va, 2u) << 12);
        p1_z = (s32)((u32)(s32)DS_FIELD_R(s16, p1_va, 4u) << 12);

        dx = p1_x - p0_x;
        dy = p1_y - p0_y;
        dz = p1_z - p0_z;
        (void)dy;

        angle = (u16)func_020985d8(dx, dz);

        mark     = ds_stack_mark();
        v0_va    = ds_stack_alloc(12u);
        v1_va    = ds_stack_alloc(12u);
        rot_va   = ds_stack_alloc(8u);
        scale_va = ds_stack_alloc(12u);
        mtx_va   = ds_stack_alloc(48u);

        DS_FIELD_W(s32, v0_va, 0u, p0_x);
        DS_FIELD_W(s32, v0_va, 4u, p0_y);
        DS_FIELD_W(s32, v0_va, 8u, p0_z);

        DS_FIELD_W(s32, v1_va, 0u, p1_x);
        DS_FIELD_W(s32, v1_va, 4u, p1_y);
        DS_FIELD_W(s32, v1_va, 8u, p1_z);

        obj_mem = func_0205e80c(0xe0u, 0u, 4);
        if (obj_mem != 0u) {
            s32 arg1;
            u8 arg3;

            DS_FIELD_W(s16, rot_va, 0u, 0);
            DS_FIELD_W(s16, rot_va, 2u, 0);
            DS_FIELD_W(s16, rot_va, 4u, 0);

            DS_FIELD_W(s32, scale_va, 0u, 0x1000);
            DS_FIELD_W(s32, scale_va, 4u, 0x1000);
            DS_FIELD_W(s32, scale_va, 8u, 0x1000);

            func_020accac(mtx_va, v1_va, rot_va, scale_va);

            arg1 = ((DS_FIELD_R(u32, self_va, 8u) & 0x80000000u) != 0u) ? 0 : 1;
            arg3 = DS_FIELD_R(u8, self_va, 0xf2u);
            obj_mem = func_0201a3cc(obj_mem, arg1, (s32)mtx_va, (s8)arg3, (s32)best, 5, 0x5000, 1u);
        }
        DS_FIELD_W(ds_ptr, self_va, 0xd4u, obj_mem);

        count_m = DS_FIELD_R(u8, self_va, 0xf4u);
        if (count_m != 0u) {
            s32 m = 0;
            link_va = self_va + 0xd8u;

            while (m < (s32)DS_FIELD_R(u8, self_va, 0xf4u)) {
                u32 link_off = 0xd8u + (u32)m * 8u;
                ds_ptr res = func_0200b7fc(self_va, v0_va, angle, m + 2);
                ds_ptr new_va = (res != 0u) ? (res + 4u) : 0u;
                ds_ptr cur = DS_FIELD_R(ds_ptr, self_va, link_off);

                if (cur != 0u) {
                    ds_ptr slot = cur;
                    ds_ptr p = DS_FIELD_R(ds_ptr, cur, 0u);
                    if (p != link_va) {
                        do {
                            slot = p + 4u;
                            p = DS_FIELD_R(ds_ptr, p, 4u);
                        } while (p != link_va);
                    }
                    DS_FIELD_W(ds_ptr, slot, 0u, DS_FIELD_R(ds_ptr, self_va, link_off + 4u));
                }
                if (new_va != 0u) {
                    DS_FIELD_W(ds_ptr, self_va, link_off, new_va);
                    DS_FIELD_W(ds_ptr, self_va, link_off + 4u, DS_FIELD_R(ds_ptr, new_va, 0u));
                    DS_FIELD_W(ds_ptr, new_va, 0u, link_va);
                } else {
                    DS_FIELD_W(ds_ptr, self_va, link_off, 0u);
                    DS_FIELD_W(ds_ptr, self_va, link_off + 4u, 0u);
                }

                m++;
                link_va += 8u;
            }
        }
        ds_stack_restore(mark);
    }
}
