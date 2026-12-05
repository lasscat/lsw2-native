/* Converted from lsw2-cpp (func_0202c440) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0202c440 (88 bytes).
 *
 * The object owns a "light" pointer at +0x18.  When it is set, the light is
 * released through the second slot of its vtable (vtable[1]) and the field is
 * cleared.  A type of 5 leaves the object without a light; any other type
 * creates a new light from the configuration at +0x20 and hands it to
 * func_0202c698 together with the object and a flag of 1.
 *
 * The new light is stored into +0x18; the very same value is forwarded to
 * func_0202c698 (ARM `str r0,[r5,#0x18]; mov r1,r0`).
 */

void func_0202c440(ds_ptr arg0, s32 arg1) {
    ds_ptr light_va = DS_FIELD_R(ds_ptr, arg0, 0x18);

    if (light_va != 0) {
        DS_VCALL(light_va, 0x4, void (*)(ds_ptr), light_va);
    }
    DS_FIELD_W(s32, arg0, 0x18, 0);
    if (arg1 == 5) {
        return;
    }
    DS_FIELD_W(s32, arg0, 0x18, func_0202f790(DS_FIELD_R(s32, arg0, 0x20), arg1));
    func_0202c698(arg0, (ds_ptr) DS_FIELD_R(s32, arg0, 0x18), 1);
}
