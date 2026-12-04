/* Converted from lsw2-cpp (func_0208e190) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad000[0x6BB];
    u8 f6BB;
    u8 pad6BC[7];
    u8 f6C3;
    u8 pad6C4[0x26];
    u16 f6EA;
    u8 pad6EC[4];
    u16 f6F0;} Sub;

typedef struct {
    u8 pad00[0x24];
    u16 f24;
    u16 f26;
    u16 f28;} Res;

u32 func_0208e190(ds_ptr s_va) {
    Sub *s = (s_va != 0u) ? DS_PTR(Sub, s_va) : NULL;
    u32 v;
    u32 w;

    v = DS_FIELD_R(u8, DS_ADDR(data_020ef580), (u32)(s16)s->f6BB * 0x18u);
    if (v == 0x20) {
        w = s->f6F0;
        if (w != 0xFA) {
            w = DS_PTR(Res, func_0208dad8(w))->f24;
            if (w != 0x1F) {
                v = w;
            }
        }
        if (v == 0x20) {
            w = s->f6EA;
            if (w != 0xFA) {
                v = DS_PTR(Res, func_0208dad8(w))->f28;
            }
        }
        switch (DS_FIELD_R(u8, DS_ADDR(data_020f6bab), (u32)(s16)s->f6C3 * 0x24u)) {
            case 0:
            case 2:
                switch (v) {
                    case 4:
                    case 5:
                        v = 2;
                        break;
                }
                break;
            case 1:
                switch (v) {
                    case 2:
                        v = 0;
                        break;
                }
                break;
            case 3:
                switch (v) {
                    case 2:
                    case 4:
                    case 5:
                        v = 0;
                        break;
                }
                break;
        }
    }
    return v;
}
