/* Converted from lsw2-cpp (func_02048064) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Lowered decl-only C++ vtable class Entity to DS_VCALL.
 * ARM (r0=self):
 *   entity = *(self+4);  *(entity+8) |= 0x200        (load/orr/store word)
 *   state = *(u16*)(entity+0x100+0x82)                (ldrh half)
 *   if (0x21 <= state <= 0x26) arg1 = state + 0x15
 *   else                        arg1 = func_02062ae4(5) + 0x3c
 *   entity = *(self+4);  vcall slot 0x24 with 5 args:
 *       (entity, arg1, r2=0, r3=1, [sp]=0)
 */
void func_02048064(ds_ptr self) {
    ds_ptr entity = DS_FIELD_R(ds_ptr, self, 0x4);
    u32 flags = DS_FIELD_R(u32, entity, 0x8);
    flags |= 0x200u;
    DS_FIELD_W(u32, entity, 0x8, flags);

    entity = DS_FIELD_R(ds_ptr, self, 0x4);
    u16 state = DS_FIELD_R(u16, entity + 0x100u, 0x82);
    u32 arg1;
    if (state >= 0x21u && state <= 0x26u) {
        arg1 = (u32)state + 0x15u;
    } else {
        arg1 = func_02062ae4(5) + 0x3cu;
    }

    entity = DS_FIELD_R(ds_ptr, self, 0x4);
    DS_VCALL(entity, 0x24u, void (*)(ds_ptr, u32, u32, u32, u32),
             entity, arg1, 0u, 1u, 0u);
}
