/* Native PCM/IMA ADPCM playback, adapted from lsw2port runtime/nitro-pc/snd.c.
 * See LICENSE.nitro-pc. Guest state is only accessed on the emulation thread. */
#include "platform.h"
#include "ds_mem.h"
#include "ds_snd.h"

enum { SOUND_CLOCK = DS_ARM_CLOCK / 2, AUDIO_BUFFER_FRAMES = 1024 };

static const s16 ima_step[] = {
    7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28,
    31, 34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97, 107,
    118, 130, 143, 157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449,
    494, 544, 598, 658, 724, 796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878,
    2066, 2272, 2499, 2749, 3024, 3327, 3660, 4026, 4428, 4871, 5358, 5894, 6484, 7132,
    7845, 8630, 9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385,
    24623, 27086, 29794, 32767
};
static const s8 ima_index[] = {-1, -1, -1, -1, 2, 4, 6, 8};

typedef struct Voice {
    const u8 *data;
    u32 generation;
    u32 cursor, loop, end;
    u64 phase;
    int index, loop_index;
    int sample, loop_sample;
    bool initialized, ended;
} Voice;

static Voice voices[SND_CHANNEL_CNT];
static s16 buffer[AUDIO_BUFFER_FRAMES * 2];
static u32 buffered, clock_phase;

static int clamp(int n, int lo, int hi) {
    return n < lo ? lo : n > hi ? hi : n;
}

static void start_voice(Voice *voice, const DsSndChannel *channel) {
    *voice = (Voice){.generation = channel->start_count, .initialized = true};
    u32 start = channel->pcm;
    u32 bytes = (channel->loop_start_words + channel->length_words) * 4u;
    /* ARM7 PCM comes from main RAM. Validate the range before looking up its host pointer. */
    if (channel->format >= 3 || !bytes || start < DS_MAIN_RAM_BASE ||
        start >= DS_DTCM_BASE ||
        bytes > DS_MAIN_RAM_SIZE - ((start - DS_MAIN_RAM_BASE) % DS_MAIN_RAM_SIZE) ||
        bytes > DS_DTCM_BASE - start) {
        voice->ended = true;
        return;
    }
    voice->data = DS_PTR(const u8, start);
    voice->loop = channel->loop_start_words * 4u;
    voice->end = bytes;
    if (channel->format == 2) {
        voice->loop *= 2;
        voice->end *= 2;
        voice->cursor = 8;
        if (voice->loop < voice->cursor) voice->loop = voice->cursor;
        voice->sample = (s16)read_le16(voice->data);
        voice->index = clamp(voice->data[2] & 127, 0, 88);
    }
}

static void decode_adpcm(Voice *voice) {
    if (voice->cursor == voice->loop) {
        voice->loop_sample = voice->sample;
        voice->loop_index = voice->index;
    }
    u32 nibble = (voice->data[voice->cursor / 2] >> (4 * (voice->cursor & 1))) & 15;
    voice->cursor++;
    int step = ima_step[voice->index];
    int diff = (step >> 3) + (nibble & 1 ? step >> 2 : 0)
             + (nibble & 2 ? step >> 1 : 0) + (nibble & 4 ? step : 0);
    voice->sample = clamp(voice->sample + (nibble & 8 ? -diff : diff), -32768, 32767);
    voice->index = clamp(voice->index + ima_index[nibble & 7], 0, 88);
}

static void advance_voice(Voice *voice, const DsSndChannel *channel) {
    u32 width = channel->format == 1 ? 2 : 1;
    if (channel->format != 2) voice->cursor += width;
    if (voice->cursor >= voice->end) {
        if (channel->repeat != 1 || voice->loop >= voice->end) {
            voice->ended = true;
            return;
        }
        voice->cursor = voice->loop;
        if (channel->format == 2) {
            voice->sample = voice->loop_sample;
            voice->index = voice->loop_index;
        }
    }
    if (channel->format == 2) decode_adpcm(voice);
}

static void mix_sample(void) {
    static const int divider[] = {1, 2, 4, 16};
    const DsSndState *sound = ds_snd_state();
    int mix[2] = {0, 0};
    int direct[2] = {0, 0};
    for (u32 i = 0; i < SND_CHANNEL_CNT; i++) {
        if (!(sound->active_channels & (1u << i))) continue;
        const DsSndChannel *channel = &sound->channels[i];
        Voice *voice = &voices[i];
        if (!voice->initialized || voice->generation != channel->start_count) {
            start_voice(voice, channel);
        }
        if (!voice->ended) {
            int sample = voice->sample;
            if (channel->format == 0) sample = (s8)voice->data[voice->cursor] * 256;
            if (channel->format == 1) sample = (s16)read_le16(voice->data + voice->cursor);
            int scaled = sample * channel->volume / (127 * divider[channel->volume_shift]);
            if (i == 1) direct[0] = scaled;
            if (i == 3) direct[1] = scaled;
            if ((i != 1 || !sound->channel_1_output) && (i != 3 || !sound->channel_3_output)) {
                mix[0] += scaled * (127 - channel->pan) / 127;
                mix[1] += scaled * channel->pan / 127;
            }
            u32 period = channel->timer ? channel->timer : 65536u;
            u64 threshold = (u64)period * DS_AUDIO_RATE;
            voice->phase += SOUND_CLOCK;
            while (voice->phase >= threshold && !voice->ended) {
                voice->phase -= threshold;
                advance_voice(voice, channel);
            }
        }
        if (voice->ended && channel->repeat == 2) {
            ds_snd_finish_channel(i, voice->generation);
        }
    }
    u8 selectors[] = {sound->output_left, sound->output_right};
    for (int side = 0; side < 2; side++) {
        int sample = mix[side];
        if (selectors[side] != 0) {
            sample = 0;
            if (selectors[side] & 1) sample += direct[0];
            if (selectors[side] & 2) sample += direct[1];
        }
        buffer[buffered * 2 + side] = (s16)clamp(sample * sound->master_volume / 127,
                                                 -32768, 32767);
    }
    if (++buffered == AUDIO_BUFFER_FRAMES) ds_audio_flush();
}

void ds_audio_advance(u32 cycles) {
    clock_phase += cycles * DS_AUDIO_RATE;
    while (clock_phase >= DS_ARM_CLOCK) {
        clock_phase -= DS_ARM_CLOCK;
        mix_sample();
    }
}

void ds_audio_flush(void) {
    if (buffered != 0) {
        platform_audio_queue(buffer, buffered);
        buffered = 0;
    }
}
