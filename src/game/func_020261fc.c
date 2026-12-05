/* Converted from lsw2-cpp (func_020261fc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Partial interface: unknown virtuals retain their observed vtable slots. */
/* Sub-structure observed at offset 0x200 of the entity. */
typedef struct Anim {
    u8 pad00[0x12];
    u16 f212;
    u8 pad14[2];
    s8 f216;
    u8 f217;
    s8 f218;
    s8 f219;
} Anim;

/* Object returned by func_02017800; only slots 0x50 and 0x54 are observed. */

void func_020261fc(ds_ptr obj) {
    ds_ptr anim = (ds_ptr) ((u32) obj + 0x200u);
    Anim *an = DS_PTR(Anim, anim);

    if (an->f212 == 0x162) {
        s8 cur = an->f216;
        if (an->f218 == cur) {
            return;
        }
        DS_FIELD_W(u8, obj, 0x218u, (u8) cur);
        if (func_02017800((s32) obj, 0) != 0) {
            ds_ptr comp = (ds_ptr) func_02017800((s32) obj, 0);
            if ((DS_FIELD_R(u8, obj, 0x21au) != 0u) &&
                (DS_FIELD_R(s8, anim, 0x19u) != DS_FIELD_R(s8, anim, 0x18u))) {
                DS_VCALL(comp, 0x54u, void (*)(ds_ptr), comp);
            } else if (DS_FIELD_R(s8, anim, 0x19u) == DS_FIELD_R(s8, anim, 0x18u)) {
                DS_VCALL(comp, 0x50u, void (*)(ds_ptr), comp);
            }
        }
        DS_FIELD_W(u8, obj, 0x21au, 1u);
    } else if (DS_FIELD_R(u16, obj, 0x212u) == 0xedu) {
        if (func_02017800((s32) obj, 0) != 0) {
            ds_ptr comp = (ds_ptr) func_02017800((s32) obj, 0);
            if ((DS_FIELD_R(u8, obj, 0x21au) != 0u) &&
                (DS_FIELD_R(u8, obj, 0x1bcu) == 0u)) {
                DS_VCALL(comp, 0x54u, void (*)(ds_ptr), comp);
            } else if (DS_FIELD_R(u8, obj, 0x1bcu) == 1u) {
                DS_VCALL(comp, 0x50u, void (*)(ds_ptr), comp);
            }
        }
        DS_FIELD_W(u8, obj, 0x21au, 1u);
    }
}
