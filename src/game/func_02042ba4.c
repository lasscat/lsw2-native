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
            u32 loc[4];
            u32 *row1;
            u32 *row0;
            T *base = obj->f10;
            void *p;
            u32 i;
            void *old;

            row0   = &loc[0];
            row1   = &loc[2];
            loc[0] = DS_GLOBAL(Table, data_020ed2cc).f00;
            loc[1] = DS_GLOBAL(Table, data_020ed2cc).f04;
            loc[2] = DS_GLOBAL(Table, data_020ed2cc).f08;
            loc[3] = DS_GLOBAL(Table, data_020ed2cc).f0c;
            for (i = 0; i < 2; i++) {
                p = func_0205e80c(0x20, 3, 4);

                if (p != 0) {
                    p = func_02028894(p, base->f08, row1[i], row0[i], *(void **) (DS_ADDR(data_0210930c) + 0x4c), &base->f28);
                }
                old = base->f1c[i];
                if (old != p) {
                    if (old != 0) {
                        func_0202897c(old);
                        func_0205e84c(old);
                    }
                    base->f1c[i] = p;
                }
            }
            return 1;
        }
        case 10: {
            T *base = obj->f10;
            void *p = 0;
            u32 i;

            for (i = 0; i < 2; i++) {
                void *old = base->f1c[i];

                if (old != p) {
                    if (old != 0) {
                        func_0202897c(old);
                        func_0205e84c(old);
                    }
                    base->f1c[i] = p;
                }
            }
            return 1;
        }
    }
    return 0;
}
