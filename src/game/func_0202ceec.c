/* Converted from lsw2-cpp (func_0202ceec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Initialise an Obj in place and return its DS address (r0 is unchanged by the
 * ARM body). All accesses are DS-memory stores at their exact ARM byte offsets:
 *   +0  byte 0      +1  byte arg1    +2  byte 0      +3  byte 3
 *   +4  half 0      +8  word 0 (owner)
 *   +0x0c word 0 (link.owner)  +0x10 word 0 (link.next)
 * The embedded link is left detached because the just-cleared owner is NULL.
 */
ds_ptr func_0202ceec(ds_ptr self_va, s32 arg1) {
    ds_ptr link;

    DS_FIELD_W(u8, self_va, 0x0u, 0);
    DS_FIELD_W(u8, self_va, 0x1u, (u8)arg1);
    DS_FIELD_W(u8, self_va, 0x2u, 0);
    DS_FIELD_W(u8, self_va, 0x3u, 3);
    DS_FIELD_W(u16, self_va, 0x4u, 0);
    DS_FIELD_W(ds_ptr, self_va, 0x8u, 0);

    link = (ds_ptr)((u32)self_va + 0xCu);
    DS_FIELD_W(ds_ptr, link, 0x0u, 0);
    DS_FIELD_W(ds_ptr, link, 0x4u, 0);
    return self_va;
}
