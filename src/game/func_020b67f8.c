/* Converted from lsw2-cpp (func_020b67f8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Tracker effect dispatch. Record field roles are inferred from their effect behavior. */

typedef struct {
    u8 dirty : 2;
    u8 action : 2;
    u8 rest : 4;
} VoiceFlags;

typedef struct {
    u8 vibrato : 2;
    u8 tremolo : 2;
    u8 pan : 2;
    u8 rest : 2;
} Waveforms;

typedef struct {
    u8 low : 4;
    u8 high : 4;
} Nibbles;

typedef union {
    u8 value;
    struct {
        u8 other : 3;
        u8 release : 1;
        u8 rest : 4;
    } bits;
} VoiceState;

typedef union {
    u8 value;
    struct {
        u8 low : 4;
        u8 tickEffect : 1;
        u8 high : 3;
    } bits;
} TrackFlags;

typedef struct {
    u8 note;
    u8 instrument;
    u8 unk02;
    u8 command;
    u8 param;
    u8 volume;
    u8 channelVolume;
    u8 pan;
    u8 voice;
    u8 loopRow;
    u8 loopCount;
    u8 volumeSlide;
    s32 targetPitch;
    u8 pitchSlide;
    u8 portamento;
    u8 unk12;
    u8 offsetHigh;
    u8 depth;
    u8 rate;
    u8 retrigger;
    u8 unk17;
    u8 channelSlide;
    u8 panSlide;
    u8 extended;
    u8 globalSlide;
    u8 tremor;
    u8 tempo;
    u8 unk1e;
    Nibbles cutMemory;
    u8 retriggerMemory;
    Waveforms waveforms;
    TrackFlags flags;
    u8 unk23;
} Track;

typedef struct {
    u32 pitch;
    u16 unk04;
    u8 volume;
    u8 pan;
    u8 unk08[2];
    u8 track;
    VoiceState state;
    u8 unk0c[4];
    u8 counter;
    VoiceFlags flags;
    u8 unk12[14];
} Voice;

typedef struct {
    u8 unk00[0x14];
    s32 pitch;
    u8 unk18[0xc];
} Sample;

typedef struct {
    u8 unk00[0xc];
    ds_ptr sampleMap;
    ds_ptr pitchMap;
    ds_ptr release;
    u8 unk18[8];
} Instrument;

typedef struct {
    ds_ptr samples;
    ds_ptr instruments;
    ds_ptr orders;
    ds_ptr patterns;
    u8 unk10[0xe];
    u16 row;
    u8 unk20[7];
    u8 initialSpeed;
    u8 order;
    u8 unk29;
    u8 globalVolume;
    u8 unk2b;
    u8 speed;
    u8 flags;
    u8 unk2e[4];
    u8 breakRow;
    u8 breakOrder;
    u8 unk34;
    u8 delay;
    u8 unk36[3];
    u8 playerId;
    u8 unk3a[2];
    Track tracks[32];
    Voice voices[16];
} Player;

typedef struct {
    u8 stop, release, fade;
} Commands;

/* Voice records follow the 32 track records in the player allocation. */
static inline Voice *GetVoice(Player *player, const Track *track) {
    if (track->voice != 0xff) {
        return &player->voices[track->voice];
    }
    return NULL;
}

static inline void SetPan(Track *track, Voice *voice, s16 pan) {
    track->pan = (u8)pan;
    if (voice != NULL) {
        voice->pan = track->pan;
        voice->flags.dirty |= 2u;
    }
}

static inline u8 RememberParam(Track *t, u8 *memory) {
    if (t->param == 0) {
        t->param = *memory;
    } else {
        *memory = t->param;
    }
    return t->param;
}

void func_020b67f8(s32 index) {
    ds_ptr player_va = DS_GLOBAL(ds_ptr, data_0210daf0);
    Player *player   = DS_PTR(Player, player_va);
    ds_ptr t_va      = player_va + 0x3cu + (u32)index * 0x24u;
    Track *t         = &player->tracks[index];
    Voice *v         = GetVoice(player, t);
    if (!(t->flags.value & 8u)) {
        return;
    }
    if (t->command == 4 || t->command == 11 || t->command == 12) {
        if (t->param == 0) {
            t->param = t->volumeSlide;
        } else {
            t->volumeSlide = t->param;
        }
        if (t->param != 0) {
            t->flags.value |= (u8)func_020b8770(t_va + 5u, t->param, 64u);
            if (v != NULL) {
                v->volume = t->volume;
                v->flags.dirty |= 2u;
            }
        }
    }
    switch (t->command) {
        case 1:
            if (t->param != 0) {
                player->speed        = t->param;
                player->initialSpeed = player->speed;
            }
            break;
        case 2:
            player->breakOrder = t->param;
            player->breakRow   = 0;
            player->row        = 0;
            break;
        case 3:
            player->breakRow = t->param;
            player->row      = 0;
            break;
        case 5:
            if (t->param == 0) {
                t->param = t->pitchSlide;
            } else {
                t->pitchSlide = t->param;
            }
            if ((t->param >> 4) == 15) {
                if (v != NULL) {
                    v->pitch = (u32)func_020b8b1c((s32)v->pitch, -4 * (t->param & 15));
                    if (v->pitch < 32u) {
                        func_020b7f90(t->voice, 0u);
                    }
                    v->flags.dirty |= 1u;
                }
            } else if ((t->param >> 4) == 14) {
                if (v != NULL) {
                    v->pitch = (u32)func_020b8b1c((s32)v->pitch, -(t->param & 15));
                    if (v->pitch < 32u) {
                        func_020b7f90(t->voice, 0u);
                    }
                    v->flags.dirty |= 1u;
                }
            } else {
                t->flags.value |= 16u;
            }
            break;
        case 6:
            if (t->param == 0) {
                t->param = t->pitchSlide;
            } else {
                t->pitchSlide = t->param;
            }
            if ((t->param >> 4) == 15) {
                if (v != NULL) {
                    v->pitch = (u32)func_020b8b1c((s32)v->pitch, (t->param & 15) << 2);
                    if (v->pitch > 0x3fff800u) {
                        func_020b7f90(t->voice, 0u);
                    }
                    v->flags.dirty |= 1u;
                }
            } else if ((t->param >> 4) == 14) {
                if (v != NULL) {
                    v->pitch = (u32)func_020b8b1c((s32)v->pitch, t->param & 15);
                    if (v->pitch > 0x3fff800u) {
                        func_020b7f90(t->voice, 0u);
                    }
                    v->flags.dirty |= 1u;
                }
            } else {
                t->flags.value |= 16u;
            }
            break;
        case 7:
            t->flags.value |= 16u;
            if (t->param == 0) {
                t->param = t->portamento;
            } else {
                t->portamento = t->param;
            }
            /* fall through */
        case 12: {
            u8 instrument = t->instrument;
            u8 note;
            const Instrument *ins;
            s32 a, b;
            if (instrument == 0) {
                return;
            }
            note = t->note;
            if (note >= 120) {
                return;
            }
            ins = &DS_PTR(const Instrument, player->instruments)[instrument];
            a   = DS_PTR(const Sample, player->samples)[DS_PTR(const u8, ins->pitchMap)[note]].pitch;
            b   = DS_PTR(const s32, DS_PTR(const ds_ptr, DS_ADDR(data_0210098c))[2])[DS_PTR(const u8, ins->sampleMap)[note]];
            t->targetPitch = ((a / 64) * (b / 64)) / 16;
            break;
        }
        case 8:
            t->flags.value |= 16u;
            if (t->param & 15u) {
                t->rate = (u8)((t->param & 15u) << 2);
            }
            if (!(t->param & 0xf0u)) {
                return;
            }
            t->depth = (u8)((t->param >> 4) << 2);
            break;
        case 9:
            t->flags.value |= 16u;
            if (v != NULL) {
                v->counter = 0;
            }
            break;
        case 10:
            t->flags.value |= 16u;
            if (t->param == 0) {
                t->param = t->tremor;
            } else {
                t->tremor = t->param;
            }
            if (v != NULL) {
                if (player->flags & 16u) {
                    v->counter = 0;
                } else {
                    v->counter = 2;
                }
            }
            break;
        case 11:
            t->flags.value |= 16u;
            break;
        case 13:
            t->channelVolume = (t->param > 64) ? 64 : t->param;
            if (v != NULL) {
                v->flags.dirty |= 2u;
            }
            break;
        case 14:
            if (t->param == 0) {
                t->param = t->channelSlide;
            } else {
                t->channelSlide = t->param;
            }
            if (t->param != 0) {
                t->flags.value |= (u8)func_020b8770(t_va + 6u, t->param, 64u);
                if (v != NULL) {
                    v->flags.dirty |= 2u;
                }
            }
            break;
        case 16:
            if (t->param == 0) {
                t->param = t->panSlide;
            } else {
                t->panSlide = t->param;
            }
            if (t->param != 0) {
                t->flags.value |= (u8)func_020b8770(t_va + 7u, t->param, 64u);
                if (v != NULL) {
                    v->pan = t->pan;
                    v->flags.dirty |= 2u;
                }
            }
            break;
        case 17:
            t->flags.value = 16u;
            if (t->param == 0) {
                t->param = t->retriggerMemory;
            } else {
                t->retriggerMemory = t->param;
            }
            if (t->param != 0 && v != NULL) {
                v->counter = t->param & 15u;
            }
            break;
        case 18:
            t->flags.value = 16u;
            if (t->param & 15u) {
                t->retrigger = (u8)((t->retrigger & 0xf0u) | (t->param & 15u));
            }
            if (t->param & 0xf0u) {
                t->retrigger = (u8)((t->retrigger & 15u) | (t->param & 0xf0u));
            }
            break;
        case 19:
            if (t->param == 0) {
                t->param = t->extended;
            } else {
                t->extended = t->param;
            }
            switch (t->param >> 4) {
                case 3:
                    if ((t->param & 15u) < 4u) {
                        t->waveforms.vibrato = (u8)(t->param & 15u);
                    }
                    break;
                case 4:
                    if ((t->param & 15u) < 4u) {
                        t->waveforms.tremolo = (u8)(t->param & 15u);
                    }
                    break;
                case 5:
                    if ((t->param & 15u) < 4u) {
                        t->waveforms.pan = (u8)(t->param & 15u);
                    }
                    break;
                case 6:
                    player->delay = t->param & 15u;
                    break;
                case 7:
                    switch (t->param & 15u) {
                        case 0:
                        case 1:
                        case 2: {
                            Commands commands;
                            s32 i;
                            commands = *DS_PTR(const Commands, DS_ADDR(data_020f79c4));
                            for (i = 15; i >= 0; i--) {
                                if (player->voices[i].track == index) {
                                    /* The original indexes this local table with the full parameter byte. */
                                    func_020b7f90((u8)i, ((const u8 *)&commands)[t->param]);
                                }
                            }
                            break;
                        }
                        case 3:
                        case 4:
                        case 5:
                        case 6:
                            if (v != NULL) {
                                v->flags.action = (u8)((t->param & 15u) - 3u);
                            }
                            break;
                        case 7:
                            if (v == NULL) {
                                return;
                            }
                            v->state.value &= (u8)~8u;
                            break;
                        case 8:
                            if (v == NULL) {
                                return;
                            }
                            if (DS_PTR(const Instrument, player->instruments)[t->instrument].release == 0u) {
                                return;
                            }
                            v->state.bits.release = 1u;
                            break;
                    }
                    break;
                case 8:
                    /* Four integer pan units per nibble step, evaluated in 16.16 fixed point. */
                    SetPan(t, v, (s16)(((t->param & 15) * 0x40000) >> 16));
                    break;
                case 10:
                    t->offsetHigh = t->param & 15u;
                    break;
                case 11:
                    if ((t->param & 15u) == 0u) {
                        u8 ord        = DS_PTR(const u8, player->orders)[player->order];
                        ds_ptr pat_va = DS_PTR(const ds_ptr, player->patterns)[ord];
                        t->loopRow    = (u8)(*DS_PTR(const u8, pat_va) - player->row);
                    } else if (t->loopCount == 0) {
                        t->loopCount = (u8)((t->param & 15u) + 1u);
                    } else if (--t->loopCount == 0) {
                        player->breakRow   = t->loopRow;
                        player->breakOrder = player->order;
                        player->row        = 0;
                    }
                    break;
                case 12:
                    if (v == NULL) {
                        return;
                    }
                    v->counter = t->param & 15u;
                    if (v->counter == 0) {
                        t->param |= t->cutMemory.low;
                        v->counter = t->cutMemory.low;
                    } else {
                        t->cutMemory.low = (u8)(v->counter & 15u);
                    }
                    t->flags.bits.tickEffect = 1u;
                    break;
            }
            break;
        case 20: {
            u32 param = RememberParam(t, &t->tempo);
            if (param < 32u) {
                t->flags.value |= 16u;
                break;
            }
            func_020b4520(player->playerId, param);
        } break;
        case 21:
            t->flags.value |= 16u;
            if (t->param & 15u) {
                t->rate = (u8)((t->param & 15u) << 2);
            }
            if (t->param & 0xf0u) {
                t->depth = (u8)(t->param >> 4);
            }
            break;
        case 23:
            if (t->param == 0) {
                t->param = t->globalSlide;
            } else {
                t->globalSlide = t->param;
            }
            t->flags.value |= (u8)func_020b8770(player_va + 0x2au, t->param, 128u);
            func_020b861c(2);
            break;
        case 24:
            t->pan = (u8)(((u32)t->param * 0x10101u) >> 18);
            if (v != NULL) {
                v->pan = t->pan;
                v->flags.dirty |= 2u;
            }
            break;
        case 26:
            t->flags.value |= 16u;
            func_020b5ba8(4, t->param, 1);
            break;
    }
}
