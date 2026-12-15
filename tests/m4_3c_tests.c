#include "ds_boot.h"
#include "ds_compat.h"
#include "ds_fn_table.h"
#include "ds_net.h"
#include "ds_os.h"
#include "ds_rom.h"
#include "ds_snd.h"
#include "ds_tp.h"
#include "game_protos.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned assertions;

#define CHECK(expr) do { \
    assertions++; \
    if (!(expr)) { \
        fprintf(stderr, "m4_3c_tests:%d: %s\n", __LINE__, #expr); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

enum {
    TEST_BASE = 0x02200000,
    SOUND_CALLBACK = TEST_BASE + 0x100,
    TOUCH_CALLBACK = TEST_BASE + 0x104,
    WM_CALLBACK = TEST_BASE + 0x108,
    MB_CALLBACK = TEST_BASE + 0x10c
};

static void test_registration(void) {
    ds_fn_table_register_runtime();
#define CHECK_DISPATCH(name) CHECK(ds_lookup_fn(DS_ADDR(name)) == (void *)(name))
    CHECK_DISPATCH(SND_Init);
    CHECK_DISPATCH(SND_SetupChannelPcm);
    CHECK_DISPATCH(SND_RecvCommandReply);
    CHECK_DISPATCH(SNDi_CallAlarmHandler);
    CHECK_DISPATCH(TP_Init);
    CHECK_DISPATCH(TPi_TpCallback);
    CHECK_DISPATCH(func_020d33bc);
    CHECK_DISPATCH(func_020d36c0);
    CHECK_DISPATCH(func_020d38bc);
    CHECK_DISPATCH(func_020d39f4);
    CHECK_DISPATCH(WM_Init);
    CHECK_DISPATCH(func_020d78c0);
    CHECK_DISPATCH(func_020d7d48);
    CHECK_DISPATCH(func_020d89bc);
    CHECK_DISPATCH(func_020d9da4);
    CHECK_DISPATCH(func_020dc470);
    CHECK_DISPATCH(MB_StartParentFromIdle);
#undef CHECK_DISPATCH
}

static unsigned alarm_calls;
static void sound_alarm(ds_ptr arg) {
    CHECK(arg == TEST_BASE + 0x80);
    alarm_calls++;
}

static void test_sound(void) {
    ds_arena_reset();
    ds_register_fn(SOUND_CALLBACK, (void *)sound_alarm);
    SND_Init();
    CHECK(SND_GetCurrentCommandTag() == 0);
    CHECK(SND_GetChannelStatus() == 0);
    CHECK(SND_IsFinishedCommandTag(0) == 1);
    CHECK(SND_IsFinishedCommandTag(1) == 0);
    ds_ptr init = SND_RecvCommandReply(0);
    CHECK(init == DS_ADDR(sCommandArray));
    CHECK(DS_FIELD_R(u32, init, 4) == 29);
    CHECK(DS_FIELD_R(ds_ptr, init, 8) == DS_ADDR(sSharedWork));
    CHECK(SND_GetCurrentCommandTag() == 1);
    SND_Init();
    CHECK(SND_RecvCommandReply(0) == 0);

    const ds_ptr wave = TEST_BASE + 0x400;
    const u16 channels = 0x8002;
    SND_LockChannel(channels, 0);
    SND_SetupChannelPcm(1, 2, wave, 1, 3, 50, 64, 3, 512, 40);
    SND_SetupChannelPcm(15, 1, wave + 0x100, 2, 0, 40, 80, 1, 256, 45);
    SND_SetupCapture(1, 1, wave, 25, 1, 0, 1);
    SND_SetupAlarm(0, 10, 5, SOUND_CALLBACK, TEST_BASE + 0x80);
    SND_StartTimer(channels, 2, 1, 0);
    s32 tag = SND_GetCurrentCommandTag();
    CHECK(tag == 2);
    CHECK(SND_IsFinishedCommandTag(tag) == 0);
    CHECK(SND_GetChannelStatus() == 0);
    CHECK(SND_FlushCommand(2) == 1);
    CHECK(SND_IsFinishedCommandTag(tag) == 0);
    CHECK(DS_FIELD_R(u32, DS_ADDR(sSharedWork), 0) == 2);
    CHECK(SND_GetChannelStatus() == channels);

    const DsSndState *sound = ds_snd_state();
    const DsSndChannel *ch = &sound->channels[1];
    CHECK(sound->locked_channels == channels);
    CHECK(ch->pcm == wave && ch->timer == 512 && ch->start_count == 1);
    CHECK(ch->loop_start_words == 3 && ch->length_words == 50);
    CHECK(ch->format == 2 && ch->repeat == 1);
    CHECK(ch->volume == 64 && ch->volume_shift == 3 && ch->pan == 40);
    CHECK(sound->captures[1].buffer == wave && sound->captures[1].length_words == 25);
    CHECK(sound->captures[1].format == 1 && sound->captures[1].repeat == 1);
    CHECK(sound->captures[1].input == 0 && sound->captures[1].output == 1);
    CHECK(sound->active_captures == 2 && sound->active_alarms == 1);
    SND_WaitForCommandProc(tag);
    CHECK(SND_IsFinishedCommandTag(tag) == 1);
    CHECK(SND_RecvCommandReply(1) == 0);
    ds_snd_advance(9);
    CHECK(alarm_calls == 0);
    ds_snd_advance(6);
    CHECK(alarm_calls == 2);

    SND_SetChannelPan(channels, 7);
    SND_SetChannelVolume(channels, 99, 2);
    SND_SetChannelTimer(channels, 987);
    SND_SetMasterVolume(55);
    SND_SetOutputSelector(1, 2, 1, 0);
    SND_StopTimer(2, 2, 1, 0);
    tag = SND_GetCurrentCommandTag();
    CHECK(tag == 3);
    ds_snd_advance(5);
    CHECK(alarm_calls == 2);
    SND_WaitForCommandProc(tag);
    CHECK(SND_IsFinishedCommandTag(tag) == 1);
    CHECK(ch->pan == 7 && ch->volume == 99 && ch->volume_shift == 2 && ch->timer == 987);
    CHECK(sound->master_volume == 55 && sound->output_left == 1 && sound->output_right == 2);
    CHECK(sound->channel_1_output == 1 && sound->channel_3_output == 0);
    CHECK(sound->active_captures == 0 && sound->active_alarms == 0);
    CHECK(SND_GetChannelStatus() == 0x8000);

    SND_StartTimer(0x8000, 0, 0, 0);
    SND_WaitForCommandProc(SND_GetCurrentCommandTag());
    ds_snd_finish_channel(15, 1);
    CHECK(SND_GetChannelStatus() == 0x8000);
    ds_snd_finish_channel(15, 2);
    CHECK(SND_GetChannelStatus() == 0);
    CHECK(DS_FIELD_R(u16, DS_ADDR(sSharedWork), 8) == 0);

    for (int i = 0; i < 8; i++) {
        SND_SetMasterVolume(i);
        CHECK(SND_FlushCommand(0) == 1);
    }
    SND_SetMasterVolume(43);
    CHECK(SND_FlushCommand(0) == 0);
    CHECK(sound->master_volume == 7);
    CHECK(SND_FlushCommand(1) == 1);
    CHECK(sound->master_volume == 43);
    SND_WaitForFreeCommand(256);
    CHECK(SND_RecvCommandReply(0) == 0);
    for (int i = 0; i < 256; i++) {
        SND_SetMasterVolume(i);
    }
    tag = SND_GetCurrentCommandTag();
    SND_WaitForFreeCommand(256);
    CHECK(SND_IsFinishedCommandTag(tag) == 1);
    CHECK(sound->master_volume == 127);
}

static unsigned touch_events;
static u32 last_touch_command;
static u8 last_touch_result;
static u16 last_touch_index;

static void touch_callback(u32 command, u8 result, u16 index) {
    touch_events++;
    last_touch_command = command;
    last_touch_result = result;
    last_touch_index = index;
}

static void test_touch(void) {
    ds_arena_reset();
    ds_register_fn(TOUCH_CALLBACK, (void *)touch_callback);
    TP_Init();
    DS_FIELD_W(ds_ptr, DS_ADDR(data_02117450), 4, TOUCH_CALLBACK);
    TP_Init();

    const ds_ptr cal = TEST_BASE + 0x200;
    const ds_ptr raw = cal + 8;
    const ds_ptr xy = raw + 8;
    const ds_ptr ring = xy + 8;
    CHECK(TP_GetUserInfo(cal) == 1);
    CHECK(*DS_PTR(u64, cal) == 0);
    const ds_ptr nv = 0x027ffc80u;
    DS_FIELD_W(u16, nv, 0x58, 100);
    DS_FIELD_W(u16, nv, 0x5a, 200);
    DS_FIELD_W(u16, nv, 0x5e, 1100);
    DS_FIELD_W(u16, nv, 0x60, 1200);
    DS_FIELD_W(u8, nv, 0x62, 100);
    DS_FIELD_W(u8, nv, 0x63, 100);
    CHECK(TP_GetUserInfo(cal) == 1);
    CHECK(DS_FIELD_R(s16, cal, 0) == 400 && DS_FIELD_R(s16, cal, 2) == 800);
    CHECK(DS_FIELD_R(s16, cal, 4) == 2560 && DS_FIELD_R(s16, cal, 6) == 2560);

    func_020d33bc(cal);
    ds_tp_set_raw(603, 903, 1, 2);
    TP_RequestSamplingAsync();
    CHECK(touch_events == 0);
    CHECK(TP_WaitRawResult(raw) == 0);
    CHECK(touch_events == 1 && last_touch_command == 0 && last_touch_result == 0);
    CHECK(DS_FIELD_R(u16, raw, 0) == 603 && DS_FIELD_R(u16, raw, 2) == 903);
    CHECK(DS_FIELD_R(u16, raw, 4) == 1 && DS_FIELD_R(u16, raw, 6) == 2);
    func_020d38bc(xy, raw);
    CHECK(DS_FIELD_R(u16, xy, 0) == 50 && DS_FIELD_R(u16, xy, 2) == 70);
    CHECK(DS_FIELD_R(u16, xy, 4) == 1 && DS_FIELD_R(u16, xy, 6) == 2);
    DS_FIELD_W(u16, raw, 0, 50);
    DS_FIELD_W(u16, raw, 2, 4095);
    func_020d38bc(raw, raw);
    CHECK(DS_FIELD_R(u16, raw, 0) == 0 && DS_FIELD_R(u16, raw, 2) == 191);
    func_020d33bc(0);
    func_020d38bc(xy, raw);
    CHECK(memcmp(DS_PTR(u8, raw), DS_PTR(u8, xy), 8) == 0);

    TP_RequestAutoSamplingStartAsync(32, 4, ring, 5);
    TP_WaitBusy(2);
    CHECK(last_touch_command == 1 && last_touch_result == 0);
    CHECK(func_020d39f4(2) == 0);
    CHECK(func_020d36c0() == 0);
    ds_tp_scanline(31);
    CHECK(func_020d36c0() == 0);
    ds_tp_scanline(32);
    CHECK(func_020d36c0() == 1);
    CHECK(last_touch_command == 0x10 && last_touch_index == 1);
    CHECK(DS_FIELD_R(u16, ring + 8, 0) == 603 && DS_FIELD_R(u16, ring + 8, 2) == 903);
    ds_tp_scanline(97);
    ds_tp_scanline(163);
    ds_tp_scanline(229);
    CHECK(func_020d36c0() == 4);
    ds_tp_set_raw(603, 903, 0, 0);
    ds_tp_scanline(32);
    CHECK(func_020d36c0() == 0);
    CHECK(DS_FIELD_R(u16, ring, 0) == 0 && DS_FIELD_R(u16, ring, 2) == 0);
    CHECK(DS_FIELD_R(u16, ring, 4) == 0 && DS_FIELD_R(u16, ring, 6) == 3);
    TP_RequestAutoSamplingStartAsync(32, 4, 0, 5);
    CHECK(func_020d39f4(2) == 2);
    CHECK(last_touch_command == 1 && last_touch_result == 4);
    TP_RequestSamplingAsync();
    TPi_TpCallback(6, 0x01008002, 0);
    CHECK(TP_WaitRawResult(raw) == 1);
    CHECK(func_020d39f4(1) == 1);
    TP_RequestSamplingAsync();
    CHECK(TP_WaitRawResult(raw) == 0);
    CHECK(DS_FIELD_R(u16, raw, 6) == 3);
}

static unsigned wm_events;
static u16 wm_api, wm_result, wm_state, wm_detail, wm_mp_state;
static int chain_mp;

static void wm_callback(ds_ptr evt) {
    wm_events++;
    wm_api = DS_FIELD_R(u16, evt, 0);
    wm_result = DS_FIELD_R(u16, evt, 2);
    wm_mp_state = DS_FIELD_R(u16, evt, 4);
    wm_state = DS_FIELD_R(u16, evt, 8);
    wm_detail = DS_FIELD_R(u16, evt, 10);
    if (chain_mp && wm_api == 8) {
        CHECK(func_020d78c0(WM_CALLBACK, TEST_BASE + 0x8000, 0xc80,
                            TEST_BASE + 0x9000, 0x220, 1) == 2);
        OS_SpinWait(1);
    }
}

static void check_wm_event(u16 api, u16 result, u16 state) {
    CHECK(wm_api == api && wm_result == result && wm_state == state);
}

static void test_wireless(void) {
    ds_arena_reset();
    ds_os_reset();
    ds_register_fn(WM_CALLBACK, (void *)wm_callback);
    CHECK(WM_GetAllowedChannel() == 0x8000);
    CHECK(WM_PowerOn(WM_CALLBACK) == 3);
    CHECK(WM_Init(TEST_BASE + 1, 2) == 6);
    CHECK(WM_Init(TEST_BASE + 0x1000, 2) == 0);
    CHECK(WM_Init(TEST_BASE + 0x1000, 2) == 3);
    *DS_PTR(u16, 0x027ffcfa) = 0x2082u;
    CHECK(WM_GetAllowedChannel() == 0x2082);
    CHECK(WM_GetLinkLevel() == 0);
    *DS_PTR(u32, 0x027ffc3c) = 5;
    *DS_PTR(u8, 0x027ffcf4) = 0x40;
    CHECK(WM_GetDispersionBeaconPeriod() == 203);
    CHECK(WM_GetDispersionScanPeriod() == 37);

    CHECK(WM_Enable(WM_CALLBACK) == 2);
    CHECK(wm_events == 0);
    OS_SpinWait(1);
    CHECK(wm_events == 1);
    check_wm_event(3, 0, 0);
    CHECK(WM_PowerOn(WM_CALLBACK) == 2);
    OS_Halt();
    check_wm_event(5, 0, 0);
    CHECK(WM_MeasureChannel(WM_CALLBACK, 3, 17, 8, 30) == 2);
    func_020ce878();
    check_wm_event(40, 0, 8);
    CHECK(wm_detail == 0);

    const ds_ptr param = TEST_BASE + 0x3000;
    const ds_ptr receive = TEST_BASE + 0x4000;
    CHECK(WM_StartScan(WM_CALLBACK, 0) == 6);
    DS_FIELD_W(ds_ptr, param, 0, receive);
    DS_FIELD_W(u16, param, 4, 7);
    unsigned before = wm_events;
    CHECK(WM_StartScan(WM_CALLBACK, param) == 2);
    ds_net_poll();
    CHECK(wm_events == before + 2);
    check_wm_event(10, 0, 4);
    CHECK(WM_StartScan(WM_CALLBACK, param) == 2);
    CHECK(WM_EndScan(WM_CALLBACK) == 2);
    ds_net_poll();
    CHECK(wm_events == before + 3);
    check_wm_event(11, 0, 0);
    CHECK(WM_StartConnectEx(WM_CALLBACK, receive, 0, 1, 0) == 2);
    ds_net_poll();
    CHECK(wm_events == before + 5);
    check_wm_event(12, 12, 0);

    memset(DS_PTR(u8, param), 0, 0x40);
    DS_FIELD_W(u16, param, 0x34, 512);
    DS_FIELD_W(u16, param, 0x36, 124);
    CHECK(WM_SetParentParameter(WM_CALLBACK, param) == 2);
    ds_net_poll();
    check_wm_event(7, 0, 0);
    chain_mp = 1;
    CHECK(WM_StartParent(WM_CALLBACK) == 2);
    ds_net_poll();
    check_wm_event(8, 0, 0);
    ds_net_poll();
    check_wm_event(14, 0, 0);
    CHECK(wm_mp_state == 10);
    chain_mp = 0;
    CHECK(WM_SetEntry(WM_CALLBACK, 1) == 2);
    ds_net_poll();
    check_wm_event(33, 0, 0);
    CHECK(WM_Disconnect(WM_CALLBACK, 1) == 7);
    CHECK(WM_Disconnect(WM_CALLBACK, 0) == 6);
    const ds_ptr share = TEST_BASE + 0x5000;
    CHECK(WM_StartDataSharing(share, 13, 0xf, 0x7c, 1) == 0);
    CHECK(DS_FIELD_R(u16, share, 0x80e) == 0xf);
    CHECK(DS_FIELD_R(u16, share, 0x814) == 0x1f4);
    CHECK(WM_StepDataSharing(share, param, receive) == 7);
    CHECK(WM_GetSharedDataAddress(share, receive, 1) == 0);
    DS_FIELD_W(u16, receive, 0, 0xb);
    DS_FIELD_W(u16, receive, 2, 0x9);
    CHECK(WM_GetSharedDataAddress(share, receive, 1) == 0);
    CHECK(WM_GetSharedDataAddress(share, receive, 3) == receive + 4 + 2 * 0x7c);
    CHECK(WM_EndMP(WM_CALLBACK) == 3);
    CHECK(func_020d7d48(share) == 0);
    CHECK(DS_FIELD_R(u16, share, 0x81c) == 0);
    CHECK(WM_EndMP(WM_CALLBACK) == 2);
    ds_net_poll();
    check_wm_event(16, 0, 0);
    CHECK(WM_EndParent(WM_CALLBACK) == 2);
    ds_net_poll();
    check_wm_event(9, 0, 0);
    CHECK(WM_Reset(WM_CALLBACK) == 2);
    ds_net_poll();
    check_wm_event(1, 0, 0);
    CHECK(WM_End(WM_CALLBACK) == 2);
    ds_net_poll();
    check_wm_event(2, 0, 0);
    CHECK(WM_GetAllowedChannel() == 0x8000);
    CHECK(WM_Init(TEST_BASE + 0x1000, 2) == 0);
}

static unsigned mb_events;
static s32 mb_event;

static void mb_callback(u16 aid, s32 state, ds_ptr arg) {
    CHECK(aid == 0 && arg == 0);
    mb_events++;
    mb_event = state;
}

static void write_rom_word(u8 *p, u32 word) {
    for (unsigned i = 0; i < 4; i++) {
        p[i] = (u8)(word >> (i * 8));
    }
}

static void test_multiboot(void) {
    ds_arena_reset();
    ds_register_fn(MB_CALLBACK, (void *)mb_callback);
    CHECK(WM_Init(TEST_BASE + 0x1000, 2) == 0);
    CHECK(WM_Enable(0) == 2);
    CHECK(WM_PowerOn(0) == 2);
    ds_net_poll();

    u8 rom[0x500] = {0};
    write_rom_word(rom + 0x20, 0x200);
    write_rom_word(rom + 0x28, DS_MAIN_RAM_BASE);
    write_rom_word(rom + 0x2c, 0x20);
    write_rom_word(rom + 0x30, 0x220);
    write_rom_word(rom + 0x3c, 0x20);
    write_rom_word(rom + 0x80, 0x400);
    memset(rom + 0x200, 0x5a, 0x20);
    memset(rom + 0x220, 0x7b, 0x20);
    memset(rom + 0x400, 0x2e, 0x88);
    CHECK(ds_rom_load_memory(rom, sizeof(rom)) == 1);
    CHECK(ds_rom_stage_arena() == 1);

    const ds_ptr desc = TEST_BASE + 0x400;
    MB_ReadMultiBootParentBssDesc(desc, 512, 124, 0, 0);
    CHECK(DS_FIELD_R(u32, desc, 0x44) == 0);
    CHECK(DS_FIELD_R(u8, desc, 0x4b) == 1);
    *DS_PTR(u16, 0x027ffc40u) = 2;
    DS_FIELD_W(u16, 0x027ffc42, 0x0c, 0xf123);
    DS_FIELD_W(u16, 0x027ffc42, 0x0e, 0xbeef);
    DS_FIELD_W(u16, 0x027ffc42, 0x10, 0x0712);
    MB_ReadMultiBootParentBssDesc(desc, 512, 124, 1, 1);
    CHECK(DS_FIELD_R(u16, desc, 0x3c) == 0x10);
    CHECK(DS_FIELD_R(u32, desc, 0x44) == 0xbeeff123);
    CHECK(DS_FIELD_R(u16, desc, 0x48) == 0x0712);
    CHECK(DS_FIELD_R(u8, desc, 0x4b) == 13);
    CHECK(DS_FIELD_R(u16, desc, 0x4c) == 512 && DS_FIELD_R(u16, desc, 0x4e) == 124);

    const ds_ptr segment = TEST_BASE + 0x10000;
    CHECK(MB_GetSegmentLength(0) == 0x10000);
    CHECK(func_020d9da4(0, segment, 0x268) == 0);
    CHECK(func_020d9da4(0, segment, 0x10000) == 1);
    CHECK(DS_FIELD_R(u32, segment, 0x60) == 0x406000);
    CHECK(DS_FIELD_R(u8, segment, 0x160) == 0x2e);
    CHECK(DS_FIELD_R(u32, segment, 0x25c) == 0x200);
    CHECK(DS_FIELD_R(u32, segment, 0x260) == 0x220);
    CHECK(DS_FIELD_R(u8, segment, 0x268) == 0x5a);
    CHECK(DS_FIELD_R(u8, segment, 0x288) == 0x7b);

    const ds_ptr file = TEST_BASE + 0x500;
    func_020d2898(file);
    DS_FIELD_W(ds_ptr, file, 8, DS_ADDR(fsi_arc_rom));
    DS_FIELD_W(u32, file, 0x0c, 0x10);
    DS_FIELD_W(u32, file, 0x28, sizeof(rom));
    DS_FIELD_W(u32, file, 0x2c, 0);
    CHECK(MB_GetSegmentLength(file) == 0x10000);
    CHECK(func_020d9da4(file, segment, 0x10000) == 1);
    CHECK(DS_FIELD_R(u32, segment, 0x60) == 0);
    CHECK(DS_FIELD_R(u32, file, 0x2c) == 0);

    const ds_ptr mb_buffer = TEST_BASE + 0x30000;
    const ds_ptr user = TEST_BASE + 0x600;
    const ds_ptr registry = TEST_BASE + 0x700;
    CHECK(MB_RegisterFile(registry, segment) == 0);
    CHECK(func_020dc470(mb_buffer + 1, user, 0x12345678, 12, 2) == 0);
    CHECK(func_020dc470(mb_buffer, user, 0, 0, 2) == 2);
    CHECK(DS_GLOBAL(ds_ptr, mbc) == mb_buffer + 32 + 0x1e00);
    CHECK(MB_SetParentCommParam(256, 3) == 1);
    CHECK(MB_SetParentCommParam(32, 3) == 0);
    MB_CommSetParentStateCallback(MB_CALLBACK);
    CHECK(MB_StartParentFromIdle(7) == 0);
    CHECK(MB_SetParentCommParam(256, 3) == 0);
    CHECK(mb_events == 0);
    ds_net_poll();
    CHECK(mb_events == 1 && mb_event == 1);
    CHECK(MB_RegisterFile(registry, segment) == 1);
    CHECK(MB_RegisterFile(registry, segment) == 0);
    CHECK(MB_CommGetChildUser(1) == 0);
    CHECK(MB_CommIsBootable(1) == 0);
    CHECK(func_020d89bc(1, 1) == 0);
    MB_DisconnectChild(1);
    unsigned queued = 0;
    while (queued < 32 && WM_SetEntry(0, 0) == 2) {
        queued++;
    }
    CHECK(queued == 31);
    MB_EndToIdle();
    MB_EndToIdle();
    CHECK(mb_events == 1);
    OS_Halt();
    CHECK(mb_events == 2 && mb_event == 12);
    CHECK(DS_GLOBAL(ds_ptr, mbc) == 0);
    CHECK(func_020dc470(mb_buffer, user, 0, 0, 2) == 0);
    ds_rom_unload();
}

static void test_real_rom(void) {
    const char *path = getenv("LSW2_ROM");
    if (!path || !*path) {
        return;
    }
    ds_arena_reset();
    ds_os_reset();
    ds_fn_table_init();
    CHECK(ds_rom_load_file(path) == 1);
    CHECK(strcmp(ds_rom_header()->game_code, "AL7E") == 0);
    CHECK(ds_rom_stage_arena() == 1);
    ds_boot_crt0_memory(NULL);

    const ds_ptr touch = TEST_BASE + 0x200;
    TP_Init();
    CHECK(TP_GetUserInfo(touch) == 1);
    CHECK(DS_FIELD_R(s16, touch, 4) == 4096 && DS_FIELD_R(s16, touch, 6) == 4096);
    func_020d33bc(touch);
    ds_tp_set_raw(1616, 1232, 1, 0);
    TP_RequestSamplingAsync();
    CHECK(TP_WaitRawResult(touch + 8) == 0);
    func_020d38bc(touch + 8, touch + 8);
    CHECK(DS_FIELD_R(u16, touch + 8, 0) == 101 && DS_FIELD_R(u16, touch + 8, 2) == 77);
    const ds_ptr touch_game = TEST_BASE + 0x400;
    CHECK(game_touch_init(touch_game) == 3);
    ds_tp_scanline(32);
    ds_tp_scanline(97);
    ds_tp_scanline(163);
    ds_tp_scanline(229);
    game_touch_update(touch_game);
    CHECK(DS_FIELD_R(u16, touch_game, 0x2a) == 101);
    CHECK(DS_FIELD_R(u16, touch_game, 0x2c) == 77);
    CHECK(DS_FIELD_R(u16, touch_game, 0x2e) == 1);

    SND_Init();
    const ds_ptr wave = ds_rom_header()->arm9_ram_addr;
    SND_SetupChannelPcm(0, 0, wave, 2, 0, 32, 127, 0, 512, 64);
    SND_StartTimer(1, 0, 0, 0);
    s32 tag = SND_GetCurrentCommandTag();
    SND_FlushCommand(2);
    SND_WaitForCommandProc(tag);
    CHECK(SND_GetChannelStatus() == 1 && ds_snd_state()->channels[0].pcm == wave);

    CHECK(DS_FIELD_R(ds_ptr, DS_ADDR(data_020ffd50), 0) != 0);
    const ds_ptr wm_game = DS_ADDR(data_0210b320);
    DS_FIELD_W(s32, wm_game, 0x14, 20);
    CHECK(func_020ade64() == 1);
    CHECK(DS_FIELD_R(s32, wm_game, 0x48) == 0x32);
    CHECK(DS_FIELD_R(s32, wm_game, 0x20) == 1);
    CHECK(WM_GetAllowedChannel() == 0x1041);
    DS_FIELD_W(u16, wm_game, 0x0c, 0xffff);
    CHECK(func_020aeed0(1) == 2);
    ds_net_poll();
    ds_net_poll();
    ds_net_poll();
    CHECK(DS_FIELD_R(u16, wm_game, 2) == 1);
    CHECK(DS_FIELD_R(s32, wm_game, 0x20) == 7);
    func_020ad7a4(2);
    CHECK(func_020ae63c() == 1);
    ds_net_poll();
    CHECK(DS_FIELD_R(s32, wm_game, 0x20) == 2);
    CHECK(func_020ae868() == 1);
    CHECK(DS_FIELD_R(s32, wm_game, 0x20) == 1);

    DS_FIELD_W(ds_ptr, wm_game, 0x38, TEST_BASE + 0x8000);
    DS_FIELD_W(u32, wm_game, 0x40, 0xc80);
    DS_FIELD_W(ds_ptr, wm_game, 0x24, TEST_BASE + 0x9000);
    DS_FIELD_W(u32, wm_game, 0x3c, 0x220);
    DS_FIELD_W(s32, wm_game, 0x44, 4);
    CHECK(func_020ae170() == 1);
    ds_net_poll();
    ds_net_poll();
    CHECK(DS_FIELD_R(s32, wm_game, 0x20) == 5);
    CHECK(DS_FIELD_R(u16, DS_ADDR(data_0210b720), 0x80e) == 0xf);

    u32 segment_len = MB_GetSegmentLength(0);
    CHECK(segment_len == ds_rom_header()->arm9_size + ds_rom_header()->arm7_size + 0x268);
    const ds_ptr segment = TEST_BASE + 0x10000;
    CHECK(func_020d9da4(0, segment, 0x80000) == 1);
    CHECK(DS_FIELD_R(u32, segment, 0x25c) == ds_rom_header()->arm9_rom_offset);
    CHECK(DS_FIELD_R(u32, segment, 0x260) == ds_rom_header()->arm7_rom_offset);
    CHECK(memcmp(DS_PTR(u8, segment + 0x268),
                 ds_rom_data() + ds_rom_header()->arm9_rom_offset, 0x4400) == 0);
    ds_rom_unload();
    puts("[m4_3c_tests] real USA ROM sound, touch, wireless and multiboot segment PASS");
}

int main(void) {
    ds_arena_init();
    test_registration();
    test_sound();
    test_touch();
    test_wireless();
    test_multiboot();
    test_real_rom();
    ds_arena_shutdown();
    printf("[m4_3c_tests] PASS (%u assertions)\n", assertions);
    return 0;
}
