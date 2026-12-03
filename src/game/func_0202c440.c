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
 * The new light is stored into +0x18 and the very same value is passed on to
 * func_0202c698; mwccarm forwards the stored value into r1 instead of
 * reloading the field, which is what the original code does.
 */

typedef void (*VFunc)(void *);

typedef struct VTable {
    ds_ptr unk0;
    VFunc vfunc1;} VTable;

typedef struct Light {
    ds_ptr vtable;} Light;

void func_0202c440(ds_ptr arg0, s32 arg1) {
    Light *var_r0;

    var_r0 = (Light *) DS_FIELD_R(s32, arg0, 0x18);
    if (var_r0 != NULL) {
        var_r0->vtable->vfunc1(var_r0);
    }
    DS_FIELD_W(s32, arg0, 0x18, NULL);
    if (arg1 == 5) {
        return;
    }
    DS_FIELD_W(s32, arg0, 0x18, (s32 *) func_0202f790(DS_FIELD_R(s32, arg0, 0x20), arg1));
    func_0202c698(arg0, DS_FIELD_R(s32, arg0, 0x18), 1);
}
