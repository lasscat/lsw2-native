#include "ds_compat.h"
#include "ds_snd.h"
#include "game_protos.h"

#include <string.h>

enum {
    SND_COMMAND_COUNT = 256,
    SND_REPLY_LIMIT = 8,
    SND_REPLY_SLOTS = 9,
    SND_COMMAND_BLOCK = 1,
    SND_START_TIMER = 12,
    SND_STOP_TIMER = 13,
    SND_SETUP_PCM = 14,
    SND_SETUP_CAPTURE = 17,
    SND_SETUP_ALARM = 18,
    SND_SET_TIMER = 19,
    SND_SET_VOLUME = 20,
    SND_SET_PAN = 21,
    SND_SET_MASTER_VOLUME = 23,
    SND_SET_OUTPUT = 25,
    SND_LOCK_CHANNEL = 26,
    SND_SET_SHARED_WORK = 29
};

typedef struct SndCommand {
    ds_ptr next;
    u32 id;
    u32 arg[4];
} SndCommand;

typedef struct SndCommandQueue {
    ds_ptr free_head;
    u32 finished_tag;
    ds_ptr pending_head;
    ds_ptr pending_tail;
    ds_ptr free_tail;
    u32 reply_read;
    u32 reply_write;
    u32 reply_count;
    u32 next_tag;
} SndCommandQueue;

typedef struct SndAlarmHandler {
    ds_ptr callback;
    ds_ptr arg;
    u8 generation;
    u8 padding[3];
} SndAlarmHandler;

typedef struct SndAlarm {
    u32 delay;
    u32 period;
    u32 remaining;
    u8 generation;
} SndAlarm;

DS_STATIC_ASSERT(sizeof(SndCommand) == 24, "SNDCommand size");
DS_STATIC_ASSERT(sizeof(SndCommandQueue) == 0x24, "SND command queue size");
DS_STATIC_ASSERT(sizeof(SndAlarmHandler) == 12, "SND alarm handler size");

static DsSndState sound;
static SndAlarm alarms[DS_SND_ALARM_CNT];
static u32 free_commands;
static int initialized;

static SndCommandQueue *command_queue(void) {
    return DS_PTR(SndCommandQueue, DS_ADDR(sFreeList));
}

static SndAlarmHandler *alarm_handlers(void) {
    return DS_PTR(SndAlarmHandler, 0x021172e0u);
}

static void publish_channel_status(void) {
    DS_FIELD_W(u16, DS_ADDR(sSharedWork), 8, sound.active_channels);
}

static void init_shared_work(void) {
    ds_ptr shared = DS_ADDR(sSharedWork);
    DS_FIELD_W(ds_ptr, 0x02117340u, 0, shared);
    memset(DS_PTR(u8, shared), 0, 12);
    for (u32 player = 0; player < 16; player++) {
        ds_ptr vars = shared + 0x20u + player * 0x24u;
        memset(DS_PTR(u8, vars), 0xff, 0x20);
        DS_FIELD_W(u32, vars, 0x20, 0);
    }
    memset(DS_PTR(u8, shared + 0x260), 0xff, 0x20);
}

const DsSndState *ds_snd_state(void) {
    return &sound;
}

void ds_snd_reset(void) {
    memset(&sound, 0, sizeof(sound));
    memset(alarms, 0, sizeof(alarms));
    free_commands = 0;
    initialized = 0;
}

void ds_snd_finish_channel(u32 channel, u32 start_count) {
    if (channel < SND_CHANNEL_CNT && initialized &&
        sound.channels[channel].start_count == start_count) {
        sound.active_channels &= (u16)~(1u << channel);
        publish_channel_status();
    }
}

void SNDi_CallAlarmHandler(s32 message) {
    u32 index = (u32)message & 0xffu;
    if (index >= DS_SND_ALARM_CNT) {
        return;
    }
    const SndAlarmHandler *handler = &alarm_handlers()[index];
    if (handler->callback && handler->generation == ((u32)message >> 8 & 0xffu)) {
        if (handler->callback == DS_ADDR(func_020ba0a4)) {
            /* The game's capture alarm ignores r0 and has a native void(void) prototype. */
            DS_ICALL0(handler->callback, void (*)(void));
        } else {
            DS_ICALL(handler->callback, void (*)(ds_ptr), handler->arg);
        }
    }
}

void ds_snd_advance(u32 ticks) {
    for (u32 i = 0; i < DS_SND_ALARM_CNT; i++) {
        u32 elapsed = ticks;
        SndAlarm *alarm = &alarms[i];
        while (sound.active_alarms & (1u << i)) {
            if (elapsed < alarm->remaining) {
                alarm->remaining -= elapsed;
                break;
            }
            elapsed -= alarm->remaining;
            alarm->remaining = alarm->period;
            if (alarm->period == 0) {
                sound.active_alarms &= (u8)~(1u << i);
            }
            SNDi_CallAlarmHandler((s32)(i | ((u32)alarm->generation << 8)));
        }
    }
}

static void apply_command(const SndCommand *cmd) {
    const u32 *a = cmd->arg;
    switch (cmd->id) {
    case SND_START_TIMER:
        sound.active_channels |= (u16)a[0];
        sound.active_captures |= (u8)(a[1] & 3u);
        sound.active_alarms |= (u8)a[2];
        for (u32 i = 0; i < SND_CHANNEL_CNT; i++) {
            if (a[0] & (1u << i)) {
                sound.channels[i].start_count++;
            }
        }
        for (u32 i = 0; i < DS_SND_ALARM_CNT; i++) {
            if (a[2] & (1u << i)) {
                alarms[i].remaining = alarms[i].delay;
            }
        }
        break;
    case SND_STOP_TIMER:
        sound.active_channels &= (u16)~a[0];
        sound.active_captures &= (u8)~a[1];
        sound.active_alarms &= (u8)~a[2];
        break;
    case SND_SETUP_PCM: {
        u32 channel = a[0] & 0xffffu;
        if (channel >= SND_CHANNEL_CNT) {
            break;
        }
        DsSndChannel *pcm = &sound.channels[channel];
        sound.active_channels &= (u16)~(1u << channel);
        pcm->pcm = a[1];
        pcm->timer = (u16)(a[0] >> 16);
        pcm->length_words = a[2] & 0x3fffffu;
        pcm->volume_shift = (u8)(a[2] >> 22 & 3u);
        pcm->volume = (u8)(a[2] >> 24 & 127u);
        pcm->loop_start_words = a[3] & 0xffffu;
        pcm->pan = (u8)(a[3] >> 16 & 127u);
        pcm->format = (u8)(a[3] >> 24 & 3u);
        pcm->repeat = (u8)(a[3] >> 26 & 3u);
        break;
    }
    case SND_SETUP_CAPTURE: {
        u32 index = a[2] >> 31;
        sound.active_captures &= (u8)~(1u << index);
        sound.captures[index] = (DsSndCapture){
            a[0], (u16)a[1], (u8)(a[2] >> 30 & 1u), (u8)(a[2] >> 29 & 1u),
            (u8)(a[2] >> 28 & 1u), (u8)(a[2] >> 27 & 1u)
        };
        break;
    }
    case SND_SETUP_ALARM:
        sound.active_alarms &= (u8)~(1u << a[0]);
        alarms[a[0]] = (SndAlarm){ .delay = a[1], .period = a[2], .generation = (u8)a[3] };
        break;
    case SND_SET_TIMER:
    case SND_SET_VOLUME:
    case SND_SET_PAN:
        for (u32 i = 0; i < SND_CHANNEL_CNT; i++) {
            if (!(a[0] & (1u << i))) {
                continue;
            }
            DsSndChannel *channel = &sound.channels[i];
            if (cmd->id == SND_SET_TIMER) {
                channel->timer = (u16)a[1];
            } else if (cmd->id == SND_SET_VOLUME) {
                channel->volume = (u8)(a[1] & 127u);
                channel->volume_shift = (u8)(a[2] & 3u);
            } else {
                channel->pan = (u8)(a[1] & 127u);
            }
        }
        break;
    case SND_SET_MASTER_VOLUME:
        sound.master_volume = (u8)(a[0] & 127u);
        break;
    case SND_SET_OUTPUT:
        sound.output_left = (u8)(a[0] & 3u);
        sound.output_right = (u8)(a[1] & 3u);
        sound.channel_1_output = (u8)(a[2] & 1u);
        sound.channel_3_output = (u8)(a[3] & 1u);
        break;
    case SND_LOCK_CHANNEL:
        sound.locked_channels |= (u16)a[0];
        break;
    case SND_SET_SHARED_WORK:
        break;
    }
}

static void push_command(u32 id, u32 a0, u32 a1, u32 a2, u32 a3) {
    SND_Init();
    SND_WaitForFreeCommand(1);
    SndCommandQueue *queue = command_queue();
    ds_ptr addr = queue->free_head;
    SndCommand *cmd = DS_PTR(SndCommand, addr);
    queue->free_head = cmd->next;
    if (!queue->free_head) {
        queue->free_tail = 0;
    }
    free_commands--;
    *cmd = (SndCommand){ .id = id, .arg = { a0, a1, a2, a3 } };
    if (queue->pending_tail) {
        DS_PTR(SndCommand, queue->pending_tail)->next = addr;
    } else {
        queue->pending_head = addr;
    }
    queue->pending_tail = addr;
}

void SND_Init(void) {
    if (initialized) {
        return;
    }
    ds_arena_init();
    initialized = 1;
    DS_GLOBAL(u32, data_021157e4) = 1;
    sound.master_volume = 127;
    ds_ptr base = DS_ADDR(sCommandArray);
    SndCommand *pool = DS_PTR(SndCommand, base);
    for (u32 i = 0; i < SND_COMMAND_COUNT; i++) {
        pool[i] = (SndCommand){ .next = i + 1 < SND_COMMAND_COUNT
            ? base + (i + 1) * sizeof(*pool) : 0 };
    }
    *command_queue() = (SndCommandQueue){
        .free_head = base,
        .free_tail = base + (SND_COMMAND_COUNT - 1) * sizeof(*pool),
        .next_tag = 1
    };
    free_commands = SND_COMMAND_COUNT;
    memset(alarm_handlers(), 0, DS_SND_ALARM_CNT * sizeof(SndAlarmHandler));
    init_shared_work();
    push_command(SND_SET_SHARED_WORK, DS_ADDR(sSharedWork), 0, 0, 0);
    SND_FlushCommand(SND_COMMAND_BLOCK);
}

s32 SND_GetCurrentCommandTag(void) {
    SndCommandQueue *queue = command_queue();
    return (s32)(queue->pending_head ? queue->next_tag : queue->finished_tag);
}

s32 SND_IsFinishedCommandTag(s32 tag) {
    u32 finished = command_queue()->finished_tag;
    /* Match the SDK's unsigned distance comparison, including the midpoint. */
    return (u32)tag > finished ? (u32)tag - finished >= 0x80000000u
                               : finished - (u32)tag < 0x80000000u;
}

ds_ptr SND_RecvCommandReply(u32 flags) {
    DS_UNUSED(flags);
    SndCommandQueue *queue = command_queue();
    /* The offline ARM7 has already processed every submitted list. */
    if (queue->reply_count == 0) {
        return 0;
    }
    ds_ptr *replies = DS_PTR(ds_ptr, DS_ADDR(sWaitingCommandListQueue));
    ds_ptr head = replies[queue->reply_read];
    queue->reply_read = (queue->reply_read + 1) % SND_REPLY_SLOTS;
    queue->reply_count--;
    queue->finished_tag++;

    ds_ptr tail = head;
    free_commands++;
    while (DS_PTR(SndCommand, tail)->next) {
        tail = DS_PTR(SndCommand, tail)->next;
        free_commands++;
    }
    if (queue->free_tail) {
        DS_PTR(SndCommand, queue->free_tail)->next = head;
    } else {
        queue->free_head = head;
    }
    queue->free_tail = tail;
    return head;
}

s32 SND_FlushCommand(u32 flags) {
    SndCommandQueue *queue = command_queue();
    if (!queue->pending_head) {
        return 1;
    }
    if (queue->reply_count == SND_REPLY_LIMIT) {
        if (!(flags & SND_COMMAND_BLOCK)) {
            return 0;
        }
        SND_RecvCommandReply(SND_COMMAND_BLOCK);
    }
    for (ds_ptr addr = queue->pending_head; addr; ) {
        const SndCommand *cmd = DS_PTR(SndCommand, addr);
        apply_command(cmd);
        addr = cmd->next;
    }
    publish_channel_status();
    DS_FIELD_W(u32, DS_ADDR(sSharedWork), 0, queue->next_tag);
    DS_FIELD_W(ds_ptr, DS_ADDR(sWaitingCommandListQueue), queue->reply_write * 4u,
               queue->pending_head);
    queue->reply_write = (queue->reply_write + 1) % SND_REPLY_SLOTS;
    queue->reply_count++;
    queue->next_tag++;
    queue->pending_head = 0;
    queue->pending_tail = 0;
    return 1;
}

void SND_WaitForCommandProc(s32 tag) {
    while (!SND_IsFinishedCommandTag(tag) && SND_RecvCommandReply(0)) {
    }
    SndCommandQueue *queue = command_queue();
    if (!SND_IsFinishedCommandTag(tag) && queue->pending_head && (u32)tag == queue->next_tag) {
        SND_FlushCommand(SND_COMMAND_BLOCK);
        SND_RecvCommandReply(SND_COMMAND_BLOCK);
    }
}

void SND_WaitForFreeCommand(s32 count) {
    SND_Init();
    if (count <= 0 || count > SND_COMMAND_COUNT) {
        return;
    }
    while (free_commands < (u32)count) {
        if (!SND_RecvCommandReply(0)) {
            SND_FlushCommand(SND_COMMAND_BLOCK);
        }
    }
}

void SND_LockChannel(s32 mask, s32 flags) {
    push_command(SND_LOCK_CHANNEL, (u32)mask, (u32)flags, 0, 0);
}

void SND_SetupChannelPcm(s32 channel, s32 format, ds_ptr pcm, s32 repeat,
                         s32 loop_start, s32 length, s32 volume, s32 shift, s32 timer, s32 pan) {
    push_command(SND_SETUP_PCM, (u32)channel | ((u32)timer << 16), pcm,
                 (u32)length | ((u32)volume << 24) | ((u32)shift << 22),
                 (u32)loop_start | ((u32)repeat << 26) | ((u32)format << 24) | ((u32)pan << 16));
}

void SND_SetupCapture(s32 capture, s32 format, s32 buffer, s32 length,
                      s32 repeat, s32 input, s32 output) {
    push_command(SND_SETUP_CAPTURE, (ds_ptr)buffer, (u32)length, ((u32)capture << 31) |
                 ((u32)format << 30) | ((u32)repeat << 29) | ((u32)input << 28) |
                 ((u32)output << 27), 0);
}

void SND_SetupAlarm(s32 alarm, s32 delay, s32 period, s32 callback, s32 arg) {
    if ((u32)alarm >= DS_SND_ALARM_CNT) {
        return;
    }
    SND_Init();
    SndAlarmHandler *handler = &alarm_handlers()[alarm];
    handler->callback = (ds_ptr)callback;
    handler->arg = (ds_ptr)arg;
    handler->generation++;
    push_command(SND_SETUP_ALARM, (u32)alarm, (u32)delay, (u32)period, handler->generation);
}

void SND_StartTimer(s32 channels, s32 captures, s32 alarm_mask, s32 flags) {
    push_command(SND_START_TIMER, (u32)channels, (u32)captures, (u32)alarm_mask, (u32)flags);
}

void SND_StopTimer(u32 channels, u32 captures, u32 alarm_mask, u32 flags) {
    SND_Init();
    for (u32 i = 0; i < DS_SND_ALARM_CNT; i++) {
        if (alarm_mask & (1u << i)) {
            alarm_handlers()[i].generation++;
        }
    }
    push_command(SND_STOP_TIMER, channels, captures, alarm_mask, flags);
}

void SND_SetChannelVolume(s32 mask, s32 volume, s32 shift) {
    push_command(SND_SET_VOLUME, (u32)mask, (u32)volume, (u32)shift, 0);
}

void SND_SetChannelPan(s32 mask, s32 pan) {
    push_command(SND_SET_PAN, (u32)mask, (u32)pan, 0, 0);
}

void SND_SetChannelTimer(s32 mask, s32 timer) {
    push_command(SND_SET_TIMER, (u32)mask, (u32)timer, 0, 0);
}

void SND_SetMasterVolume(s32 volume) {
    push_command(SND_SET_MASTER_VOLUME, (u32)volume, 0, 0, 0);
}

void SND_SetOutputSelector(s32 left, s32 right, s32 channel1, s32 channel3) {
    push_command(SND_SET_OUTPUT, (u32)left, (u32)right, (u32)channel1, (u32)channel3);
}

u16 SND_GetChannelStatus(void) {
    return sound.active_channels;
}
