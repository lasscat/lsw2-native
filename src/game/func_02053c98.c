/* Converted from lsw2-cpp (func_02053c98) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* func_02053010 takes its first argument as a two byte struct by value.
 * mwccarm therefore materialises that halfword in the argument register
 * with "ldrh / strh / ldr" through the scratch slot below sp instead of a
 * plain ldrh, which is what the original code does.
 *
 * arg0 points at the two index words that func_020531d8 turns into a table
 * entry; the entry's first halfword is the value passed on in r0.
 * The word at arg0[0] is the fifth (stack) argument of func_02053010.
 */
s32 func_02053c98(s32 arg0, s32 arg1, s32 arg2) {
    ds_ptr entry = func_020531d8(arg0);
    s32 flag     = func_02053964(arg0);

    func_02053010(DS_FIELD_R(u16, entry, 0), flag, arg1, arg2,
                  DS_FIELD_R(s32, arg0, 0));
    return flag;
}
