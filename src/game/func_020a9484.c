/* Converted from lsw2-cpp (func_020a9484) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u32 x;
    u32 y;
    u32 z;} M2C_V;

typedef struct {
    u16 a;
    u16 b;
    u16 c;
    M2C_V v;} M2C_S;

void func_020a9484(ds_ptr a0, ds_ptr a1_va, u16 a2, u16 a3, u16 a4, ds_ptr a5_va, ds_ptr a6_va, ds_ptr a7_va, ds_ptr a8_va, ...) {
    M2C_V *a1 = (a1_va != 0u) ? DS_PTR(M2C_V, a1_va) : NULL;
    M2C_V *a5 = (a5_va != 0u) ? DS_PTR(M2C_V, a5_va) : NULL;
    u16 *a6 = (a6_va != 0u) ? DS_PTR(u16, a6_va) : NULL;
    u16 *a7 = (a7_va != 0u) ? DS_PTR(u16, a7_va) : NULL;
    u16 *a8 = (a8_va != 0u) ? DS_PTR(u16, a8_va) : NULL;
    M2C_S s;
    u8 type;

    type = *(u8 *) (a0 + 0x30c);

    switch (type) {
        case 3:
            if (a5 != a1) {
                a5->x = a1->x;
                a5->y = a1->y;
                a5->z = a1->z;
            }
            *a6 = *(u16 *) &a2;
            *a7 = *(u16 *) &a3;
            *a8 = *(u16 *) &a4;
            break;
        case 1:
            s.v.z = a1->z + *(u32 *) (a0 + 0x318);
            s.v.y = a1->y + *(u32 *) (a0 + 0x314);
            s.v.x = a1->x + *(u32 *) (a0 + 0x310);
            if (a5 != &s.v) {
                a5->x = s.v.x;
                a5->y = s.v.y;
                a5->z = s.v.z;
            }
            *a6 = *(u16 *) &a2;
            *a7 = *(u16 *) &a3;
            s.c = *(u16 *) (a0 + 0x31c) + 0x8000;
            s.b = *(u16 *) (a0 + 0x31c);
            s.a = s.c;
            *a8 = s.a;
            break;
        case 2:
            if (a5 != a1) {
                a5->x = a1->x;
                a5->y = a1->y;
                a5->z = a1->z;
            }
            *a6 = *(u16 *) &a2;
            *a7 = *(u16 *) &a3;
            *a8 = *(u16 *) &a4;
            break;
    }
}
