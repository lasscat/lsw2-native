/* Converted from lsw2-cpp (func_020af274) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* C++ hypothesis for USA ARM9 at 0x020af274 (180 bytes) - MATCHES.
 *
 * func_020af274 is the virtual method in slot 0x14 of the class whose vtable
 * lives at data_02100668 (the same class as src/auto/func_020af214.cpp, whose
 * constructor calls this method as its post construction hook).  The method
 * clears four memory blocks of the object, resets several flags, reads the
 * RTC and finally calls the virtual method in slot 0x04 (func_020af328,
 * "self + 0x640") and passes its result together with a value built from the
 * RTC time to the empty function func_020ad218.
 *
 * Partial interface: unknown methods keep their observed vtable slots; the
 * original vtable stays in the ROM data.
 */
typedef struct {
    u32 hour;
    u32 minute;
    u32 second;} RTCTime;

void func_020af274(ds_ptr self) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr rtc_va = ds_stack_alloc(sizeof(RTCTime));
    RTCTime *rtc = DS_PTR(RTCTime, rtc_va);
    ds_ptr slot_res;

    MIi_CpuClearFast(0u, self + 0x240u, 0x200u);
    MIi_CpuClearFast(0u, self + 0x40u, 0x200u);
    MIi_CpuClearFast(0u, self + 0x640u, 0x70u);
    MIi_CpuClearFast(0u, self + 0x440u, 0x200u);
    DS_FIELD_W(u8, self, 0x6B0u, 0u);
    DS_FIELD_W(u8, self, 0x6B1u, 0u);
    DS_FIELD_W(s32, self, 0x6FCu, 0);
    DS_FIELD_W(s32, self, 0x6F8u, 0);
    DS_FIELD_W(u8, self, 0x6F4u, 0u);
    DS_FIELD_W(s32, self, 0x700u, 0);
    DS_GLOBAL(u8, data_02104344) = 0u;
    RTC_GetTime((s32)rtc_va);
    slot_res = DS_VCALL(self, 0x04u, ds_ptr (*)(ds_ptr), self);
    func_020ad218(slot_res, (s32)(rtc->hour << (rtc->minute + 12u) << (rtc->second + 6u)));
    ds_stack_restore(sp_mark);
}
