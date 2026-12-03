/* Converted from lsw2-cpp (func_020af214) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Partial interface: unknown virtuals retain their observed vtable slots.
 * Declarations only: the original vtable remains in the ROM data.
 *
 * Class of the object built by func_020af214.  Its vtable lives at
 * DS_GLOBAL(s32, data_02100668) (ten slots, 0x00..0x24); slot 0x04 returns the sub object
 * at offset 0x640 and slot 0x14 is the post construction hook.
 */
/* Lowered decl-only C++ vtable class OwnerAF214 to DS_VCALL */

/* SlotAF214 entry of the array at offset 0x6b4. */
typedef struct SlotAF214 {
    u32 head;
    u32 tail;} SlotAF214;

ds_ptr func_020af214(ds_ptr self) {
    /* Install the vtable of the original class by hand. */
    DS_FIELD_W(ds_ptr, self, 0, (void *) DS_ADDR(data_02100668));
    /* Construct the two sub objects of this class. */
    func_020af3a8(self + 4);
    func_020ad1a4(self + 0x640);
    /* Clear the tail word of the eight slots at offset 0x6b4. */
    SlotAF214 *p = (SlotAF214 *) (self + 0x6b4);
    do {
        p->tail = 0;
        p++;
    } while (p < (SlotAF214 *) (self + 0x6f4));
    DS_VCALL(self, 0x14u, void (*)(ds_ptr), self);
    return self;
}
