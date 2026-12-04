/* Converted from lsw2-cpp (func_020100ec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Apply a selected table record: configure the +0xD4 component, ensure the
 * optional 0x30-byte control block, then copy fields from the nested +0xDC
 * record. The meanings of those record fields are not established here.
 */
void func_020100ec(ds_ptr self, ds_ptr tableEntry, s32 entryIndex) {
    s32 controlBlock;
    ds_ptr nestedRecord;
    ds_ptr selectedRecord;

    func_0209f55c(self + 0xD4u, (s32)DS_FIELD_R(u16, tableEntry, 4), (s16)entryIndex);
    if ((DS_FIELD_R(u16, self, 0xC) != 0x40u) && (DS_FIELD_R(s32, self, 0x190) == 0)) {
        controlBlock = func_0205e80c(0x30, 0, 4);
        if (controlBlock != 0) {
            func_0205c324(controlBlock);
        }
        DS_FIELD_W(s32, self, 0x190, controlBlock);
        func_02010a24(self, DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, DS_ADDR(data_020eb7b8), (u32)entryIndex * 8u), 4));
        if ((DS_FIELD_R(u16, self, 0xC) & 3u) != 0u) {
            func_0205c628(DS_FIELD_R(ds_ptr, self, 0x190), 1);
        }
    }
    nestedRecord = DS_FIELD_R(ds_ptr, self, 0xDC);
    selectedRecord = nestedRecord + DS_FIELD_R(u32, nestedRecord + (u32)DS_FIELD_R(u16, nestedRecord, 0xE), 0xC);
    DS_FIELD_W(s32, self, 0x1A4, DS_FIELD_R(s32, selectedRecord, 0x38));
    DS_FIELD_W(s16, self, 0x198, DS_FIELD_R(s16, selectedRecord, 0x2C));
    DS_FIELD_W(s16, self, 0x19A, DS_FIELD_R(s16, selectedRecord, 0x2E));
    DS_FIELD_W(s16, self, 0x19C, DS_FIELD_R(s16, selectedRecord, 0x30));
    DS_FIELD_W(s16, self, 0x19E, DS_FIELD_R(s16, selectedRecord, 0x32));
    DS_FIELD_W(s16, self, 0x1A0, DS_FIELD_R(s16, selectedRecord, 0x34));
    DS_FIELD_W(s16, self, 0x1A2, DS_FIELD_R(s16, selectedRecord, 0x36));
    DS_FIELD_W(u16, self, 0x1A8, (u16)(DS_FIELD_R(u16, self, 0x1A8) | 1u));
}
