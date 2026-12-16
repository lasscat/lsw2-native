/* Converted from lsw2-cpp (func_02001480) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

#define SELF (DS_GLOBAL(ds_ptr, data_0210b348))

void game_system_check_sleep(void) {
    u8 flag;
    ds_ptr p;
    s32 v;
    s32 r0;

    flag = (u8)((*DS_PTR(u16, 0x027FFFA8u) & 0x8000u) >> 15);
    if (flag != 1) {
        return;
    }
    if (DS_GLOBAL(s32, data_021092f4) != 0) {
        func_02072cd0();
        game_state_request_transition(DS_ADDR(data_02102900), 0xf, 0, 0, 0, 0);
        game_state_request_transition(DS_ADDR(data_02102900), 0x26, 1, 0, 0, 0);
        DS_FIELD_W(s32, DS_ADDR(data_02102900), 0x84, 1);
        DS_FIELD_W(s32, DS_ADDR(data_02102900), 0x64, 1);
    }
    p = DS_FIELD_R(ds_ptr, DS_ADDR(data_02102900), 0x4);
    if ((p != 0u ? DS_FIELD_R(s32, p, 0x4) : 0) == 0x24) {
        func_020b01a8();
        for (;;) {
            if (func_020b01bc() == 0) {
                break;
            }
            if (func_020b01bc() == 5) {
                break;
            }
            if (func_020b01bc() == 1) {
                break;
            }
        }
        DS_VCALL(SELF, 0x04u, s32 (*)(ds_ptr), SELF);
        if (DS_VCALL(SELF, 0x50u, s32 (*)(ds_ptr), SELF) == 0) {
            do {
                DS_VCALL(SELF, 0x08u, s32 (*)(ds_ptr), SELF);
            } while (DS_VCALL(SELF, 0x50u, s32 (*)(ds_ptr), SELF) == 0);
        }
        game_state_request_transition(DS_ADDR(data_02102900), 0xf, 0, 0, 0, 0);
        game_state_request_transition(DS_ADDR(data_02102900), 0x26, 1, 0, 0, 0);
        DS_FIELD_W(s32, DS_ADDR(data_02102900), 0x84, 1);
        DS_FIELD_W(s32, DS_ADDR(data_02102900), 0x64, 1);
    }
    if (DS_GLOBAL(u32, data_027e02a8) & 0x100) {
        return;
    }
    func_020b8df0();
    func_020d403c(0xc, 0, 0);
    func_020b8e18();
    r0 = 0;
    if (DS_GLOBAL(u32, data_027e02a8) & 0x800) {
        MIi_LockCard();
        v = CARDi_ReadRomID();
        MIi_UnlockCard();
        if (v != (s32)DS_GLOBAL(u32, data_02101d7c)) {
            r0 = 1;
            goto L1;
        }
    }
    r0 = 0;
L1:
    if (r0 != 0) {
        PM_ForceToPowerOff();
        OS_Halt();
        for (;;) {
        }
    }
}
