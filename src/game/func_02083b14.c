/* Converted from lsw2-cpp (func_02083b14) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad0[0x1c];
    u8 f1c;
    u8 f1d;
    u8 f1e;
    u8 f1f;
    u8 f20;
    u8 f21;
    u8 f22;
    u8 f23;
    u8 f24;
    u8 f25;
    u8 pad26[2];} Obj;

ds_ptr func_02083b14(ds_ptr arg0, u8 arg1, ds_ptr arg2, ds_ptr arg3, u32 arg5, u32 arg6, u32 arg7, u32 arg8, u32 arg9, u32 arg10, u32 arg11, u32 arg12, u32 arg13) {
    ds_ptr obj = func_0205e80c(0x28, 3, 4);

    if (obj != 0) {
        obj = func_0208345c(obj, arg1, arg2, arg3);
    }
    DS_FIELD_W(u8, obj, 0x1d, (arg5 == 0) ? 0 : arg5 - 1);
    DS_FIELD_W(u8, obj, 0x1e, (arg6 == 0) ? 0 : arg5 - 1);
    DS_FIELD_W(u8, obj, 0x1f, (arg7 == 0) ? 0 : arg5 - 1);
    DS_FIELD_W(u8, obj, 0x20, arg8);
    DS_FIELD_W(u8, obj, 0x21, arg9);
    DS_FIELD_W(u8, obj, 0x22, arg10);
    DS_FIELD_W(u8, obj, 0x23, arg11);
    DS_FIELD_W(u8, obj, 0x24, arg12);
    DS_FIELD_W(u8, obj, 0x25, arg13);
    func_02083c08(arg0, obj);
    func_020834e0(obj);
    return obj;
}
