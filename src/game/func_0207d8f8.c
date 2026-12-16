/* Converted from lsw2-cpp (func_0207d8f8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0207d8f8 (336 bytes).
 * Names and types are inferred from the binary.
 *
 * The two byte globals are reached through local pointers; the declaration
 * order (p43 before p42) and the point where each address is taken are what
 * the original produced, so the compiler keeps them in r4/r5 across the calls.
 */
void func_0207d8f8(ds_ptr self) {
    u32 n;

    n = DS_FIELD_R(u32, self, 0);
    if (n >= 0xf) {
        func_0207f2b0(self);
        func_0205365c(DS_FIELD_R(s32, self, 0x10), 0);
        DS_FIELD_W(u8, self, 0x27, 6);
        game_save_set_flag(DS_ADDR(data_02104d90), 0xa, 0);
        game_state_request_transition(DS_ADDR(data_02102900), 0xf, 0, 0, 0, 0);
        game_state_request_transition(DS_ADDR(data_02102900), 0x1c, 1, 0x1a, 0xe, 0);
    } else {
        u8 *p43;
        u8 *p42;
        n                         = n + 1;
        DS_FIELD_W(u32, self, 0, n);
        p42                       = DS_PTR(u8, DS_ADDR(data_02107942));
        *p42                      = func_02094048(n);
        p43                       = DS_PTR(u8, DS_ADDR(data_02107943));
        *p43                      = func_02094058(DS_FIELD_R(u32, self, 0));
        func_0207f2b0(self);
        if (func_02085d20(DS_ADDR(data_02104d90), 0) != 0) {
            func_0205365c(DS_FIELD_R(s32, self, 0x10), 0);
            game_state_request_transition(DS_ADDR(data_02102900), 0xf, 0, 0, 0, 0);
            game_state_request_transition(DS_ADDR(data_02102900), 0x1c, 1, DS_FIELD_R(u32, self, 0), *p42, *p43);
        } else {
            game_state_request_transition(DS_ADDR(data_02102900), 0x1f, 0, 2, 0, 0);
        }
    }
}
