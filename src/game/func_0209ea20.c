/* Converted from lsw2-cpp (func_0209ea20) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0209ea20 (188 bytes).
 *
 * func_0209ea20 is the destructor of the class whose vtable is
 * DS_ADDR(data_020ffb64); its constructor is func_0209e7dc.  It puts the class
 * vtable back, runs the destructor of the five children held at +0x18 and
 * of the child held at +0x14 (both through the second vtable slot), tears
 * the graphics state of the object down and finally returns the object.
 *
 * The object layout (from the constructor) is
 *
 *     +0x00  vtable            +0x0c  graphics state
 *     +0x04  owner            +0x10  a two byte value
 *     +0x08  a halfword        +0x14  a child object
 *                              +0x18  five child objects
 *
 * The second argument of func_0205353c is taken by value as a two byte
 * structure: the original copies it into a stack slot below sp and loads
 * it back with a word load, which is how mwccarm passes such an argument.
 */
typedef struct {
    u16 value;} UnkShort;

/* The second slot of the vtable is the destructor of the object. */
typedef void (*UnkVfunc)(void *);

typedef struct {
    ds_ptr vtable;
    ds_ptr owner;
    u16 field_08;
    ds_ptr graphics;
    UnkShort field_10;
    ds_ptr child;
    ds_ptr children[5];} UnkObj;

s32 func_0209ea20(s32 a0) {
    UnkObj *self = (UnkObj *) a0;
    u32 i;

    self->vtable = (UnkVfunc *) DS_ADDR(data_020ffb64);
    for (i = 0; i < 5; i++) {
        UnkObj *child = (UnkObj *) self->children[i];
        if (child != NULL) {
            child->vtable[1](child);
        }
    }
    if (self->child != NULL) {
        UnkObj *child = (UnkObj *) self->child;
        child->vtable[1](child);
    }
    func_02053f24(DS_ADDR(data_02101b98), 0);
    func_020536a8(self->graphics, 0);
    func_0205353c(self->graphics, self->field_10);
    func_02053ff8(DS_ADDR(data_02101b98), 1, 1);
    func_02054080(DS_ADDR(data_02101b98), 0, 0);
    /* func_02088198 does not use its argument. */
    func_02088198(self->owner);
    return (s32) self;
}
