/* Converted from lsw2-cpp (func_020b4364) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Interpreter for the packed shape/letter byte code stored in the object at
 * DS_GLOBAL(ds_ptr, data_0210daf0).  The object keeps
 *   +0x08  a table of byte indices,
 *   +0x0c  a table of code pointers,
 *   +0x14  the current code pointer,
 *   +0x1e  a 16 bit counter,
 *   +0x28  the index selected by the caller.
 *
 * Every code byte carries its length class in the top two bits:
 *   0 -> 1 byte, 1 -> 2 bytes, 2 -> 3/4 bytes, 3 -> 3..6 bytes.
 * The loop is written with an explicit test label so that the compiled code
 * keeps the test at the end of the loop, as in the original binary.
 */
void func_020b4364(s32 arg0, u8 arg1, u32 arg2) {
    u32 i;
    u8 *p;
    u8 *q;
    u8 *t;
    u8 op;
    u8 fl;
    u8 idx;
    u8 *lut8;
    u32 *lut32;

    if (DS_FIELD_R(ds_ptr, DS_ADDR(data_0210dafc), arg0 * 4) == NULL) {
        return;
    }
    DS_GLOBAL(ds_ptr, data_0210daf0)                         = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210dafc), arg0 * 4);
    DS_FIELD_W(u8, data_0210daf0, 0x28, arg1);
    idx                                   = DS_FIELD_R(u8, data_0210daf0, 0x28);
    lut8                                  = DS_FIELD_R(ds_ptr, data_0210daf0, 0x8);
    lut32                                 = DS_FIELD_R(ds_ptr, data_0210daf0, 0xC);
    q                                     = (u8 *) lut32[lut8[idx]];
    DS_FIELD_W(u16, data_0210daf0, 0x1E, (u16) (*q + 1));
    DS_FIELD_W(u32, data_0210daf0, 0x14, (u32) (q + 1));
    i                                     = 0;
    goto L_test;
L_body:
    p = (u8 *) DS_FIELD_R(u32, data_0210daf0, 0x14);
    if (*p != 0) {
        do {
            DS_FIELD_W(u32, data_0210daf0, 0x14, DS_FIELD_R(u32, data_0210daf0, 0x14) + 1);
            op                                    = *p;
            switch (op >> 6) {
                case 0:
                    break;
                case 1:
                    DS_FIELD_W(u32, data_0210daf0, 0x14, DS_FIELD_R(u32, data_0210daf0, 0x14) + 1);
                    break;
                case 2:
                    if (*((u8 *) DS_FIELD_R(u32, data_0210daf0, 0x14)) & 0x80) {
                        DS_FIELD_W(u32, data_0210daf0, 0x14, DS_FIELD_R(u32, data_0210daf0, 0x14) + 1);
                    }
                    DS_FIELD_W(u32, data_0210daf0, 0x14, DS_FIELD_R(u32, data_0210daf0, 0x14) + 2);
                    break;
                case 3:
                    t  = (u8 *) DS_FIELD_R(u32, data_0210daf0, 0x14);
                    fl = *t;
                    t += 2;
                    DS_FIELD_W(u32, data_0210daf0, 0x14, (u32) t);
                    if (fl & 0x20) {
                        DS_FIELD_W(u32, data_0210daf0, 0x14, DS_FIELD_R(u32, data_0210daf0, 0x14) + 1);
                    }
                    if (fl & 0x40) {
                        DS_FIELD_W(u32, data_0210daf0, 0x14, DS_FIELD_R(u32, data_0210daf0, 0x14) + 1);
                    }
                    if (fl & 0x80) {
                        DS_FIELD_W(u32, data_0210daf0, 0x14, DS_FIELD_R(u32, data_0210daf0, 0x14) + 1);
                    }
                    break;
            }
            p = (u8 *) DS_FIELD_R(u32, data_0210daf0, 0x14);
        } while (*p != 0);
    }
    DS_FIELD_W(u32, data_0210daf0, 0x14, DS_FIELD_R(u32, data_0210daf0, 0x14) + 1);
    i++;
    DS_FIELD_W(u16, data_0210daf0, 0x1E, (u16) (DS_FIELD_R(u16, data_0210daf0, 0x1E) - 1));
L_test:
    if (i < arg2) {
        goto L_body;
    }
    DS_FIELD_W(u8, data_0210daf0, 0x27, DS_FIELD_R(u8, data_0210daf0, 0x2C));
    DS_FIELD_W(u8, data_0210daf0, 0x32, 0);
    DS_FIELD_W(u8, data_0210daf0, 0x33, (u8) (DS_FIELD_R(u8, data_0210daf0, 0x28) + 1));
    DS_FIELD_W(u8, data_0210daf0, 0x34, 0);
    DS_FIELD_W(u8, data_0210daf0, 0x35, 0);
}
