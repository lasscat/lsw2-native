/* Converted from lsw2-cpp (func_020b96ec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020b96ec (80 bytes).
 * Destructor for the objects counted by DS_GLOBAL(u8, data_0210db20): it releases the
 * resource held by the "loaded" flag (bit 2 of the byte at 0x1a), drops the
 * global object counter and hands the object to the callback stored at offset
 * 0xC of the manager pointed to by DS_GLOBAL(ds_ptr, data_0210db30), passing
 * the address of that global (0x0210db30) and the object. The object is returned.
 *
 * The manager pointer is read from the global itself (not from a vtable at +0),
 * so the callback is dispatched with DS_ICALL after the counter update.
 */

typedef void (*callback_fn)(ds_ptr, ds_ptr);

ds_ptr func_020b96ec(ds_ptr arg0) {
    if (DS_FIELD_R(u8, arg0, 0x1a) & 4) {
        func_020b93e0(DS_FIELD_R(u16, arg0, 0x18));
    }
    DS_GLOBAL(u8, data_0210db20) -= 1;
    DS_ICALL(DS_FIELD_R(ds_ptr, DS_GLOBAL(ds_ptr, data_0210db30), 0xC),
             callback_fn, DS_ADDR(data_0210db30), arg0);
    return arg0;
}
