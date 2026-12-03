/* Converted from lsw2-cpp (func_0209eadc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* The vtable of the class destroyed here lives in the ROM data; only its
 * address point is referenced (DS_GLOBAL(s32, data_020ffb64) = slot 0x00 = func_0209ea20,
 * slot 0x04 = func_0209eadc, slot 0x08 = func_0209eba0).  The vptr is stored
 * by hand, so no vtable is emitted.
 */
/* A two byte structure, passed by value to func_0205353c: the original copies
 * it into a stack slot below sp and loads it back with a word load.
 */
typedef struct {
    u16 value;} UnkShort;

/* The destructor of the base class of this object. */

/* The five children at +0x18 and the child at +0x14 are released through the
 * second vtable slot of their own class.
 */
/* Lowered decl-only C++ vtable class Child to DS_VCALL */

/* Partial interface: unknown virtuals retain their observed vtable slots.
 * Declarations only: the original vtable remains in the ROM data.
 *
 * The data members reproduce the observed layout of the object:
 *   +0x00 vtable   +0x04 owner      +0x08 a half word
 *   +0x0c graphics  +0x10 a half word +0x14 a child
 *   +0x18 five children
 */
typedef struct Owner9EADC {
    ds_ptr vtable;
    ds_ptr owner;
    u16 field_08;
    ds_ptr graphics;
    UnkShort field_10;
    ds_ptr child;
    ds_ptr children[5];} Owner9EADC;

ds_ptr func_0209eadc(ds_ptr obj) {
    u32 i;

    DS_FIELD_W(ds_ptr, obj, 0, (void *) DS_ADDR(data_020ffb64));
    for (i = 0; i < 5; i++) {
        ds_ptr child = obj->children[i];
        if (child != 0) {
            DS_VCALL(child, 0x04u, void (*)(ds_ptr), child);
        }
    }
    if (obj->child != 0) {
        DS_VCALL(obj->child, 0x04u, void (*)(ds_ptr), obj->child);
    }
    func_02053f24((void *) DS_ADDR(data_02101b98), 0);
    func_020536a8(obj->graphics, 0);
    func_0205353c(obj->graphics, obj->field_10);
    func_02053ff8((void *) DS_ADDR(data_02101b98), 1, 1);
    func_02054080((void *) DS_ADDR(data_02101b98), 0, 0);
    func_02088198(obj->owner);
    func_0205e84c(obj);
    return obj;
}
