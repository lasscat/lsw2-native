/* Converted from lsw2-cpp (func_0206acd8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0206acd8 (228 bytes).
 * Names and types are inferred from the binary.
 */
/* Animate the viewport Y limits in five-pixel steps: the source values at 0xC
 * and 0x10 move oppositely, and func_0206af28 converts them to 191-y
 * coordinates. At either endpoint, clear the progress flag and update the
 * shared 0x200 resource bit. */
void func_0206acd8(ds_ptr transition_state) {
    s16 inverted_y2_before_step;

    if ((DS_FIELD_R(u8, transition_state, 8) != 0) && (DS_FIELD_R(u8, transition_state, 7) != 0)) {
        game_display_clear_control_bits(DS_ADDR(data_02101b78), 0x200);
        if (DS_FIELD_R(u8, transition_state, 6) != 0) {
            inverted_y2_before_step                  = DS_FIELD_R(s16, transition_state, 0xC);
            DS_FIELD_W(s16, transition_state, 0xC, (s16) (inverted_y2_before_step + 5));
            DS_FIELD_W(s16, transition_state, 0x10, (s16) (DS_FIELD_R(s16, transition_state, 0x10) - 5));
            if ((s32) DS_FIELD_R(s16, transition_state, 0xC) >= 0x1B) {
                DS_FIELD_W(s16, transition_state, 0xC, 0x1B);
                DS_FIELD_W(s16, transition_state, 0x10, 0xA5);
                DS_FIELD_W(u8, transition_state, 7, 0U);
            }
            func_0206af28(transition_state);
            return;
        }
        inverted_y2_before_step                  = DS_FIELD_R(s16, transition_state, 0xC);
        DS_FIELD_W(s16, transition_state, 0xC, (s16) (inverted_y2_before_step - 5));
        DS_FIELD_W(s16, transition_state, 0x10, (s16) (DS_FIELD_R(s16, transition_state, 0x10) + 5));
        if ((s32) DS_FIELD_R(s16, transition_state, 0xC) <= 0) {
            DS_FIELD_W(s16, transition_state, 0xA, 0);
            DS_FIELD_W(s16, transition_state, 0xC, 0);
            DS_FIELD_W(s16, transition_state, 0xE, 0xFF);
            DS_FIELD_W(s16, transition_state, 0x10, 0xBF);
            DS_FIELD_W(u8, transition_state, 7, 0U);
            func_0206af28(transition_state);
            func_02053f44(DS_ADDR(data_02101b78), 0x200);
            return;
        }
        func_0206af28(transition_state);
    }
}
