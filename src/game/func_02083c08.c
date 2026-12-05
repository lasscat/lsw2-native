/* Converted from lsw2-cpp (func_02083c08) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02083c08(ds_ptr a0, ds_ptr a1_va) {
    u8 *a1 = (a1_va != 0u) ? DS_PTR(u8, a1_va) : NULL;
    s32 i;
    s32 k;
    u8 cnt;

    for (i = 0; i < 3; i++) {
        u8 *e  = a1 + i;
        u8 val = e[0x1d];
        s32 len;
        s32 j;
        if (val == 0) {
            continue;
        }
        {
            u32 idx  = val + 1u;
            ds_ptr p1 = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68);
            ds_ptr p2 = DS_FIELD_R(ds_ptr, p1, 0x38c);
            ds_ptr p3 = DS_FIELD_R(ds_ptr, p2, 0x4);
            if (idx != 0u) {
                ds_ptr rec_va = DS_FIELD_R(ds_ptr, p3, 0x2c);
                u8 *rec       = DS_PTR(u8, rec_va);
                len           = rec[idx * 8u - 3u];
            } else {
                len = 0;
            }
        }
        j = 0;
        if (len > 0) {
            do {
                u8 v2       = e[0x1d];
                ds_ptr tbl_va = DS_FIELD_R(ds_ptr, a0, 0x54);
                u8 c2       = DS_FIELD_R(u8, a0, 0x50);
                ds_ptr row_va = DS_FIELD_R(ds_ptr, tbl_va, (u32)v2 * 4u);
                u8 *row     = DS_PTR(u8, row_va);
                row[j]      = c2;
                j++;
            } while (j < len);
        }
    }

    for (k = 0; k < 3; k++) {
        u8 len2 = a1[k * 2 + 0x21];
        if (len2 != 0) {
            u8 v2         = a1[k * 2 + 0x20];
            ds_ptr tbl_va = DS_FIELD_R(ds_ptr, a0, 0x54);
            u8 c2         = DS_FIELD_R(u8, a0, 0x50);
            ds_ptr row_va = DS_FIELD_R(ds_ptr, tbl_va, (u32)v2 * 4u);
            u8 *row       = DS_PTR(u8, row_va);
            row[len2 - 1] = c2;
        }
    }

    cnt = DS_FIELD_R(u8, a0, 0x50);
    DS_FIELD_W(u8, a0, 0x50, cnt + 1);
    DS_FIELD_W(ds_ptr, a0, (u32)cnt * 4u, a1_va);
}
