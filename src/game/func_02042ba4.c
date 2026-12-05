/* Converted from lsw2-cpp (func_02042ba4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0c;
    u32 f10;
    u32 f14;} Table;

typedef struct {
    u8 f00[0x8];
    ds_ptr f08;
    u8 f0c[4];
    u8 f10[0xc];
    ds_ptr f1c[2];
    u8 f24[4];
    u8 f28;} T;

typedef struct {
    u8 f00[0x10];
    ds_ptr f10;} Obj;

s32 func_02042ba4(ds_ptr obj_va, s32 mode) {
    Obj *obj = (obj_va != 0u) ? DS_PTR(Obj, obj_va) : NULL;
    switch (mode) {
        case 9: {
            ds_ptr loc;   /* u32[4], ARM sp+0x8 */
            ds_ptr row1;  /* &loc[2], ARM sp+0x10 */
            ds_ptr row0;  /* &loc[0], ARM sp+0x8 */
            ds_ptr base = obj->f10;
            ds_ptr p;
            ds_ptr mark;
            u32 i;
            ds_ptr old;

            mark = ds_stack_mark();
            loc = ds_stack_alloc(16);
            row0 = loc;
            row1 = loc + 8;
            DS_FIELD_W(u32, loc, 0, DS_GLOBAL(Table, data_020ed2cc).f00);
            DS_FIELD_W(u32, loc, 4, DS_GLOBAL(Table, data_020ed2cc).f04);
            DS_FIELD_W(u32, loc, 8, DS_GLOBAL(Table, data_020ed2cc).f08);
            DS_FIELD_W(u32, loc, 12, DS_GLOBAL(Table, data_020ed2cc).f0c);
            for (i = 0; i < 2; i++) {
                p = func_0205e80c(0x20, 3, 4);

                if (p != 0) {
                    p = func_02028894(p, DS_FIELD_R(u32, base, 0x8),
                                      DS_FIELD_R(u32, row1, i << 2),
                                      DS_FIELD_R(u32, row0, i << 2),
                                      DS_FIELD_R(u32, DS_ADDR(data_0210930c), 0x4c),
                                      base + 0x28);
                }
                old = DS_FIELD_R(ds_ptr, base, (i << 2) + 0x1c);
                if (old != p) {
                    if (old != 0) {
                        func_0202897c(old);
                        func_0205e84c(old);
                    }
                    DS_FIELD_W(ds_ptr, base, (i << 2) + 0x1c, p);
                }
            }
            ds_stack_restore(mark);
            return 1;
        }
        case 10: {
            ds_ptr base = obj->f10;
            ds_ptr p = 0;
            u32 i;

            for (i = 0; i < 2; i++) {
                ds_ptr old = DS_FIELD_R(ds_ptr, base, (i << 2) + 0x1c);

                if (old != p) {
                    if (old != 0) {
                        func_0202897c(old);
                        func_0205e84c(old);
                    }
                    DS_FIELD_W(ds_ptr, base, (i << 2) + 0x1c, p);
                }
            }
            return 1;
        }
    }
    return 0;
}
