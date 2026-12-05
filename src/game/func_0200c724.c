/* Converted from lsw2-cpp (func_0200c724) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0200c724 (184 bytes).
 *
 * The object keeps a table of 0x28 byte records at self + 0x1D0; record
 * "index" holds an object pointer.  When the slot is still empty a new object
 * is allocated (0xBC bytes) and constructed, otherwise the old object is
 * destroyed first.  Afterwards the record is flagged (0x1DF), the object is
 * registered (func_0209f53c) and gets its model (func_020ab40c), and the
 * record's counter byte (0x1E1) is updated.
 */

void func_0200c724(ds_ptr self, s32 index, s32 idx, s32 arg3) {
    s32 v = arg3;
    ds_ptr obj;

    if (idx == 3) {
        v = 2;
    }
    if (*DS_PTR(ds_ptr, self + 0x1D0 + idx * 0x28) == 0) {
        obj = func_0205e80c(0xBC, 0, 4);
        if (obj != 0) {
            obj = func_0209f404(obj);
        }
        *DS_PTR(ds_ptr, self + 0x1D0 + idx * 0x28) = obj;
    } else {
        func_0209f590(*DS_PTR(ds_ptr, self + 0x1D0 + idx * 0x28));
        func_0200c894((s32)self, DS_FIELD_R(s8, self + 0x100 + idx * 0x28, 0xE1));
    }
    DS_FIELD_W(u8, self + idx * 0x28, 0x1DF, 1);
    func_0209f53c((s32)*DS_PTR(ds_ptr, self + 0x1D0 + idx * 0x28), (u32)index);
    obj = *DS_PTR(ds_ptr, self + 0x1D0 + idx * 0x28);
    func_020ab40c((s32)(obj + 4), func_0201ca1c(*DS_PTR(u16, obj + 0xAC)));
    func_0200c868((s32)self, v);
    DS_FIELD_W(s8, self + 0x100 + idx * 0x28, 0xE1, v);
}
