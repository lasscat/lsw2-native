/* Converted from lsw2-cpp (func_020636fc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 type;
    u8 flag;
    s16 cur;
    s16 delta;
    s16 min;
    s16 max;} Entry;

void func_020636fc(s32 arg0, u32 arg1) {
    Entry *p = DS_PTR(Entry, (u32)DS_ADDR(data_021043c4) + (u32)arg0 * 0x32u + (u32)arg1 * 0xAu);

    if (p->type == 3) {
        return;
    }
    p->cur = p->cur + p->delta;
    if (p->cur < p->min) {
        p->cur = p->min;
    } else if (p->cur > p->max) {
        p->cur = p->max;
    }
    switch (p->type) {
        case 0:
            if (p->delta < 0) {
                if (p->cur <= p->min) {
                    p->type = 3;
                }
            } else {
                if (p->cur >= p->max) {
                    p->type = 3;
                }
            }
            if (p->type == 3 && p->flag != 0) {
                func_020675d8(DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x38C), 4) + 0x28,
                              p->flag);
            }
            break;
        case 1:
            if (p->delta < 0) {
                if (p->cur <= p->min) {
                    p->cur = p->max;
                }
            } else {
                if (p->cur >= p->max) {
                    p->cur = p->min;
                }
            }
            break;
        case 2:
            if (p->delta < 0) {
                if (p->cur <= p->min) {
                    p->delta = 0;
                }
            } else {
                if (p->cur >= p->max) {
                    p->delta = 0;
                }
            }
            break;
    }
    func_02063868(arg0, arg1);
}
