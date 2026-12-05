/* Converted from lsw2-cpp (func_0203351c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Obj {
    u8 pad_000[4];
    ds_ptr field_4;
    u8 pad_008[4];
    u8 field_c;
    u8 field_d;
    u8 pad_00e[0x1c - 0x0e];
    s32 field_1c;
    u8 pad_020[4];
    s32 field_24;
    u8 pad_028[1];
    u8 field_29;
    u8 pad_02a[1];
    u8 field_2b;
    u8 field_2c;
    u8 pad_02d[2];
    u8 field_2f;
    u8 field_30;
    u8 field_31;
} Obj;

void func_0203351c(ds_ptr obj_va) {
    Obj *obj = DS_PTR(Obj, obj_va);
    u32 limit;

    switch (obj->field_d) {
        case 0: {
            ds_ptr sp_mark = ds_stack_mark();
            ds_ptr buf_va = ds_stack_alloc(12u);
            ds_ptr g68 = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68u);
            ds_ptr p_va;

            func_020906a8(buf_va, g68, obj->field_29, obj->field_30);
            p_va = (ds_ptr)func_02090688(g68, obj->field_29, obj->field_30);
            func_0202d934((s32)obj->field_4, (s32)buf_va, obj->field_24,
                          (s32)DS_FIELD_R(u8, p_va, 6u), obj->field_1c);
            ds_stack_restore(sp_mark);
            obj->field_d = 1;
            obj->field_2f = obj->field_2b;
            return;
        }
        case 1:
            if (obj->field_2f != 0u) {
                obj->field_2f = (u8)(obj->field_2f - 1u);
                return;
            }
            limit = (u32)func_020906ec(DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68u), obj->field_29);
            switch (obj->field_2c) {
                case 3:
                    if (func_02033810(obj_va) != 0) {
                        obj->field_c = (u8)(obj->field_c | 1u);
                        func_0202c01c(obj->field_4 + 0x5e0u, obj->field_4);
                        func_02004b68(obj->field_4, (ds_ptr)1u, obj->field_4, 2);
                        return;
                    }
                    /* fallthrough */
                case 0:
                    obj->field_30 = (u8)(obj->field_30 + 1u);
                    if (obj->field_30 >= limit) {
                        obj->field_30 = 0;
                    }
                    break;
                case 4:
                    if (func_02033810(obj_va) != 0) {
                        obj->field_c = (u8)(obj->field_c | 1u);
                        func_0202c01c(obj->field_4 + 0x5e0u, obj->field_4);
                        func_02004b68(obj->field_4, (ds_ptr)1u, obj->field_4, 2);
                        return;
                    }
                    /* fallthrough */
                case 1:
                    obj->field_30 = (u8)(obj->field_30 + 1u);
                    if (obj->field_30 >= limit) {
                        func_02033770(obj_va);
                    }
                    break;
                case 5:
                    if (func_02033810(obj_va) != 0) {
                        obj->field_c = (u8)(obj->field_c | 1u);
                        func_0202c01c(obj->field_4 + 0x5e0u, obj->field_4);
                        func_02004b68(obj->field_4, (ds_ptr)1u, obj->field_4, 2);
                        return;
                    }
                    /* fallthrough */
                case 2:
                    if (obj->field_31 != 0u) {
                        obj->field_30 = (u8)(obj->field_30 + 1u);
                        if (obj->field_30 >= limit) {
                            obj->field_30 = (u8)(limit - 1u);
                            obj->field_31 = 0;
                        }
                    } else {
                        obj->field_30 = (u8)(obj->field_30 - 1u);
                        if (obj->field_30 >= limit) {
                            obj->field_30 = 1;
                            obj->field_31 = 1;
                        }
                    }
                    break;
            }
            obj->field_d = 0;
            return;
    }
}
