/* Converted from lsw2-cpp (func_02077414) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u32 f_0;
    u8 pad[0x10];} Rec;

enum {
    MODE_OFFSET   = 0xD0,
    LABEL_BASE_A  = 0x1CB,
    LABEL_DEFAULT = 0x29A,
    LABEL_BASE_B  = 0x261,
    LABEL_BASE_C  = 0x243,
    BIAS_MODE0    = 0x16,
};

/* Refreshes the item widget for the current slot according to its mode byte. */
/* local names guessed from callers */
void func_02077414(ds_ptr arg0) {
    s8 idx;
    s32 tab_val;
    s32 bias;
    s32 bit;

    idx = func_02077174(arg0);
    if (DS_FIELD_R(u8, arg0, MODE_OFFSET) == 1) {
        if (func_02086588(DS_ADDR(data_02104d90), idx) == 0) {
            func_02077d04(arg0, 0);
        } else {
            func_02077d04(arg0, DS_FIELD_R(u32, DS_ADDR(data_020eedb0), (u32)idx * 0x14));
        }
        if (func_02086588(DS_ADDR(data_02104d90), idx) != 0 || game_save_is_character_unlocked(DS_ADDR(data_02104d90), idx) != 0) {
            func_02077e60(arg0, idx + LABEL_BASE_A);
        } else {
            func_02077e60(arg0, LABEL_DEFAULT);
        }
        func_02077b7c(arg0);
    } else if (DS_FIELD_R(u8, arg0, MODE_OFFSET) == 0 || DS_FIELD_R(u8, arg0, MODE_OFFSET) == 2) {
        tab_val = DS_FIELD_R(s32, DS_ADDR(data_020ee388), (u32)idx << 2);
        bias    = 0;
        if (DS_FIELD_R(u8, arg0, MODE_OFFSET) == 0) {
            tab_val = DS_FIELD_R(s32, DS_ADDR(data_020ee2f4), (u32)idx << 2);
            bias    = BIAS_MODE0;
        }
        bit = idx + bias;
        if (func_0208671c(DS_ADDR(data_02104d90), bit) != 0) {
            func_02077d04(arg0, 0);
        } else {
            func_02077d04(arg0, tab_val);
        }
        if (DS_FIELD_R(u8, arg0, MODE_OFFSET) == 0 && func_0208671c(DS_ADDR(data_02104d90), bit) != 0) {
            func_02077f04(arg0, idx + LABEL_BASE_B);
        } else {
            func_02077e60(arg0, bit + LABEL_BASE_C);
        }
        if (DS_FIELD_R(u8, arg0, MODE_OFFSET) == 0) {
            func_0207788c(arg0);
        } else {
            func_020779a8(arg0);
        }
    } else {
        func_02077a88(arg0);
    }
}
