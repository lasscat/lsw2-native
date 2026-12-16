/* Converted from lsw2-cpp (func_02054e08) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_card_init(void) {
    CARD_SetPulledOutCallback(DS_ADDR(func_0205509c));
    DS_GLOBAL(s32, data_027e02a8) |= 0x800;
    MIi_LockCard();
    DS_FIELD_W(s32, DS_ADDR(data_02101d78), 4, CARDi_ReadRomID());
    MIi_UnlockCard();
    func_02065600(DS_ADDR(data_02101d8c), 2);
}
