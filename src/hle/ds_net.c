#include "ds_compat.h"
#include "ds_net.h"
#include "ds_rom.h"
#include "game_protos.h"

#include <string.h>

enum {
    WM_SUCCESS = 0,
    WM_OPERATING = 2,
    WM_ILLEGAL_STATE = 3,
    WM_FIFO_ERROR = 4,
    WM_INVALID_PARAM = 6,
    WM_NO_CHILD = 7,
    WM_FAILED_CONNECT = 12,
    WM_API_RESET = 1,
    WM_API_END = 2,
    WM_API_ENABLE = 3,
    WM_API_POWER_ON = 5,
    WM_API_SET_PARENT_PARAM = 7,
    WM_API_START_PARENT = 8,
    WM_API_END_PARENT = 9,
    WM_API_START_SCAN = 10,
    WM_API_END_SCAN = 11,
    WM_API_START_CONNECT = 12,
    WM_API_START_MP = 14,
    WM_API_END_MP = 16,
    WM_API_SET_ENTRY = 33,
    WM_API_MEASURE_CHANNEL = 40,
    WM_EVENT_SCAN_START = 3,
    WM_EVENT_PARENT_NOT_FOUND = 4,
    WM_EVENT_CONNECT_START = 6,
    WM_EVENT_MP_START = 10,
    WM_WORK_SIZE = 0xf00,
    WM_STATUS_OFFSET = 0x500,
    WM_QUEUE_SIZE = 32,
    WM_QUEUE_LIMIT = WM_QUEUE_SIZE - 1, /* Reserve a slot for MB_EndToIdle. */
    MB_EVENT_INIT_COMPLETE = 1,
    MB_EVENT_END = 12
};

typedef enum WmState {
    WM_ENDING = -2,
    WM_UNINITIALIZED = -1,
    WM_READY = 0,
    WM_STOP = 1,
    WM_IDLE = 2,
    WM_SCAN = 5,
    WM_CONNECT = 6,
    WM_PARENT = 7,
    WM_MP_PARENT = 9
} WmState;

typedef struct WmCallback {
    u16 api;
    u16 result;
    u16 short_state;  /* MP indication, or WL command ID in other replies. */
    u16 wl_result;
    u16 state;        /* Parent/scan/connect indication or measured channel. */
    u16 busy_ratio;
} WmCallback;

typedef struct NetEvent {
    ds_ptr callback;
    WmCallback wm;
    u32 discovery_epoch;
    u8 mb_state;
} NetEvent;

typedef struct WmDataSet {
    u16 aid_bitmap;
    u16 received_bitmap;
    u8 data[508];
} WmDataSet;

typedef struct WmDataSharing {
    WmDataSet sets[4];
    u16 seq_num[4];
    u16 write_index;
    u16 send_index;
    u16 read_index;
    u16 aid_bitmap;
    u16 data_length;
    u16 station_count;
    u16 set_length;
    u16 port;
    u16 double_mode;
    u16 current_seq_num;
    u16 state;
    u16 reserved;
} WmDataSharing;

DS_STATIC_ASSERT(sizeof(WmDataSet) == 0x200, "WMDataSet size");
DS_STATIC_ASSERT(sizeof(WmDataSharing) == 0x820, "WMDataSharingInfo size");
DS_STATIC_ASSERT(offsetof(WmDataSharing, aid_bitmap) == 0x80e, "WMDataSharingInfo AID bitmap");
DS_STATIC_ASSERT(offsetof(WmDataSharing, state) == 0x81c, "WMDataSharingInfo state");
DS_STATIC_ASSERT(offsetof(WmCallback, state) == 8, "WM callback extended state");

static WmState wm_state = WM_UNINITIALIZED;
static ds_ptr wm_work;
static ds_ptr wm_sharing;
static u32 discovery_epoch;
static NetEvent events[WM_QUEUE_SIZE];
static u32 event_read, event_count;
static int dispatching;
static ds_ptr mb_param, mb_work;
static int mb_active, mb_ending;
static ds_ptr mb_games[16];

static void set_wm_state(WmState state) {
    wm_state = state;
    if (wm_work) {
        DS_FIELD_W(u16, wm_work, WM_STATUS_OFFSET, (u16)state);
    }
}

void ds_net_reset(void) {
    wm_state = WM_UNINITIALIZED;
    wm_work = wm_sharing = 0;
    discovery_epoch = 0;
    event_read = event_count = 0;
    mb_param = mb_work = 0;
    mb_active = mb_ending = 0;
    memset(mb_games, 0, sizeof(mb_games));
}

static void enqueue(NetEvent event) {
    events[(event_read + event_count) % WM_QUEUE_SIZE] = event;
    event_count++;
}

static u32 post_wm(ds_ptr callback, WmCallback reply) {
    if (event_count >= WM_QUEUE_LIMIT) {
        return WM_FIFO_ERROR;
    }
    enqueue((NetEvent){ .callback = callback, .wm = reply, .discovery_epoch = discovery_epoch });
    return WM_OPERATING;
}

static void clear_sharing(void) {
    if (wm_sharing) {
        WmDataSharing *info = DS_PTR(WmDataSharing, wm_sharing);
        info->aid_bitmap = info->state = 0;
        wm_sharing = 0;
    }
}

static void finish_mb(void) {
    clear_sharing();
    set_wm_state(WM_IDLE);
    mb_work = mb_param = 0;
    mb_active = mb_ending = 0;
    memset(mb_games, 0, sizeof(mb_games));
    DS_FIELD_W(ds_ptr, DS_ADDR(WM_DMA_NO), 0x08, 0);
    DS_GLOBAL(ds_ptr, mbc) = 0;
}

void ds_net_poll(void) {
    if (dispatching || event_count == 0) {
        return;
    }
    dispatching = 1;
    for (u32 pending = event_count; pending && event_count; pending--) {
        NetEvent event = events[event_read];
        event_read = (event_read + 1) % WM_QUEUE_SIZE;
        event_count--;
        if (event.mb_state) {
            if (event.mb_state == MB_EVENT_END) {
                finish_mb();
            }
            if (event.callback) {
                DS_ICALL(event.callback, void (*)(u16, s32, ds_ptr), 0, event.mb_state, 0);
            }
            continue;
        }
        if (event.wm.api == WM_API_START_SCAN &&
            (wm_state != WM_SCAN || event.discovery_epoch != discovery_epoch)) {
            continue;
        }
        if (event.wm.api == WM_API_START_CONNECT) {
            if (wm_state != WM_CONNECT || event.discovery_epoch != discovery_epoch) {
                continue;
            }
            if (event.wm.result != WM_SUCCESS) {
                set_wm_state(WM_IDLE);
            }
        }
        if (event.wm.api == WM_API_END) {
            DS_FIELD_W(u16, DS_ADDR(data_02117e20), 0, 0);
            DS_FIELD_W(ds_ptr, DS_ADDR(data_02117e20), 4, 0);
            wm_state = WM_UNINITIALIZED;
            wm_work = 0;
        }
        if (event.callback) {
            ds_ptr mark = ds_stack_mark();
            ds_ptr reply = ds_stack_alloc(0x100);
            memset(DS_PTR(u8, reply), 0, 0x100);
            *DS_PTR(WmCallback, reply) = event.wm;
            DS_ICALL(event.callback, void (*)(ds_ptr), reply);
            ds_stack_restore(mark);
        }
    }
    dispatching = 0;
}

s32 WM_Init(s32 buffer, s32 dma) {
    if (wm_state != WM_UNINITIALIZED) {
        return WM_ILLEGAL_STATE;
    }
    ds_ptr work = (ds_ptr)buffer;
    if (!work || (work & 31u) || (u32)dma > 3) {
        return WM_INVALID_PARAM;
    }
    memset(DS_PTR(u8, work), 0, WM_WORK_SIZE);
    DS_FIELD_W(ds_ptr, work, 0, work + 0x200);
    DS_FIELD_W(ds_ptr, work, 4, work + WM_STATUS_OFFSET);
    DS_FIELD_W(ds_ptr, work, 0x0c, work + 0xd00);
    DS_FIELD_W(ds_ptr, work, 0x10, work + 0xe00);
    DS_FIELD_W(u16, work, 0x14, (u16)dma);
    DS_FIELD_W(u16, DS_ADDR(data_02117e20), 0, 1);
    DS_FIELD_W(ds_ptr, DS_ADDR(data_02117e20), 4, work);
    wm_work = work;
    set_wm_state(WM_READY);
    return WM_SUCCESS;
}

static u32 transition(ds_ptr callback, u16 api, WmState to) {
    u32 result = post_wm(callback, (WmCallback){ .api = api });
    if (result == WM_OPERATING) {
        set_wm_state(to);
    }
    return result;
}

s32 WM_Enable(s32 callback) {
    return wm_state == WM_READY ? (s32)transition((ds_ptr)callback, WM_API_ENABLE, WM_STOP)
                               : WM_ILLEGAL_STATE;
}

s32 WM_PowerOn(s32 callback) {
    return wm_state == WM_STOP ? (s32)transition((ds_ptr)callback, WM_API_POWER_ON, WM_IDLE)
                              : WM_ILLEGAL_STATE;
}

s32 WM_Reset(s32 callback) {
    if (wm_state < WM_IDLE) {
        return WM_ILLEGAL_STATE;
    }
    u32 result = transition((ds_ptr)callback, WM_API_RESET, WM_IDLE);
    if (result == WM_OPERATING) {
        discovery_epoch++;
        clear_sharing();
    }
    return (s32)result;
}

s32 WM_End(s32 callback) {
    if (wm_state != WM_IDLE || mb_active) {
        return WM_ILLEGAL_STATE;
    }
    u32 result = post_wm((ds_ptr)callback, (WmCallback){ .api = WM_API_END });
    if (result == WM_OPERATING) {
        wm_state = WM_ENDING;
    }
    return (s32)result;
}

u16 WM_GetAllowedChannel(void) {
    return wm_state == WM_UNINITIALIZED ? 0x8000u : *DS_PTR(u16, 0x027ffcfau);
}

static u16 dispersion(u16 factor, u16 modulus) {
    const u8 *mac = DS_PTR(u8, 0x027ffcf4u);
    u32 sum = *DS_PTR(u32, 0x027ffc3cu);
    for (u32 i = 0; i < 6; i++) {
        sum += mac[i];
    }
    return (u16)((u16)(sum * factor) % modulus);
}

u16 WM_GetDispersionBeaconPeriod(void) {
    return (u16)(200 + dispersion(7, 20));
}

u16 WM_GetDispersionScanPeriod(void) {
    return (u16)(30 + dispersion(13, 10));
}

u16 WM_GetLinkLevel(void) {
    return 0;
}

u32 WM_MeasureChannel(s32 callback, u16 mode, u16 threshold, u16 channel, u16 time) {
    DS_UNUSED(mode);
    DS_UNUSED(threshold);
    DS_UNUSED(time);
    if (wm_state != WM_IDLE) {
        return WM_ILLEGAL_STATE;
    }
    return post_wm((ds_ptr)callback, (WmCallback){ .api = WM_API_MEASURE_CHANNEL,
                                                  .state = channel, .busy_ratio = 0 });
}

u32 WM_SetParentParameter(s32 callback, ds_ptr param) {
    if (wm_state != WM_IDLE) {
        return WM_ILLEGAL_STATE;
    }
    if (!param || (DS_FIELD_R(u16, param, 4) && !DS_FIELD_R(ds_ptr, param, 0))) {
        return WM_INVALID_PARAM;
    }
    u16 key_share = DS_FIELD_R(u16, param, 0x14);
    if (DS_FIELD_R(u16, param, 0x34) + (key_share ? 42 : 0) > 512 ||
        DS_FIELD_R(u16, param, 0x36) + (key_share ? 6 : 0) > 512) {
        return WM_INVALID_PARAM;
    }
    return post_wm((ds_ptr)callback, (WmCallback){ .api = WM_API_SET_PARENT_PARAM });
}

s32 WM_StartParent(ds_ptr callback) {
    return wm_state == WM_IDLE ? (s32)transition(callback, WM_API_START_PARENT, WM_PARENT)
                              : WM_ILLEGAL_STATE;
}

s32 WM_EndParent(s32 callback) {
    return wm_state == WM_PARENT ? (s32)transition((ds_ptr)callback, WM_API_END_PARENT, WM_IDLE)
                                : WM_ILLEGAL_STATE;
}

s32 WM_SetEntry(s32 callback, s32 enabled) {
    DS_UNUSED(enabled);
    if (wm_state != WM_PARENT && wm_state != WM_MP_PARENT) {
        return WM_ILLEGAL_STATE;
    }
    return (s32)post_wm((ds_ptr)callback, (WmCallback){ .api = WM_API_SET_ENTRY });
}

u32 WM_StartScan(s32 callback, ds_ptr param) {
    if (wm_state != WM_IDLE && wm_state != WM_SCAN) {
        return WM_ILLEGAL_STATE;
    }
    if (!param || !DS_FIELD_R(ds_ptr, param, 0)) {
        return WM_INVALID_PARAM;
    }
    u16 channel = DS_FIELD_R(u16, param, 4);
    if (channel < 1 || channel > 14) {
        return WM_INVALID_PARAM;
    }
    if (event_count > WM_QUEUE_LIMIT - 2) {
        return WM_FIFO_ERROR;
    }
    set_wm_state(WM_SCAN);
    discovery_epoch++;
    post_wm((ds_ptr)callback, (WmCallback){ .api = WM_API_START_SCAN, .state = WM_EVENT_SCAN_START });
    return post_wm((ds_ptr)callback, (WmCallback){ .api = WM_API_START_SCAN,
                                                 .state = WM_EVENT_PARENT_NOT_FOUND });
}

s32 WM_EndScan(s32 callback) {
    if (wm_state != WM_SCAN) {
        return WM_ILLEGAL_STATE;
    }
    u32 result = transition((ds_ptr)callback, WM_API_END_SCAN, WM_IDLE);
    if (result == WM_OPERATING) {
        discovery_epoch++;
    }
    return (s32)result;
}

u32 WM_StartConnectEx(s32 callback, ds_ptr bss, ds_ptr ssid, s32 power_save, u16 auth) {
    DS_UNUSED(ssid);
    DS_UNUSED(power_save);
    DS_UNUSED(auth);
    if (wm_state != WM_IDLE) {
        return WM_ILLEGAL_STATE;
    }
    if (!bss) {
        return WM_INVALID_PARAM;
    }
    if (event_count > WM_QUEUE_LIMIT - 2) {
        return WM_FIFO_ERROR;
    }
    set_wm_state(WM_CONNECT);
    discovery_epoch++;
    post_wm((ds_ptr)callback, (WmCallback){ .api = WM_API_START_CONNECT, .state = WM_EVENT_CONNECT_START });
    return post_wm((ds_ptr)callback, (WmCallback){ .api = WM_API_START_CONNECT,
                                                 .result = WM_FAILED_CONNECT });
}

u32 WM_Disconnect(s32 callback, u16 aid) {
    DS_UNUSED(callback);
    if (wm_state != WM_PARENT && wm_state != WM_MP_PARENT) {
        return WM_ILLEGAL_STATE;
    }
    return aid == 0 || aid > 15 ? WM_INVALID_PARAM : WM_NO_CHILD;
}

/* WM_StartMP */
u32 func_020d78c0(s32 callback, ds_ptr recv, s32 recv_size, ds_ptr send, u16 send_size, u16 frequency) {
    DS_UNUSED(frequency);
    if (wm_state != WM_PARENT) {
        return WM_ILLEGAL_STATE;
    }
    if (!recv || !send || recv_size <= 0 || (recv_size & 63) ||
        !send_size || (send_size & 31u)) {
        return WM_INVALID_PARAM;
    }
    u32 result = post_wm((ds_ptr)callback,
                         (WmCallback){ .api = WM_API_START_MP, .short_state = WM_EVENT_MP_START });
    if (result == WM_OPERATING) {
        set_wm_state(WM_MP_PARENT);
    }
    return result;
}

s32 WM_EndMP(s32 callback) {
    return wm_state == WM_MP_PARENT && !wm_sharing
        ? (s32)transition((ds_ptr)callback, WM_API_END_MP, WM_PARENT) : WM_ILLEGAL_STATE;
}

static u16 count_aids(u16 bitmap) {
    u16 count = 0;
    for (; bitmap; bitmap >>= 1) {
        count += bitmap & 1u;
    }
    return count;
}

u32 WM_StartDataSharing(ds_ptr addr, u16 port, u16 bitmap, u16 length, s32 double_mode) {
    if (wm_state != WM_MP_PARENT || wm_sharing) {
        return WM_ILLEGAL_STATE;
    }
    if (!addr || port >= 16 || !bitmap) {
        return WM_INVALID_PARAM;
    }
    WmDataSharing *info = DS_PTR(WmDataSharing, addr);
    memset(info, 0, sizeof(*info));
    u16 count = count_aids(bitmap | 1u);
    info->data_length = length;
    info->port = port;
    info->double_mode = double_mode != 0;
    info->station_count = count;
    u32 data_bytes = (u32)length * count;
    if (data_bytes > sizeof(info->sets[0].data)) {
        return WM_INVALID_PARAM;
    }
    info->aid_bitmap = bitmap | 1u;
    info->set_length = (u16)(data_bytes + 4u);
    info->state = 1;
    for (u32 i = 0; i < 4; i++) {
        info->sets[i].aid_bitmap = 1;
    }
    info->write_index = info->send_index = info->double_mode ? 2 : 1;
    for (u32 i = 0; i < info->send_index; i++) {
        info->seq_num[i] = 0xffffu;
    }
    wm_sharing = addr;
    return WM_SUCCESS;
}

/* WM_EndDataSharing */
s32 func_020d7d48(ds_ptr addr) {
    if (wm_state != WM_MP_PARENT) {
        return WM_ILLEGAL_STATE;
    }
    if (!addr) {
        return WM_INVALID_PARAM;
    }
    if (addr != wm_sharing) {
        return WM_ILLEGAL_STATE;
    }
    clear_sharing();
    return WM_SUCCESS;
}

u32 WM_StepDataSharing(ds_ptr addr, ds_ptr send, ds_ptr receive) {
    if (wm_state != WM_MP_PARENT) {
        return WM_ILLEGAL_STATE;
    }
    if (!addr || !send || !receive) {
        return WM_INVALID_PARAM;
    }
    return addr == wm_sharing ? WM_NO_CHILD : WM_ILLEGAL_STATE;
}

ds_ptr WM_GetSharedDataAddress(ds_ptr addr, ds_ptr receive, u16 aid) {
    if (!addr || !receive || aid >= 16) {
        return 0;
    }
    const WmDataSet *set = DS_PTR(WmDataSet, receive);
    u16 bit = (u16)(1u << aid);
    if (!(set->aid_bitmap & set->received_bitmap & bit)) {
        return 0;
    }
    u32 length = DS_PTR(WmDataSharing, addr)->data_length;
    u32 offset = (u32)count_aids((u16)(set->aid_bitmap & (bit - 1u))) * length;
    return offset + length <= sizeof(set->data) ? receive + 4u + offset : 0;
}

enum {
    MB_HEADER_ADDR = 0x027ffe00u,
    MB_BOOT_TYPE = 0x027ffc40u,
    MB_HEADER_SIZE = 0x160,
    MB_AUTH_SIZE = 0x88,
    MB_CACHE_OFFSET = MB_HEADER_SIZE + MB_AUTH_SIZE,
    MB_CACHE_SIZE = 0x70,
    MB_SOURCE_OFFSET = MB_CACHE_OFFSET + MB_CACHE_SIZE,
    MB_PAYLOAD_OFFSET = MB_SOURCE_OFFSET + 0x10,
    MB_CACHE_BLOCK = 0x4400,
    MB_COMMON_SIZE = 0x1340,
    MB_PARAM_SIZE = 0x1e00,
    MB_USER_SIZE = 0x16
};

typedef struct MbCacheEntry {
    u32 source;
    u32 size;
    ds_ptr buffer;
    u32 state;
} MbCacheEntry;

typedef struct MbCache {
    u32 lifetime;
    u32 recent;
    ds_ptr list;
    u32 size;
    char archive_name[4];
    u32 archive_name_size;
    ds_ptr archive;
    u8 reserved[20];
    MbCacheEntry entries[4];
} MbCache;

DS_STATIC_ASSERT(sizeof(MbCache) == MB_CACHE_SIZE, "MB cache size");
DS_STATIC_ASSERT(MB_PAYLOAD_OFFSET == 0x268, "MB segment payload offset");

/* MB_Init. The second argument points to MBUserInfo, including the UTF-16 name. */
s32 func_020dc470(ds_ptr work, ds_ptr user, s32 group, s32 tag, s32 dma) {
    if (mb_work) {
        return 2;
    }
    if (!work || !user || (u32)dma > 3) {
        return 1;
    }
    mb_param = (work + 31u) & ~31u;
    mb_work = mb_param + MB_PARAM_SIZE;
    memset(DS_PTR(u8, mb_param), 0, MB_PARAM_SIZE + MB_COMMON_SIZE);
    DS_FIELD_W(u16, DS_ADDR(WM_DMA_NO), 0, (u16)dma);
    DS_FIELD_W(ds_ptr, DS_ADDR(WM_DMA_NO), 8, mb_param);
    DS_GLOBAL(ds_ptr, mbc) = mb_work;
    memcpy(DS_PTR(u8, mb_work + 0x1300), DS_PTR(u8, user), MB_USER_SIZE);
    u8 name_size = DS_FIELD_R(u8, user, 1);
    memcpy(DS_PTR(u8, mb_param + 0x530), DS_PTR(u8, user + 2),
           2u * (name_size > 10 ? 10 : name_size));
    if (name_size < 10) {
        DS_FIELD_W(u16, mb_work, 0x1302 + 2u * name_size, 0);
    }
    DS_FIELD_W(u16, mb_work, 0x1316, 1);
    DS_FIELD_W(u32, mb_param, 8, (u32)group);
    DS_FIELD_W(u16, mb_param, 0x0c, tag == 0x10000 ? 1 : (u16)tag);
    DS_FIELD_W(u16, mb_param, 0x10, 15);
    DS_FIELD_W(u16, mb_param, 0x16, 1);
    DS_FIELD_W(u16, mb_param, 0x18, WM_GetDispersionBeaconPeriod());
    DS_FIELD_W(u16, mb_param, 0x500, 256);
    DS_FIELD_W(u16, mb_param, 0x502, 8);
    DS_FIELD_W(ds_ptr, mb_param, 0x504, mb_work + 0x400);
    DS_FIELD_W(u16, mb_param, 0x52c, 1);
    return 0;
}

s32 MB_SetParentCommParam(s32 parent_size, s32 max_children) {
    if (!mb_param || mb_active || parent_size < 0xe4 || parent_size > 0x1fe ||
        max_children < 0 || max_children > 15 ||
        4 * (parent_size + 38) + 74 + 256 + max_children * (4 * (8 + 32) + 112) >= 0x15e0) {
        return 0;
    }
    DS_FIELD_W(u16, mb_param, 0x10, (u16)max_children);
    DS_FIELD_W(u16, mb_param, 0x500, (u16)parent_size);
    return 1;
}

void MB_CommSetParentStateCallback(s32 callback) {
    if (mb_work) {
        DS_FIELD_W(ds_ptr, mb_work, 0x14e4, (ds_ptr)callback);
    }
}

s32 MB_StartParentFromIdle(s32 channel) {
    if (!mb_work || mb_active || wm_state != WM_IDLE || event_count >= WM_QUEUE_LIMIT) {
        return 8;
    }
    mb_active = 1;
    set_wm_state(WM_MP_PARENT);
    DS_FIELD_W(u16, mb_param, 0x32, (u16)channel);
    DS_FIELD_W(u8, mb_param, 0x50d, 1);
    DS_FIELD_W(u32, mb_work, 0x1320, 1);
    DS_FIELD_W(u32, mb_work, 0x1318, DS_FIELD_R(u16, mb_param, 0x500) - 6u);
    enqueue((NetEvent){ .callback = DS_FIELD_R(ds_ptr, mb_work, 0x14e4),
                        .mb_state = MB_EVENT_INIT_COMPLETE });
    return 0;
}

void MB_EndToIdle(void) {
    if (!mb_active || mb_ending) {
        return;
    }
    mb_ending = 1;
    enqueue((NetEvent){ .callback = DS_FIELD_R(ds_ptr, mb_work, 0x14e4),
                        .mb_state = MB_EVENT_END });
}

s32 MB_CommGetChildUser(s32 aid) {
    DS_UNUSED(aid);
    return 0;
}

s32 MB_CommIsBootable(s32 aid) {
    DS_UNUSED(aid);
    return 0;
}

/* MB_CommResponseRequest. Offline there is no child in a requestable state. */
s32 func_020d89bc(u16 aid, s32 response) {
    DS_UNUSED(aid);
    DS_UNUSED(response);
    return 0;
}

void MB_DisconnectChild(u16 aid) {
    DS_UNUSED(aid);
    /* No child AID was assigned. */
}

void MB_ReadMultiBootParentBssDesc(ds_ptr dst, s16 parent_size, s16 child_size, s32 key_share, s32 continuous) {
    if (!dst) {
        return;
    }
    if (*DS_PTR(u16, MB_BOOT_TYPE) == 2) {
        memcpy(DS_PTR(u8, dst), DS_PTR(u8, MB_BOOT_TYPE + 2u), 0x3c);
    } else {
        memset(DS_PTR(u8, dst), 0, 0x3c);
    }
    DS_FIELD_W(u16, dst, 0x3c, 0x10);
    DS_FIELD_W(u16, dst, 0x40, 1);
    DS_FIELD_W(u8, dst, 0x42, 0);
    DS_FIELD_W(u32, dst, 0x44, DS_FIELD_R(u16, dst, 0x0c) | ((u32)DS_FIELD_R(u16, dst, 0x0e) << 16));
    DS_FIELD_W(u16, dst, 0x48, DS_FIELD_R(u16, dst, 0x10));
    DS_FIELD_W(u8, dst, 0x4a, 0);
    DS_FIELD_W(u8, dst, 0x4b, 1u | (key_share ? 4u : 0u) | (continuous ? 8u : 0u));
    DS_FIELD_W(u16, dst, 0x4c, (u16)parent_size);
    DS_FIELD_W(u16, dst, 0x4e, (u16)child_size);
}

/* A segment is the staged cartridge image or a NitroFS file at its current
 * cursor. Existing FSFile offsets describe the contiguous ROM range. */
typedef struct MbRom {
    const u8 *header;
    const u8 *data;
    u32 start;
    u32 size;
    ds_ptr archive;
} MbRom;

static u32 rom_word(const u8 *p) {
    return (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24);
}

static MbRom segment_source(ds_ptr file) {
    const u8 *rom = ds_rom_data();
    u32 size = ds_rom_size();
    if (!file) {
        return (MbRom){ .header = DS_PTR(u8, MB_HEADER_ADDR), .data = rom, .size = size };
    }
    ds_ptr arc = DS_FIELD_R(ds_ptr, file, 8);
    u32 pos = DS_FIELD_R(u32, file, 0x2c);
    u32 end = DS_FIELD_R(u32, file, 0x28);
    if (!rom || !arc || !(DS_FIELD_R(u32, file, 0x0c) & 0x10u) ||
        end > size || pos > end || end - pos < 0x60) {
        return (MbRom){0};
    }
    return (MbRom){ rom + pos, rom + pos, pos, end - pos, arc };
}

u32 MB_GetSegmentLength(ds_ptr file) {
    MbRom rom = segment_source(file);
    if (!rom.header) {
        return 0;
    }
    u64 bytes = (u64)rom_word(rom.header + 0x2c) + rom_word(rom.header + 0x3c) + MB_PAYLOAD_OFFSET;
    if (bytes > UINT32_MAX) {
        return 0;
    }
    return bytes < 0x10000u ? 0x10000u : (u32)bytes;
}

static int rom_has_range(const MbRom *rom, u32 start, u32 length) {
    return start <= rom->size && length <= rom->size - start;
}

/* MB_ReadSegment. Retain the SDK descriptor and its complete/partial cache
 * layout so the download-play setup path can register a segment offline. */
s32 func_020d9da4(ds_ptr file, ds_ptr buffer, u32 length) {
    MbRom rom = segment_source(file);
    if (!buffer || length < MB_PAYLOAD_OFFSET || !rom.data || rom.size < MB_HEADER_SIZE) {
        return 0;
    }
    u32 arm9 = rom_word(rom.header + 0x20);
    u32 arm7 = rom_word(rom.header + 0x30);
    u32 arm9_size = rom_word(rom.header + 0x2c);
    u32 arm7_size = rom_word(rom.header + 0x3c);
    u32 space = length - MB_PAYLOAD_OFFSET;
    int full = arm9_size <= space && arm7_size <= space - arm9_size;
    if (!rom_has_range(&rom, arm9, arm9_size) || !rom_has_range(&rom, arm7, arm7_size) ||
        (!full && (space < 3 * MB_CACHE_BLOCK || arm9_size < 3 * MB_CACHE_BLOCK))) {
        return 0;
    }

    u8 *dst = DS_PTR(u8, buffer);
    memcpy(dst, rom.header, MB_HEADER_SIZE);
    if (!file) {
        DS_FIELD_W(u32, buffer, 0x60, DS_FIELD_R(u32, buffer, 0x60) | 0x406000u);
    }
    u32 auth = rom_word(rom.header + 0x80);
    if (!auth) {
        auth = 0x1000000;
    }
    memset(dst + MB_HEADER_SIZE, 0, MB_AUTH_SIZE);
    if (rom_has_range(&rom, auth, MB_AUTH_SIZE)) {
        memcpy(dst + MB_HEADER_SIZE, rom.data + auth, MB_AUTH_SIZE);
    }

    MbCache *cache = DS_PTR(MbCache, buffer + MB_CACHE_OFFSET);
    *cache = (MbCache){ .entries = {{ 0, MB_HEADER_SIZE, buffer, 3 }} };
    const u8 *name = rom.archive ? DS_PTR(u8, rom.archive) : (const u8 *)"rom";
    while (cache->archive_name_size < 3 && name[cache->archive_name_size]) {
        u32 i = cache->archive_name_size++;
        cache->archive_name[i] = (char)name[i];
    }
    DS_FIELD_W(u32, buffer, MB_SOURCE_OFFSET, 0);
    DS_FIELD_W(u32, buffer, MB_SOURCE_OFFSET + 4, rom.start + arm9);
    DS_FIELD_W(u32, buffer, MB_SOURCE_OFFSET + 8, rom.start + arm7);
    DS_FIELD_W(u32, buffer, MB_SOURCE_OFFSET + 12, 0);

    ds_ptr payload = buffer + MB_PAYLOAD_OFFSET;
    if (full) {
        memcpy(dst + MB_PAYLOAD_OFFSET, rom.data + arm9, arm9_size);
        memcpy(dst + MB_PAYLOAD_OFFSET + arm9_size, rom.data + arm7, arm7_size);
        cache->entries[1] = (MbCacheEntry){ rom.start + arm9, arm9_size, payload, 3 };
        cache->entries[2] = (MbCacheEntry){ rom.start + arm7, arm7_size, payload + arm9_size, 3 };
    } else {
        memcpy(dst + MB_PAYLOAD_OFFSET, rom.data + arm9, 3 * MB_CACHE_BLOCK);
        for (u32 i = 0; i < 3; i++) {
            u32 delta = i * MB_CACHE_BLOCK;
            cache->entries[i + 1] = (MbCacheEntry){ rom.start + arm9 + delta, MB_CACHE_BLOCK,
                                                   payload + delta, i ? 2u : 3u };
        }
    }
    return 1;
}

s32 MB_RegisterFile(ds_ptr registry, ds_ptr segment) {
    if (!mb_active || mb_ending || !registry || !segment) {
        return 0;
    }
    for (u32 i = 0; i < 16; i++) {
        if (mb_games[i] == registry) {
            return 0;
        }
        if (!mb_games[i]) {
            mb_games[i] = registry;
            DS_FIELD_W(u8, mb_work, 0x1524, (u8)(i + 1));
            return 1;
        }
    }
    return 0;
}
