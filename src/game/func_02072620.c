/* Converted from lsw2-cpp (func_02072620) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
// Same class as src/auto/func_020719e0.cpp (global manager of DS_GLOBAL(ds_ptr, data_0210b348)).
/* Lowered decl-only C++ vtable class GlobalManager to DS_VCALL */

/* Partial interface: unknown virtuals retain their observed vtable slots.
 * Declarations only: the original vtable remains in the ROM data.
 *
 * Class of the object built by func_020af214.  Its vtable lives at
 * data_02100668 (ten slots, 0x00..0x24); slot 0x04 returns the sub object
 * at offset 0x640 and slot 0x14 is the post construction hook.
 */
/* Lowered decl-only C++ vtable class OwnerAF214 to DS_VCALL */

typedef struct BssDesc72620 {
    u8 field00[0x48];
    u16 field48;} BssDesc72620;

typedef struct Self72620 {
    u8 field00[0x2c];
    ds_ptr field2c;} Self72620;

void func_02072620(ds_ptr self) {
    MB_ReadMultiBootParentBssDesc(self->field2c, 0x200, 0x7c, 0, 0);
    DS_FIELD_R(u16, self->field2c, 0x48)++;
    DS_GLOBAL(ds_ptr, data_0210b348)->unknown48(0x4e20);
    DS_GLOBAL(ds_ptr, data_0210b348)->unknown30(0x400141);
    if (DS_GLOBAL(ds_ptr, data_0210b348)->unknown00() == 0) {
        do {
            func_02072cd0();
        } while (DS_GLOBAL(ds_ptr, data_0210b348)->unknown00() == 0);
    }
    ds_ptr obj = (ds_ptr)func_0205e80c(0x704, 3, 4);
    if (obj != 0) {
        obj = func_020af214(obj);
    }
    DS_GLOBAL(ds_ptr, data_021092f4) = obj;
}
