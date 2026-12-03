/* Converted from lsw2-cpp (func_020b4080) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020b4080 (740 bytes).
 *
 * Sound module teardown.  arg0 selects one of the three sound objects
 * stored in DS_ADDR(data_0210daf4)[2..4]; the object being worked on is kept in the
 * global DS_GLOBAL(ds_ptr, data_0210daf0).  The object holds
 *   +0x00  pointer to an array of 0x24 byte records,
 *   +0x04  pointer to an array of 0x20 byte voice records,
 *   +0x08  heap block,
 *   +0x0c  pointer to an array of heap blocks,
 *   +0x18  counter,
 *   +0x25  state byte (1 or 2 while the sound is still playing),
 *   +0x26  flags (bit 2 selects the full teardown),
 *   +0x2d  flags (bit 7 enables the teardown),
 *   +0x2f  number of voice records,
 *   +0x30  number of 0x24 byte records,
 *   +0x31  number of heap blocks,
 *   +0x39  channel id.
 */

void func_020b4080(s32 arg0) {
    s32 i;
    s32 k;
    s32 bit;
    u8 *rec;
    ds_ptr obj;
    void **arr;
    s32 p;

    if (arg0 == 4) {
        for (i = 0; i < 3; i++) {
            func_020b4080(i);
        }
        return;
    }
    obj = DS_ADDR(data_0210daf4)[arg0 + 2];
    if (obj == NULL) {
        return;
    }
    DS_GLOBAL(ds_ptr, data_0210daf0) = obj;
    func_020b5ba8(6, 0, 1);
    if ((u8) (DS_FIELD_R(u8, data_0210daf0, 0x25) + 0xFF) <= 1) {
        u32 mask = 0;
        for (i = 0; i < 16; i++) {
            if (DS_FIELD_R(u8, data_0210daf0, 0x39) == (DS_ADDR(data_0210dc20))[i + 4]) {
                func_020bb488(i);
                mask |= 1 << i;
            }
            SND_StopTimer(mask, 0, 0, 0);
        }
        DS_FIELD_W(u8, data_0210daf0, 0x25, 0);
    }
    if (DS_FIELD_R(u8, data_0210daf0, 0x2d) & 0x80) {
        if (DS_FIELD_R(u8, data_0210daf0, 0x26) & 4) {
            for (i = 1; i < DS_FIELD_R(u8, data_0210daf0, 0x2f) + 1; i++) {
                rec = (u8 *) DS_FIELD_R(u32, data_0210daf0, 4) + i * 0x20;
                if (rec[3] & 1) {
                    func_0205e5b0(*(u32 *) (rec + 0xc));
                }
                if (rec[3] & 2) {
                    func_0205e5b0(*(u32 *) (rec + 0x10));
                }
                for (bit = 0; bit < 3; bit++) {
                    if (rec[3] & (4 << bit)) {
                        func_0205e5b0(((u32 *) (rec + 0x14))[bit]);
                    }
                }
            }
            for (i = 1; i < DS_FIELD_R(u8, data_0210daf0, 0x30) + 1; i++) {
                arr = *(void **) ((s8 *) DS_GLOBAL(ds_ptr, data_0210daf0) + 0);
                p   = *(s32 *) ((s8 *) arr + i * 0x24);
                if (p != 0) {
                    func_0205e5b0(p);
                    arr                                  = *(void **) ((s8 *) DS_GLOBAL(ds_ptr, data_0210daf0) + 0);
                    *(s32 *) ((s8 *) arr + i * 0x24) = 0;
                }
            }
            for (k = 0; k < DS_FIELD_R(u8, data_0210daf0, 0x31); k++) {
                arr = *(void **) ((s8 *) DS_GLOBAL(ds_ptr, data_0210daf0) + 0xc);
                func_0205e5b0(((u32 *) arr)[k]);
            }
            func_0205e5b0(DS_FIELD_R(u32, data_0210daf0, 8));
            DS_FIELD_W(u32, data_0210daf0, 8, 0);
            func_0205e5b0(DS_FIELD_R(u32, data_0210daf0, 4));
            DS_FIELD_W(u32, data_0210daf0, 4, 0);
            func_0205e5b0(DS_FIELD_R(u32, data_0210daf0, 0));
            DS_FIELD_W(u32, data_0210daf0, 0, 0);
            func_0205e5b0(DS_FIELD_R(u32, data_0210daf0, 0xc));
            DS_FIELD_W(u32, data_0210daf0, 0xc, 0);
            p                                    = (s32) DS_ADDR(data_0210daf4)[arg0 + 2];
            func_0205e5b0(p);
            DS_ADDR(data_0210daf4)[arg0 + 2] = 0;
            DS_GLOBAL(ds_ptr, data_0210daf0)           = NULL;
        } else {
            DS_ADDR(data_0210daf4)[arg0 + 2]                = 0;
            DS_GLOBAL(ds_ptr, data_0210daf0)                          = NULL;
            DS_FIELD_W(s32, DS_ADDR(data_0210daf0), 0x18, 0);
        }
    }
    if (arg0 != 1) {
        return;
    }
    func_020b4018(0);
}
