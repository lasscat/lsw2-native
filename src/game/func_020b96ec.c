/* Converted from lsw2-cpp (func_020b96ec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020b96ec (80 bytes).
 * Destructor for the objects counted by DS_GLOBAL(u8, data_0210db20): it releases the
 * resource held by the "loaded" flag (bit 2 of the byte at 0x1a), drops the
 * global object counter and hands the object to the manager's virtual
 * entry 3 (DS_GLOBAL(ds_ptr, data_0210db30) -> vtable slot 3), passing the manager itself and
 * the object. The object is returned.
 *
 * Both globals are volatile: the manager's vtable pointer has to be read
 * after the counter update, and marking the counter volatile keeps the
 * volatile read of the manager from being hoisted across that update
 * (2.0/sp1p5 otherwise schedules the load one slot earlier and allocates
 * ip/r3 instead of r3/r2).
 */

ds_ptr func_020b96ec(ds_ptr arg0) {
    if (DS_FIELD_R(u8, arg0, 0x1a) & 4) {
        func_020b93e0(DS_FIELD_R(u16, arg0, 0x18));
    }
    DS_GLOBAL(u8, data_0210db20) -= 1;
    DS_FIELD_R(ds_ptr, data_0210db30, 12)(DS_ADDR(data_0210db30), arg0);
    return arg0;
}
