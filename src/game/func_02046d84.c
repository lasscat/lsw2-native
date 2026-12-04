/* Converted from lsw2-cpp (func_02046d84) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 unk0;
    ds_ptr f04;
    s32 unk8;
    u8 f0c;
    u8 pad0d[9];
    u8 f16;
    u8 pad17[9];
    ds_ptr f20;} Obj;

void func_02046d84(ds_ptr obj_va, s32 flag) {
    Obj *obj = (obj_va != 0u) ? DS_PTR(Obj, obj_va) : NULL;
    if (flag != 0) {
        if (obj->f20 != 0) {
            func_020b973c(obj->f20);
            obj->f20 = 0;
        }
        return;
    }
    if (func_0204fa30(obj->f04 + 0x40) == 3) {
        obj->f0c |= 1;
        func_02004b78(obj->f04, 0x12);
        return;
    }
    func_0204a1c4(obj->f04 + 0x5ce);
    func_0204a400(obj->f04 + 0x5ce, obj->f04, 0);
    if (func_0204a530(obj->f04 + 0x5ce) != 0) {
        if (DS_FIELD_R(u8, obj->f04, 0x5D7) != 2 || DS_FIELD_R(u8, DS_ADDR(data_020ed2f3), (u32)obj->f16 << 4) == 0x1f) {
            func_0204a544(obj->f04 + 0x5ce, obj->f04);
            obj->f0c |= 1;
            return;
        }
    }
    if (DS_FIELD_R(u16, obj->f04, 0x5CE) & 0xf0) {
        obj->f0c |= 1;
    }
}
