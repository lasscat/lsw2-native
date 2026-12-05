/* Converted from lsw2-cpp (func_0201c478) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Lowered decl-only C++ RefObj/Holder vtable unit to DS_FIELD_* + DS_VCALL.
 * Variadic prototype preserved exactly. The MWCC argument home area
 * ("push {r0,r1,r2,r3}") means a/b/c/d are named parameters here; the extra
 * "..." varargs are not read by this function.
 * ARM:
 *   old = *(self+0x80)
 *   if (old != 0) { count = (*(old+4)-1); *(old+4) = count;
 *                   if (count == 0) { if (old != 0) vcall(old,0x04,(old)); } }
 *   n = func_0205e80c(0x18, 0, 4)
 *   if (n != 0) { *(n+0)=data_020fd114; *(n+4)=1;
 *                 *(n+0)=data_020fd128; *(n+8)=a; *(n+0xc)=b;
 *                 *(n+0x10)=c; *(n+0x14)=d; }
 *   *(self+0x80) = n
 */
void func_0201c478(ds_ptr self_va, s32 a, s32 b, s32 c, s32 d, ...) {
    ds_ptr old = DS_FIELD_R(ds_ptr, self_va, 0x80);
    if (old != 0) {
        s32 count = DS_FIELD_R(s32, old, 0x4) - 1;
        DS_FIELD_W(s32, old, 0x4, count);
        if (count == 0) {
            if (old != 0) {  /* redundant check preserved from ARM cmp/beq */
                DS_VCALL(old, 0x04u, void (*)(ds_ptr), old);
            }
        }
    }
    ds_ptr n = func_0205e80c(0x18u, 0u, 4);
    if (n != 0) {
        DS_FIELD_W(ds_ptr, n, 0x0, DS_ADDR(data_020fd114));
        DS_FIELD_W(s32, n, 0x4, 1);
        DS_FIELD_W(ds_ptr, n, 0x0, DS_ADDR(data_020fd128));
        DS_FIELD_W(s32, n, 0x8, a);
        DS_FIELD_W(s32, n, 0xc, b);
        DS_FIELD_W(s32, n, 0x10, c);
        DS_FIELD_W(s32, n, 0x14, d);
    }
    DS_FIELD_W(ds_ptr, self_va, 0x80, n);
}
