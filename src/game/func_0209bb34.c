/* Converted from lsw2-cpp (func_0209bb34) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Layout of the object this function resets; only the fields listed here are
 * touched (the rest is padding that the original object also left alone). */
typedef struct {
    u8 pad0[0x10];
    ds_ptr f10;
    u8 pad1[0x18];
    u8 f2c[4];
    u8 pad2[8];
    u32 f38;
    u8 pad3[0x14];
    u8 f50;} Obj;

void func_0209bb34(ds_ptr obj_va) {
    Obj *obj = (obj_va != 0u) ? DS_PTR(Obj, obj_va) : NULL;
    u8 i;
    void *p;

    obj->f50 = 1;
    obj->f38 = DS_FIELD_R(u32, DS_ADDR(data_02108d90), 0x4c8);
    func_02001688(0);
    for (i = 0; i < 4; i++) {
        void *entry = *(void **) ((u8 *) DS_ADDR(data_0210930c) + i * 4 + 0x4c);

        if (entry != 0) {
            obj->f2c[i] = DS_FIELD_R(u8, entry, 0x6bb);
        } else {
            obj->f2c[i] = 0x64;
        }
    }
    func_020016c0();
    p = obj->f10;
    if (p != 0) {
        if (p) {
            func_0209ce44(p);
            func_0205e84c(p);
        }
        obj->f10 = 0;
    }
    p = func_0205e80c(0x12c, 3, 4);
    if (p != 0) {
        p = func_0209cc5c(p);
    }
    obj->f10 = p;
}
