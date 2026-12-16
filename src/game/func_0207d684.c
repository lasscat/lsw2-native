/* Converted from lsw2-cpp (func_0207d684) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0207d684 (0x274 bytes).
 * Names and types are inferred from the binary.
 */
void func_0207d684(ds_ptr arg0) {
    ds_ptr self = arg0;

    switch (DS_FIELD_R(u8, self, 0x27)) {
        case 2:
        case 5:
        case 6:
        case 9:
        case 12:
            break;
        case 4:
            if (func_0207dee4(self)) {
                return;
            }
            if (func_0207e050(self)) {
                return;
            }
            if (func_0207e108(self)) {
                return;
            }
            func_0207e460(self);
            break;
        case 8:
            if (!func_0207dba4()) {
                return;
            }
            if (func_0207df90(self)) {
                return;
            }
            if (func_0207e050(self)) {
                return;
            }
            if (func_0207e108(self)) {
                return;
            }
            func_0207e460(self);
            break;
        case 10:
            if (!func_0207dba4()) {
                return;
            }
            if (func_0207e050(self)) {
                return;
            }
            if (func_0207e108(self)) {
                return;
            }
            func_0207e460(self);
            break;
        case 11:
            if (!func_0207dba4()) {
                return;
            }
            game_state_queue_slot_message(DS_ADDR(data_02102900), 0, 0x1D, 0);
            if (func_0207e108(self)) {
                return;
            }
            game_state_queue_slot_message(DS_ADDR(data_02102900), 0, 0x1E, 0);
            func_0207e460(self);
            break;
        case 13:
            if (!func_0207ea0c(self)) {
                DS_FIELD_W(u8, self, 0x27, 0xE);
            }
            break;
        case 14:
            if (!func_0207dba4()) {
                return;
            }
            game_state_queue_slot_message(DS_ADDR(data_02102900), 0, 0x1E, 0);
            func_0207e460(self);
            break;
        case 15:
            if (!func_0207edb0(self)) {
                DS_FIELD_W(u8, self, 0x27, 0x10);
            }
            break;
        case 16:
            if (!func_0207dba4()) {
                return;
            }
            game_state_queue_slot_message(DS_ADDR(data_02102900), 0, 0x1F, 0);
            if (func_0207e590(self)) {
                return;
            }
            game_state_queue_slot_message(DS_ADDR(data_02102900), 0, 0x20, 0);
            func_0207e840(self);
            break;
        case 17:
            if (!func_0207f0f0(self)) {
                DS_FIELD_W(u8, self, 0x27, 0x12);
            }
            break;
        case 18:
            if (!func_0207dba4()) {
                return;
            }
            game_state_queue_slot_message(DS_ADDR(data_02102900), 0, 0x20, 0);
            func_0207e840(self);
            break;
        case 7:
            func_0207de00(self);
            break;
        case 0:
            func_0207d8f8(self);
            break;
        case 1:
            func_0207da48(self);
            break;
        case 3:
            func_0207dbfc(self);
            break;
    }
}
