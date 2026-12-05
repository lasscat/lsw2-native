/* ARM7 sound state exposed to the native audio backend. */
#ifndef LSW2_DS_SND_H
#define LSW2_DS_SND_H

#include "ds_types.h"

#ifdef __cplusplus
extern "C" {
#endif

enum { SND_CHANNEL_CNT = 16, DS_SND_CAPTURE_CNT = 2, DS_SND_ALARM_CNT = 8 };

typedef struct DsSndChannel {
    ds_ptr pcm;
    u32 loop_start_words;
    u32 length_words;
    u16 timer;             /* Positive period at the 16.76 MHz sound clock. */
    u8 format;             /* PCM8, PCM16, ADPCM, PSG. */
    u8 repeat;             /* Manual, loop, one-shot. */
    u8 volume;
    u8 volume_shift;       /* Register encoding 0, 1, 2, 3 means /1, /2, /4, /16. */
    u8 pan;
    u32 start_count;       /* Changes on each start, including stop/start in one batch. */
} DsSndChannel;

typedef struct DsSndCapture {
    ds_ptr buffer;
    u16 length_words;
    u8 format;
    u8 repeat;
    u8 input;
    u8 output;
} DsSndCapture;

typedef struct DsSndState {
    DsSndChannel channels[SND_CHANNEL_CNT];
    DsSndCapture captures[DS_SND_CAPTURE_CNT];
    u16 active_channels;
    u16 locked_channels;
    u8 active_captures;
    u8 active_alarms;
    u8 master_volume;
    u8 output_left;
    u8 output_right;
    u8 channel_1_output;
    u8 channel_3_output;
} DsSndState;

/* Inspect on the emulation thread. PCM addresses refer to the DS arena. */
const DsSndState *ds_snd_state(void);
/* Advance ARM7 alarms by OS ticks on the emulation thread. */
void ds_snd_advance(u32 ticks);
/* A backend reports an ended one-shot using the generation it rendered. */
void ds_snd_finish_channel(u32 channel, u32 start_count);
void ds_snd_reset(void);

#ifdef __cplusplus
}
#endif

#endif
