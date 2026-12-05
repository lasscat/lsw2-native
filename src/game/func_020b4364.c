/* Converted from lsw2-cpp (func_020b4364) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Interpreter for the packed shape/letter byte code stored in the object at
 * DS_FIELD_R(ds_ptr, DS_ADDR(data_0210daf0), 0).  The object keeps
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
    ds_ptr slot = DS_ADDR(data_0210daf0);
    ds_ptr entry = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210dafc), (u32) arg0 * 4);
    ds_ptr obj;
    ds_ptr p;
    ds_ptr q;
    ds_ptr t;
    ds_ptr lut8;
    ds_ptr lut32;
    u32 i;
    u8 op;
    u8 fl;
    u8 idx;

    if (entry == 0u) {
        return;
    }
    DS_FIELD_W(ds_ptr, slot, 0, entry);
    obj = DS_FIELD_R(ds_ptr, slot, 0);
    DS_FIELD_W(u8, obj, 0x28, arg1);
    idx    = DS_FIELD_R(u8, obj, 0x28);
    lut8   = DS_FIELD_R(ds_ptr, obj, 0x8);
    lut32  = DS_FIELD_R(ds_ptr, obj, 0xC);
    q      = DS_FIELD_R(ds_ptr, lut32, (u32) DS_FIELD_R(u8, lut8, idx) * 4);
    DS_FIELD_W(u16, obj, 0x1E, (u16) (DS_FIELD_R(u8, q, 0) + 1));
    DS_FIELD_W(ds_ptr, obj, 0x14, q + 1);
    i = 0;
    goto L_test;
L_body:
    p = DS_FIELD_R(ds_ptr, obj, 0x14);
    if (DS_FIELD_R(u8, p, 0) != 0) {
        do {
            DS_FIELD_W(ds_ptr, obj, 0x14, DS_FIELD_R(ds_ptr, obj, 0x14) + 1);
            op = DS_FIELD_R(u8, p, 0);
            switch (op >> 6) {
                case 0:
                    break;
                case 1:
                    DS_FIELD_W(ds_ptr, obj, 0x14, DS_FIELD_R(ds_ptr, obj, 0x14) + 1);
                    break;
                case 2:
                    if (DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, obj, 0x14), 0) & 0x80) {
                        DS_FIELD_W(ds_ptr, obj, 0x14, DS_FIELD_R(ds_ptr, obj, 0x14) + 1);
                    }
                    DS_FIELD_W(ds_ptr, obj, 0x14, DS_FIELD_R(ds_ptr, obj, 0x14) + 2);
                    break;
                case 3:
                    t  = DS_FIELD_R(ds_ptr, obj, 0x14);
                    fl = DS_FIELD_R(u8, t, 0);
                    t += 2;
                    DS_FIELD_W(ds_ptr, obj, 0x14, t);
                    if (fl & 0x20) {
                        DS_FIELD_W(ds_ptr, obj, 0x14, DS_FIELD_R(ds_ptr, obj, 0x14) + 1);
                    }
                    if (fl & 0x40) {
                        DS_FIELD_W(ds_ptr, obj, 0x14, DS_FIELD_R(ds_ptr, obj, 0x14) + 1);
                    }
                    if (fl & 0x80) {
                        DS_FIELD_W(ds_ptr, obj, 0x14, DS_FIELD_R(ds_ptr, obj, 0x14) + 1);
                    }
                    break;
            }
            p = DS_FIELD_R(ds_ptr, obj, 0x14);
        } while (DS_FIELD_R(u8, p, 0) != 0);
    }
    DS_FIELD_W(ds_ptr, obj, 0x14, DS_FIELD_R(ds_ptr, obj, 0x14) + 1);
    i++;
    DS_FIELD_W(u16, obj, 0x1E, (u16) (DS_FIELD_R(u16, obj, 0x1E) - 1));
L_test:
    if (i < arg2) {
        goto L_body;
    }
    DS_FIELD_W(u8, obj, 0x27, DS_FIELD_R(u8, obj, 0x2C));
    DS_FIELD_W(u8, obj, 0x32, 0);
    DS_FIELD_W(u8, obj, 0x33, (u8) (DS_FIELD_R(u8, obj, 0x28) + 1));
    DS_FIELD_W(u8, obj, 0x34, 0);
    DS_FIELD_W(u8, obj, 0x35, 0);
}
