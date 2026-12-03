/* Converted from lsw2-cpp (func_020ae9c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Connection state machine.
 *
 * field 0x2 of the object selects a one-shot error path (values 1, 11 and 12
 * print a message and pick state 9); a zero field falls through to the
 * per-state handler selected by the u16 at offset 8 (a jump table with the
 * default arm handling the unknown states). */

void func_020ae9c8(ds_ptr arg0) {
    if (DS_FIELD_R(u16, arg0, 2) != 0) {
        func_020ad8b4(DS_FIELD_R(u16, arg0, 2));
        if (DS_FIELD_R(u16, arg0, 2) == 0xc) {
            func_020ad528(DS_ADDR(data_02100284));
            func_020ad7a4(9);
            return;
        }
        if (DS_FIELD_R(u16, arg0, 2) == 0xb) {
            func_020ad528(DS_ADDR(data_021002b4));
            func_020ad7a4(9);
            return;
        }
        if (DS_FIELD_R(u16, arg0, 2) == 1) {
            func_020ad528(DS_ADDR(data_021002e0));
            func_020ad7a4(9);
            return;
        }
        return;
    }
    switch (DS_FIELD_R(u16, arg0, 8)) {
        case 7:
            func_020ad7a4(4);
            if (func_020aeb40() == 0) {
                func_020ad528(DS_ADDR(data_02100308));
                func_020ad7a4(3);
                return;
            }
            DS_FIELD_W(u16, DS_ADDR(data_0210b320), 0x8, DS_FIELD_R(u16, arg0, 0xa));
            DS_FIELD_W(u16, DS_ADDR(data_0210b320), 0xe, DS_FIELD_R(u16, DS_ADDR(data_0210b320), 0xe) | (1 << DS_FIELD_R(u16, arg0, 0xa)));
            break;
        case 6:
            if (DS_FIELD_R(u16, arg0, 2) != 0) {
                func_020ad8b4(DS_FIELD_R(u16, arg0, 2));
            }
            return;
        case 8:
            break;
        case 9:
            func_020ad528(DS_ADDR(data_02100328));
            func_020ad7a4(8);
            DS_FIELD_W(u16, DS_ADDR(data_0210b320), 0xe, DS_FIELD_R(u16, DS_ADDR(data_0210b320), 0xe) & ~(1 << DS_FIELD_R(u16, arg0, 0xa)));
            break;
        default:
            func_020ad528(DS_ADDR(data_02100344), DS_FIELD_R(u16, arg0, 8), func_020af0a8(DS_FIELD_R(u16, arg0, 8)));
            break;
    }
    DS_FIELD_W(s32, DS_ADDR(data_0210b320), 0x48, 0x23);
}
