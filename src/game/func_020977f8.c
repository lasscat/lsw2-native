/* Converted from lsw2-cpp (func_020977f8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity977F8 to DS_VCALL */

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u8 pad[12];} Payload;

typedef struct {
    u8 b;
    u8 pad[27];} SmallPayload;

void func_020977f8(ds_ptr arg0, ds_ptr arg1) {
    u8 *self       = arg0;
    ds_ptr o = (ds_ptr)arg1;
    u8 kind        = DS_FIELD_R(u8, self, 0x2D);
    if (kind == 2) {
        if ((DS_GLOBAL(u32, data_027e02a8) & 64) == 0) {
            func_02004b78(o, 5);
        } else {
            Payload p;
            p.f0 = (u32) DS_VCALL(o, 0x08u, s32 (*)(ds_ptr), o);
            p.f4 = DS_FIELD_R(u32, o, 0x6A0);
            p.f8 = DS_FIELD_R(u32, o, 0x6A4);
            p.fc = DS_FIELD_R(u32, o, 0x6A8);
            func_020b04f0(DS_ADDR(data_0210794c), 23, &p, 255);
        }
    } else if (kind == 3) {
        if ((DS_GLOBAL(u32, data_027e02a8) & 64) == 0) {
            func_02004b78(o, 41);
        } else {
            Payload p;
            p.f0 = (u32) DS_VCALL(o, 0x08u, s32 (*)(ds_ptr), o);
            p.f4 = DS_FIELD_R(u32, o, 0x6A0);
            p.f8 = DS_FIELD_R(u32, o, 0x6A4);
            p.fc = DS_FIELD_R(u32, o, 0x6A8);
            func_020b04f0(DS_ADDR(data_0210794c), 24, &p, 255);
        }
    } else {
        if (DS_FIELD_R(u16, o, 12) == 1) {
            if ((DS_GLOBAL(u32, data_027e02a8) & 64) == 0) {
                func_020871d8(DS_ADDR(data_02104d90), (s32) DS_FIELD_R(s8, o, 0x5DA));
            } else {
                SmallPayload s2;
                s2.b = DS_FIELD_R(u8, o, 0x5DA);
                func_020b04f0(DS_ADDR(data_0210794c), 59, &s2, 255);
            }
        }
    }
    func_02096684(arg0);
}
