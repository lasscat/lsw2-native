/* Converted from lsw2-cpp (func_020508f8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020508f8 (192 bytes). */
typedef struct {
    s32 x, y, z;} Vec;
typedef struct {
    u8 pre[0x24];
    Vec pos;
    Vec scale;
    u16 w[4];
    u8 f[2];} Tpl;

ds_ptr func_020508f8(s32 arg0, ds_ptr arg1, u8 arg2, u8 arg3, s32 arg4) {
    ds_ptr mark, frame, p, v, t;
    ds_ptr obj;

    mark  = ds_stack_mark();
    frame = ds_stack_alloc(0x60);
    p = frame + 0x4;
    v = frame + 0xc;
    t = frame + 0x18;

    DS_FIELD_W(u16, p, 0, 0);
    DS_FIELD_W(u16, p, 2, (u16)((arg4 << 16) / 360));
    DS_FIELD_W(u16, p, 4, 0);

    obj = func_0205e80c(0x6f8, 0, 4);
    if (obj != 0) {
        DS_FIELD_W(s32, v, 0, 0x1000);
        DS_FIELD_W(s32, v, 4, 0x1000);
        DS_FIELD_W(s32, v, 8, 0x1000);
        func_020accac(t, arg1, p, v);
        obj = func_020029c4(obj, 2, arg0, 0, t);
    }
    DS_FIELD_W(u8, obj, 0x6bc, arg2);
    DS_FIELD_W(u8, obj, 0x6bd, arg3);
    func_020043f4(obj);
    ds_stack_restore(mark);
    return obj;
}
