/* Converted from lsw2-cpp (func_0205bdb4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} A16;

typedef struct {
    A16 a;
    A16 b;
    A16 c;} Trip;

void func_0205bdb4(ds_ptr arg0, s32 arg1) {
    Trip m;
    Trip l;
    s32 t;
    if (DS_FIELD_R(u8, arg0, 0x24) == 0) {
        DS_FIELD_W(s32, arg0, 0x10, func_01ffa41c(arg1));
    } else {
        t                            = func_01ffa41c(arg1);
        m.c.v                        = (s16) (((s64) t * 0xB60B60B60BLL + 0x80000000000LL) >> 44);
        l.c                          = m.c;
        DS_FIELD_W(u16, arg0, 0x1c, l.c.v);
        t                            = func_01ffa41c(arg1);
        m.b.v                        = (s16) (((s64) t * 0xB60B60B60BLL + 0x80000000000LL) >> 44);
        l.b                          = m.b;
        DS_FIELD_W(u16, arg0, 0x1e, l.b.v);
        t                            = func_01ffa41c(arg1);
        m.a.v                        = (s16) (((s64) t * 0xB60B60B60BLL + 0x80000000000LL) >> 44);
        l.a                          = m.a;
        DS_FIELD_W(u16, arg0, 0x20, l.a.v);
        DS_FIELD_W(s32, arg0, 0x14, func_01ffa41c(arg1));
        DS_FIELD_W(s32, arg0, 0x18, func_01ffa41c(arg1));
        DS_FIELD_W(s32, arg0, 0x10, func_01ffa41c(arg1));
    }
    func_01ffa430(arg0, arg1);
}
