/* Converted from lsw2-cpp (func_0205c03c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} A16;

typedef struct {
    A16 a;
    A16 b;} Pair;

void func_0205c03c(ds_ptr arg0, s32 arg1) {
    Pair l;
    s32 t;
    t                            = func_01ffa41c(arg1);
    l.b.v                        = (s16) (((s64) t * 0xB60B60B60BLL + 0x80000000000LL) >> 44);
    l.a                          = l.b;
    DS_FIELD_W(u16, arg0, 0x1c, l.a.v);
    DS_FIELD_W(s32, arg0, 0x14, func_01ffa41c(arg1));
    DS_FIELD_W(s32, arg0, 0x18, func_01ffa41c(arg1));
    DS_FIELD_W(s32, arg0, 0x10, func_01ffa41c(arg1));
    func_01ffa430(arg0, arg1);
}
