/* Converted from lsw2-cpp (func_020b9434) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b9434(s32 arg0, s32 arg1, s32 arg2) {
    switch (arg0) {                                 /* switch 1; irregular */
        case 0:                                         /* switch 1 */
        case 1:                                         /* switch 1 */
            switch (arg1) {                             /* switch 2; irregular */
                case 0:                                     /* switch 2 */
                    DS_FIELD_W(u8, DS_ADDR(data_0210db14), 0xA, (u8) (DS_FIELD_R(u8, DS_ADDR(data_0210db14), 0xA) | 2));
                    return;
                case 1:                                     /* switch 2 */
                    DS_FIELD_W(u8, DS_ADDR(data_0210db14), 0xA, (u8) (DS_FIELD_R(u8, DS_ADDR(data_0210db14), 0xA) | 0x10));
                    func_020b4768(0, 0xFF, 0x80, 4);
                    return;
                case 2:                                     /* switch 2 */
                    func_020b4768(0, 0xFF, 0x80, 4);
                    return;
            }
            break;
        case 4:                                         /* switch 1 */
            if (arg2 != 1) {
                return;
            }
            DS_FIELD_W(s32, DS_ADDR(data_0210db14), 4, arg1);
            DS_FIELD_W(u8, DS_ADDR(data_0210db14), 0xA, (u8) (DS_FIELD_R(u8, DS_ADDR(data_0210db14), 0xA) | 4));
            return;
    }
}
