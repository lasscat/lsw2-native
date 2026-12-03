/* Converted from lsw2-cpp (func_0202aa7c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} Fx;

typedef struct {
    s32 v;} UnkVal;

typedef struct {
    Fx qx;
    Fx qz;
    UnkVal md;
    Fx dx;
    Fx dy;
    Fx dz;} Loc;

void func_0202aa7c(ds_ptr self, ds_ptr ctx) {
    u16 yaw;
    Loc l;
    s32 v0;
    s32 v1;
    s32 v2;
    s32 bits;
    u8 **tbl;

    bits = 0;
    if (DS_FIELD_R(u8, ctx, 0x40) != 0) {
        if (DS_FIELD_R(u8, self, 0x8d) != 0) {
            DS_FIELD_W(u8, self, 0x8c, 2);
        } else {
            DS_FIELD_W(u8, self, 0x8c, 0);
        }
    } else {
        l.md.v = 0x5000;
        if (DS_FIELD_R(u8, self, 0x54) != 0 && DS_FIELD_R(u8, self, 0x90) == 0) {
            tbl    = **(u8 ****) self;
            l.md.v = DS_FIELD_R(s32, tbl[DS_FIELD_R(u8, self + DS_FIELD_R(u8, self, 0x56) * 8, 4)], 0x20);
        }
        if (func_0201eec4((s32 *) (ctx + 0xb0), (s32 *) (self + 0x64), l.md) == 0) {
            v2     = DS_FIELD_R(s32, self, 0x6c) - DS_FIELD_R(s32, ctx, 0xb8);
            l.qz.v = v2;
            v1     = DS_FIELD_R(s32, self, 0x68) - DS_FIELD_R(s32, ctx, 0xb4);
            l.dy.v = v1;
            v0     = DS_FIELD_R(s32, self, 0x64) - DS_FIELD_R(s32, ctx, 0xb0);
            l.dx.v = v0;
            l.dy.v = v1;
            l.dz.v = v2;
            l.qz   = l.dz;
            l.qx   = l.dx;
            yaw    = func_020985d8(l.dx.v, l.dz.v);
            func_0204a5f8(ctx + 0x5ce, &yaw);
            if (DS_FIELD_R(u8, self, 0x8c) == 4 && DS_FIELD_R(s32, ctx, 0x64) <= 0) {
                bits = 2;
            }
        }
    }
    DS_FIELD_R(u16, ctx, 0x5ce) |= (u16) bits;
    DS_FIELD_W(u16, ctx, 0x5d2, DS_FIELD_R(u16, ctx, 0x5ce) & (DS_FIELD_R(u16, ctx, 0x5ce) ^ DS_FIELD_R(u16, ctx, 0x5d0)));
    DS_FIELD_W(u16, ctx, 0x5d4, DS_FIELD_R(u16, ctx, 0x5d0) & (DS_FIELD_R(u16, ctx, 0x5ce) ^ DS_FIELD_R(u16, ctx, 0x5d0)));
}
