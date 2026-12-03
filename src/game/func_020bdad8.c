/* Converted from lsw2-cpp (func_020bdad8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: the dispatched virtual is slot 0x00 of the object vtable.
// Declarations only: the original vtable remains in the ROM data.
typedef struct ObjBD {
    ds_ptr vtable;
    u8 pad00[0x44];
    u8 arr[3][8];
    u8 pad60[8];
    u32 field68;
    u32 field6c;
    u32 field70;} ObjBD;

ds_ptr func_020bdad8(ds_ptr obj, ds_ptr arg) {
    u8 *p        = (u8 *) func_020bd700((s32) obj, (s32) arg);
    obj->field68 = *(u32 *) p;
    obj->field6c = *(u32 *) (p + 4);
    obj->field70 = *(u32 *) (p + 8);
    // The declaration order is significant: the original build allocates
    // src -> r4, the counter -> r5 and the destination -> r6.
    u8 *src = p + 0xc;
    s32 i;
    u8 *dst = &obj->arr[0][0];
    for (i = 0; i < 3; i++) {
        src = (u8 *) func_020bd940(dst, src);
        dst += 8;
    }
    DS_VCALL(obj, 0x00u, void (*)(ds_ptr), obj);
    return src + 2;
}
