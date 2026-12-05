/* Converted from lsw2-cpp (func_020b7f90) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020b7f90 (380 bytes).
 *
 * Sound object channel update.  arg0 selects one of the 16 channel records
 * that live at +0x4bc of the sound object (DS_GLOBAL(ds_ptr, data_0210daf0)); every record is
 * 0x20 bytes and holds the voice slot index at +0xa, a state byte at +0xb and
 * a flag byte at +0x11.  The voice slots themselves are 0x24 bytes and start
 * at +0x44 of the object.
 *
 * arg1 bit 4 selects a "quiet" update; the remaining low bits select the
 * operation (stop, fade down, fade down with an extra check, fade out).
 */

void func_020b7f90(u8 arg0, u32 arg1) {
    ds_ptr rec;
    u8 var;
    u8 idx;

    var = (arg1 & 0x10) ? 1 : 0;
    if (arg0 == 0xff) {
        return;
    }

    rec = DS_GLOBAL(ds_ptr, data_0210daf0) + 0x4bc + arg0 * 0x20;
    idx = DS_FIELD_R(u8, rec, 0xa);
    if (idx != 0xff) {
        ds_ptr p = DS_GLOBAL(ds_ptr, data_0210daf0) + 0x44 + idx * 0x24;
        if (arg0 == DS_FIELD_R(u8, p, 0) && var == 0) {
            var = 0xff;
            DS_FIELD_W(u8, p, 0, 0xff);
        }
    }

    switch ((u8) (arg1 & ~0x10)) {
        case 0:
            SND_StopTimer(1 << arg0, 0, 0, 0);
            DS_FIELD_W(u8, rec, 0xa, 0xff);
            DS_FIELD_W(u8, rec, 0xb, 0);
            DS_FIELD_W(u8, rec, 0x11, DS_FIELD_R(u8, rec, 0x11) & ~3);
            func_020bb488(arg0, DS_FIELD_R(u8, DS_GLOBAL(ds_ptr, data_0210daf0), 0x39));
            break;
        case 1:
            DS_FIELD_W(u8, rec, 0xb, DS_FIELD_R(u8, rec, 0xb) | 2);
            DS_FIELD_W(u8, DS_ADDR(data_0210dc34), arg0,
                       DS_FIELD_R(u8, DS_ADDR(data_0210dc34), arg0) >> 1);
            break;
        case 2:
            DS_FIELD_W(u8, rec, 0xb, DS_FIELD_R(u8, rec, 0xb) | 2);
            DS_FIELD_W(u8, DS_ADDR(data_0210dc34), arg0,
                       DS_FIELD_R(u8, DS_ADDR(data_0210dc34), arg0) >> 1);
            {
                ds_ptr ent = DS_FIELD_R(ds_ptr, DS_GLOBAL(ds_ptr, data_0210daf0), 4);
                ds_ptr q;
                ent = ent + DS_FIELD_R(u8, rec, 5) * 32;
                q = DS_FIELD_R(ds_ptr, ent, 0x14);
                if (q != 0 && !(DS_FIELD_R(u8, q, 8) & 2) && (DS_FIELD_R(u8, rec, 0xb) & 8)) {
                    return;
                }
            }
            DS_FIELD_W(u8, rec, 0xb, DS_FIELD_R(u8, rec, 0xb) | 4);
            break;
        case 3:
            DS_FIELD_W(u8, rec, 0xb, DS_FIELD_R(u8, rec, 0xb) | 6);
            DS_FIELD_W(u8, DS_ADDR(data_0210dc34), arg0,
                       DS_FIELD_R(u8, DS_ADDR(data_0210dc34), arg0) >> 1);
            break;
    }
}
