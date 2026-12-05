/* Converted from lsw2-cpp (func_0202c118) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Lowered decl-only C++ ActorEx/ActorExFlags interfaces to DS_FIELD_* + DS_VCALL.
 * ARM (r0=self, r1=a1, r2=a2, r3=a3):
 *   p = *(self+0x08);  *(a1+0x08) = a2
 *   if (a2 != 0) { p = vcall(self,0x34,self,a2);
 *                  if (p != 0) p = p + 4;   (addne lr,lr,#4)
 *                  if (p == 0) p = *(self+0x08); }
 *   if (p != 0) p = p - 4;                   (subne lr,lr,#4)
 *   vcall(self,0x38,self,a1,p,a3)
 *   f = *(self+0x18); if (f != 0) { f[0xc] &= ~2; vcall(f,0x10,f); }
 */
void func_0202c118(ds_ptr self, ds_ptr a1, ds_ptr a2, ds_ptr a3) {
    ds_ptr p = DS_FIELD_R(ds_ptr, self, 0x8);
    DS_FIELD_W(ds_ptr, a1, 0x8, a2);
    if (a2 != 0) {
        p = DS_VCALL(self, 0x34u, ds_ptr (*)(ds_ptr, ds_ptr), self, a2);
        if (p != 0) {
            p = p + 0x4u;
        }
        if (p == 0) {
            p = DS_FIELD_R(ds_ptr, self, 0x8);
        }
    }
    if (p != 0) {
        p = p - 0x4u;
    }
    DS_VCALL(self, 0x38u, void (*)(ds_ptr, ds_ptr, ds_ptr, ds_ptr), self, a1, p, a3);
    ds_ptr f = DS_FIELD_R(ds_ptr, self, 0x18);
    if (f != 0) {
        u8 flags = DS_FIELD_R(u8, f, 0xc);
        flags = (u8)(flags & ~2u);
        DS_FIELD_W(u8, f, 0xc, flags);
        DS_VCALL(f, 0x10u, void (*)(ds_ptr), f);
    }
}
