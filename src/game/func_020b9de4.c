/* Converted from lsw2-cpp (func_020b9de4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void SND_SetupAlarm(s32 alarmNo, u32 tick, u32 halfSamples, void (*handler)(void *), void *arg);
void SND_SetupChannelPcm(s32 chNo, s32 format, const void *dataAddr, s32 loop, s32 loopStart, s32 loopLen, s32 volume,
                         s32 shift, s32 timer, s32 pan);

enum {
    FLAG_PCM16          = 0x4,
    FLAG_ROUTING_MASK   = 0x3,
    FLAG_STOPPED        = 0x20,
    MODE_NO_ALARM       = 7,
    CAPTURE_BUFFER_SIZE = 0x2000,
    CAPTURE_HALF_SIZE   = 0x1000,
};

/*
 * (Re)starts the two-channel sound capture loop described by the state block
 * at DS_GLOBAL(s32, data_0210dc20). Does nothing while the flag word at +0x498 is zero.
 * Steps:
 *  - stop the running capture first (func_020b9d94 sets FLAG_STOPPED);
 *  - clear and flush the 0x2000-byte capture buffer at +0x528, one half per
 *    side (capture 0 / channel 1 use the first half, capture 1 / channel 3
 *    the second);
 *  - unless the mode byte at +0x49C is 7, reset the two per-half records
 *    (+0x4C8 and +0x4F8: buffer pointer, 0, sample count of one half);
 *  - FLAG_PCM16 picks PCM16 (capture format 0, wave format 1) over PCM8;
 *    the low two flag bits pick the capture in/out routing value;
 *  - set up both captures and their PCM playback channels (volume +0x53A,
 *    pan +0x53B mirrored as 0x7F - pan on channel 3, channel timer from
 *    DS_GLOBAL(s32, data_0210e120)+0x38);
 *  - unless the mode byte is 7, arm alarm 0 with handler func_020ba0a4;
 *  - start channels 1 and 3, captures 0 and 1, and the alarm if armed.
 */
void func_020b9de4(void) {
    s32 capFormat;
    s32 pcmFormat;
    s32 routing;
    s32 alarmMask;
    u8 is16Bit;
    s32 sampleBytes;
    u32 halfSamples;
    s32 step;
    s32 alarmSamples;
    s32 timer;

    alarmMask = 0;
    if (DS_FIELD_R(s32, DS_ADDR(data_0210dc20), 0x498) == 0) {
        return;
    }
    if (!(DS_FIELD_R(s32, DS_ADDR(data_0210dc20), 0x498) & FLAG_STOPPED)) {
        func_020b9d94();
    }
    func_0205e624(DS_FIELD_R(ds_ptr, DS_ADDR(data_0210dc20), 0x528), 0, CAPTURE_BUFFER_SIZE);
    DC_FlushRange(DS_FIELD_R(ds_ptr, DS_ADDR(data_0210dc20), 0x528), CAPTURE_BUFFER_SIZE);
    if (DS_FIELD_R(u8, DS_ADDR(data_0210dc20), 0x49C) != MODE_NO_ALARM) {
        is16Bit     = (DS_FIELD_R(s32, DS_ADDR(data_0210dc20), 0x498) & FLAG_PCM16) ? 1 : 0;
        sampleBytes = (is16Bit == 1) ? 2 : 1;
        func_020ba104(DS_ADDR(data_0210e0bc));
        DS_FIELD_W(u8, DS_ADDR(data_0210dc20), 0x4F4, is16Bit);
        DS_FIELD_W(ds_ptr, DS_ADDR(data_0210dc20), 0x4C8, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210dc20), 0x528));
        DS_FIELD_W(s32, DS_ADDR(data_0210dc20), 0x4CC, 0);
        halfSamples                             = CAPTURE_HALF_SIZE / (u32) sampleBytes;
        DS_FIELD_W(u32, DS_ADDR(data_0210dc20), 0x4D0, halfSamples);
        func_0205e624(DS_ADDR(data_0210e0f4), 0, 0x20);
        DS_FIELD_W(u8, DS_ADDR(data_0210dc20), 0x524, is16Bit);
        DS_FIELD_W(ds_ptr, DS_ADDR(data_0210dc20), 0x4F8, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210dc20), 0x528) + CAPTURE_HALF_SIZE);
        DS_FIELD_W(s32, DS_ADDR(data_0210dc20), 0x4FC, 0);
        DS_FIELD_W(u32, DS_ADDR(data_0210dc20), 0x500, halfSamples);
        func_0205e624(DS_ADDR(data_0210e124), 0, 0x20);
    }
    if (DS_FIELD_R(s32, DS_ADDR(data_0210dc20), 0x498) & FLAG_PCM16) {
        capFormat = 0;
        pcmFormat = 1;
    } else {
        capFormat = 1;
        pcmFormat = 0;
    }
    switch (DS_FIELD_R(s32, DS_ADDR(data_0210dc20), 0x498) & FLAG_ROUTING_MASK) {
        case 1:
            routing = 1;
            break;
        case 2:
            routing = 0;
            break;
    }
    SND_WaitForFreeCommand(6);
    SND_SetupCapture(0, capFormat, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210dc20), 0x528),
                     DS_FIELD_R(s32, DS_ADDR(data_0210dc20), 0x52C) / sizeof(u32), 1, routing, routing);
    SND_SetupChannelPcm(1, pcmFormat, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210dc20), 0x528), 1, 0,
                        DS_FIELD_R(s32, DS_ADDR(data_0210dc20), 0x52C) / 4, DS_FIELD_R(u8, DS_ADDR(data_0210dc20), 0x53A), 0,
                        DS_FIELD_R(u16, DS_ADDR(data_0210e120), 0x38), DS_FIELD_R(u8, DS_ADDR(data_0210dc20), 0x53B));
    SND_SetupCapture(1, capFormat, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210dc20), 0x528) + CAPTURE_HALF_SIZE,
                     DS_FIELD_R(s32, DS_ADDR(data_0210dc20), 0x52C) / sizeof(u32), 1, routing, routing);
    SND_SetupChannelPcm(3, pcmFormat, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210dc20), 0x528) + CAPTURE_HALF_SIZE, 1, 0,
                        DS_FIELD_R(s32, DS_ADDR(data_0210dc20), 0x52C) / 4, DS_FIELD_R(u8, DS_ADDR(data_0210dc20), 0x53A), 0,
                        DS_FIELD_R(u16, DS_ADDR(data_0210e120), 0x38), 0x7F - DS_FIELD_R(u8, DS_ADDR(data_0210dc20), 0x53B));
    if (DS_FIELD_R(u8, DS_ADDR(data_0210dc20), 0x49C) != MODE_NO_ALARM) {
        alarmSamples = DS_FIELD_R(s32, DS_ADDR(data_0210dc20), 0x52C) / sizeof(u16);
        step         = 32;
        if (DS_FIELD_R(s32, DS_ADDR(data_0210dc20), 0x498) & FLAG_PCM16) {
            alarmSamples >>= 1;
            step >>= 1;
        }
        timer     = DS_FIELD_R(u16, DS_ADDR(data_0210e120), 0x38);
        alarmMask = 1;
        SND_SetupAlarm(0, timer + step * (timer >> 5), (u32) (timer * alarmSamples) >> 5, func_020ba0a4, 0);
    }
    SND_StartTimer(10, 3, alarmMask, 0);
}
