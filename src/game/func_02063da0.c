/* Converted from lsw2-cpp (func_02063da0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02063da0 (88 bytes).
 * Names and types are inferred from the binary.
 */
typedef void (*ManagerMethod)(ds_ptr, ds_ptr);

/* Global manager object; its vtable slot at +0xc is the virtual callback. */
typedef struct {
    ds_ptr vtable;} Manager;

ds_ptr func_02063da0(ds_ptr arg0) {
    u8 slot;

    slot = DS_FIELD_R(u8, arg0, 0x1d);
    if (slot != 0) {
        func_02063cc4(DS_ADDR(data_02104434), slot);
    } else {
        if (DS_FIELD_R(ds_ptr, arg0, 0) != 0) {
            func_020b973c(DS_FIELD_R(ds_ptr, arg0, 0));
            DS_FIELD_W(ds_ptr, arg0, 0, 0);
        }
    }
    DS_VCALL(DS_ADDR(data_02104434), 0xC, ManagerMethod, DS_ADDR(data_02104434), arg0);
    return arg0;
}
