/* Converted from lsw2-cpp (func_020261fc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
// Declaration is identical to the pilot class in src/auto/func_02020a9c.cpp,
// so the coordinator can keep both translation units on one shared interface.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

// Sub-structure observed at offset 0x200 of the entity.
typedef struct Anim {
    u8 pad00[0x12];
    u16 f212; // 0x12
    u8 pad14[2];
    s8 f216;  // 0x16
    u8 f217;  // 0x17
    s8 f218;  // 0x18
    s8 f219;  // 0x19} Anim;

// Object returned by func_02017800; only slots 0x50 and 0x54 are observed.
/* Lowered decl-only C++ vtable class Comp to DS_VCALL */

#define ANIM(o) ((Anim *) ((s8 *) (o) + 0x200))

void func_020261fc(ds_ptr obj) {
    if (ANIM(obj)->f212 == 0x162) {
        s8 cur = ANIM(obj)->f216;
        if (ANIM(obj)->f218 == cur) {
            return;
        }
        DS_FIELD_W(u8, obj, 0x218, cur);
        if (func_02017800(obj, 0) != 0) {
            ds_ptr comp = func_02017800(obj, 0);
            if (DS_FIELD_R(u8, obj, 0x21a) != 0 && ANIM(obj)->f219 != ANIM(obj)->f218) {
                DS_VCALL(comp, 0x54u, void (*)(ds_ptr), comp);
            } else if (ANIM(obj)->f219 == ANIM(obj)->f218) {
                DS_VCALL(comp, 0x50u, void (*)(ds_ptr), comp);
            }
        }
        DS_FIELD_W(u8, obj, 0x21a, 1);
    } else if (DS_FIELD_R(u16, obj, 0x212) == 0xed) {
        if (func_02017800(obj, 0) != 0) {
            ds_ptr comp = func_02017800(obj, 0);
            if (DS_FIELD_R(u8, obj, 0x21a) != 0 && DS_FIELD_R(u8, obj, 0x1bc) == 0) {
                DS_VCALL(comp, 0x54u, void (*)(ds_ptr), comp);
            } else if (DS_FIELD_R(u8, obj, 0x1bc) == 1) {
                DS_VCALL(comp, 0x50u, void (*)(ds_ptr), comp);
            }
        }
        DS_FIELD_W(u8, obj, 0x21a, 1);
    }
}
