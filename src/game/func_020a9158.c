/* Converted from lsw2-cpp (func_020a9158) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Per-frame motion update for an object driven by a mode byte at 0x30C.
 * The caller (func_020a0440) runs this and then increments the frame
 * counter at 0x200; func_020a95d4 sets the mode, resets the offset vector
 * at 0x310..0x318, clears 0x200 and 0x31C, and loads the countdown at 0x204.
 *   mode 1: 0x31C = 700 * ds_sin(frames * 170 angle units), whole units.
 *   mode 2: x (0x310) += ds_sin(frames * 100 deg) / 2 and
 *           z (0x318) += ds_cos(frames * 80 deg) / 2; 0x31C = 0.
 *   mode 3: 0x31C = 0.
 * Then, if the countdown is running, it is decremented and on reaching 0
 * the object switches to mode 3 with no countdown.
 */

typedef struct {
    u16 v;
} Angle;

typedef struct {
    u16 v;
} Value16;

enum {
    AMPLITUDE_700_FX = 0x2BC000, /* 700.0 in fx32 */
    HALF_DIVISOR_FX  = 0x2000    /* 2.0 in fx32 */
};

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

/* The s16 sine table at data_020f88c4 uses element stride 2.
 * ARM: `asr r3,r0,#4 ; lsl r3,r3,#2 ; ldrsh ip,[r1,r3]`
 *   = byte offset (a.v>>4)*4 = element (a.v>>4)*2.
 * Cos: `lsl #1 ; add #1 ; lsl #1` = byte (a.v>>4)*4+2 = element (a.v>>4)*2+1. */
static inline s32 sin_of(Angle a) {
    return DS_PTR(const s16, DS_ADDR(data_020f88c4))[(u32) (a.v >> 4) * 2u];
}

static inline s32 cos_of(Angle a) {
    return DS_PTR(const s16, DS_ADDR(data_020f88c4))[(u32) (a.v >> 4) * 2u + 1u];
}

static inline void set_value_31c(ds_ptr self, Value16 h) {
    DS_FIELD_W(u16, self, 0x31C, h.v);
}

void func_020a9158(ds_ptr self) {
    s32 frames_left;

    switch (DS_FIELD_R(u8, self, 0x30C)) {
        case 3: {
            u16 zero = 0;
            set_value_31c(self, (Value16) {zero});
            break;
        }
        case 1:
            set_value_31c(self,
                          (Value16) {fx_mul(sin_of((Angle) {DS_FIELD_R(s32, self, 0x200) * 0xAA}), AMPLITUDE_700_FX) >> 12});
            break;
        case 2: {
            u16 zero = 0;
            DS_FIELD_R(s32, self, 0x310) +=
                FX_Div(sin_of((Angle) {((DS_FIELD_R(s32, self, 0x200) * 100) << 16) / 360}), HALF_DIVISOR_FX);
            DS_FIELD_R(s32, self, 0x318) +=
                FX_Div(cos_of((Angle) {((DS_FIELD_R(s32, self, 0x200) * 80) << 16) / 360}), HALF_DIVISOR_FX);
            set_value_31c(self, (Value16) {zero});
            break;
        }
    }
    frames_left = DS_FIELD_R(s32, self, 0x204);
    if (frames_left != 0) {
        frames_left--;
        DS_FIELD_W(s32, self, 0x204, frames_left);
        if (frames_left == 0) {
            func_020a95d4(self, 3, 0);
        }
    }
}
