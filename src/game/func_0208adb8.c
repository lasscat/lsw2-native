/* Converted from lsw2-cpp (func_0208adb8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* func_0208adb8 (USA ARM9, 0x0208adb8, 292 bytes).
 * Maps the characters of a string to font table entries (0x2000 is added to both
 * tables) and writes the two u16 results per character into the output buffer. */

void func_0208adb8(s32 arg0, ds_ptr out, ds_ptr str_va) {
    s8 *str = (str_va != 0u) ? DS_PTR(s8, str_va) : NULL;
    u32 len;
    u32 i;
    s8 c;
    s32 val;
    u16 *p;
    u16 a;
    u16 b;

    len = (u32) func_020e0db0(str_va);
    p   = DS_PTR(u16, out);
    i   = 0;
    for (; i < len; i++) {
        c   = str[i];
        val = 0xa;
        switch (c) {
            case '0':
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
            case '9':
                val = (u16) (c - '0');
                break;
            case '/':
                val = 0xb;
                break;
            case '.':
                val = 0xc;
                break;
            case ' ':
                val = 0xe;
                break;
            case ':':
                val = 0xd;
                break;
            default:
                break;
        }
        a       = DS_PTR(u16, DS_ADDR(data_020f0280))[val];
        b       = DS_PTR(u16, DS_ADDR(data_020f029e))[val];
        p[0]    = a + 0x2000;
        p[0x20] = b + 0x2000;
        p++;
    }
}
