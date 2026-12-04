/* Converted from lsw2-cpp (func_020aeed0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020aeed0 (248 bytes).
 * WH_StateInMeasureChannel: pick the first usable radio channel.
 */

u16 func_020aeed0(u16 channel) {
    u32 allowed;
    u16 ch;
    s32 measured;

    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x48, 0x18);
    allowed                                = WM_GetAllowedChannel();
    if (allowed == 0x8000) {
        func_020ad8b4(3);
        func_020ad528(DS_ADDR(data_021003ec));
        func_020ad7a4(9);
        return 3;
    }
    if (allowed == 0) {
        func_020ad8b4(0x16);
        func_020ad528(DS_ADDR(data_02100424));
        func_020ad7a4(9);
        return 0x18;
    }
    ch = channel;
    while ((allowed & (1 << (ch - 1))) == 0) {
        ch = ch + 1;
        if (ch > 0x10) {
            return 0x18;
        }
    }
    measured = func_020af088(DS_ADDR(func_020aefc8), ch);
    if (measured != 2) {
        func_020ad528(DS_ADDR(data_02100454), measured);
        return measured;
    }
    func_020ad528(DS_ADDR(data_02100474));
    return measured;
}
