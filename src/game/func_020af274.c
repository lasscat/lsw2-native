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
    u8 *base = self;
    RTCTime rtc;

    MIi_CpuClearFast(0, base + 0x240, 0x200);
    MIi_CpuClearFast(0, base + 0x40, 0x200);
    MIi_CpuClearFast(0, base + 0x640, 0x70);
    MIi_CpuClearFast(0, base + 0x440, 0x200);
    DS_FIELD_W(u8, self, 0x6B0, 0);
    DS_FIELD_W(u8, self, 0x6B1, 0);
    DS_FIELD_W(s32, self, 0x6FC, 0);
    DS_FIELD_W(s32, self, 0x6F8, 0);
    DS_FIELD_W(u8, self, 0x6F4, 0);
    DS_FIELD_W(s32, self, 0x700, 0);
    DS_GLOBAL(u8, data_02104344)                 = 0;
    RTC_GetTime(&rtc);
    func_020ad218(DS_VCALL(self, 0x04u, ds_ptr (*)(ds_ptr), self), rtc.hour << (rtc.minute + 12) << (rtc.second + 6));
}
