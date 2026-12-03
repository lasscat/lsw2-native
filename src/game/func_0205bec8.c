/* Converted from lsw2-cpp (func_0205bec8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} A16;

typedef struct {
    A16 a;
    A16 b;
    A16 c;} Trip;

/* Reads three 16-bit angles (scaled by 0xB60B60B60B >> 44, 12-bit rounded fixed point) and three
   s32 values from the stream stream into the object; names guessed from callers. */
void func_0205bec8(ds_ptr obj, s32 stream) {
    Trip m;
    Trip l;
    s32 raw;
    raw                         = func_01ffa41c(stream);
    m.c.v                       = (s16) (((s64) raw * 0xB60B60B60BLL + 0x80000000000LL) >> 44);
    l.c                         = m.c;
    DS_FIELD_W(u16, obj, 0x1e, l.c.v);
    raw                         = func_01ffa41c(stream);
    m.b.v                       = (s16) (((s64) raw * 0xB60B60B60BLL + 0x80000000000LL) >> 44);
    l.b                         = m.b;
    DS_FIELD_W(u16, obj, 0x1c, l.b.v);
    raw                         = func_01ffa41c(stream);
    m.a.v                       = (s16) (((s64) raw * 0xB60B60B60BLL + 0x80000000000LL) >> 44);
    l.a                         = m.a;
    DS_FIELD_W(u16, obj, 0x20, l.a.v);
    DS_FIELD_W(s32, obj, 0x14, func_01ffa41c(stream));
    DS_FIELD_W(s32, obj, 0x18, func_01ffa41c(stream));
    DS_FIELD_W(s32, obj, 0x10, func_01ffa41c(stream));
    func_01ffa430(obj, stream);
}
