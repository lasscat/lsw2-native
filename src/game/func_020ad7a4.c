/* Converted from lsw2-cpp (func_020ad7a4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020ad7a4 (76 bytes).
 * Names and types are inferred from the binary.
 */
void func_020ad7a4(s32 arg0) {
    s32 t;

    func_020ad528(DS_ADDR(data_020fffb0), *((s32 *) (DS_ADDR(data_020ffd20) + (DS_FIELD_R(s32, DS_ADDR(data_0210b320), 0x20) * 4))));
    t                                      = *((s32 *) (DS_ADDR(data_020ffd20) + (arg0 * 4)));
    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x20, arg0);
    func_020ad528(DS_ADDR(data_020fffb8), t);
}
