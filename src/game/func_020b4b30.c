/* Converted from lsw2-cpp (func_020b4b30) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Load tracker instruments, key maps and shared envelopes from the current stream. */
typedef struct {
    ds_ptr ticks;
    ds_ptr values;
    u8 flags;
    u8 pointCount;
    u8 loopStart;
    u8 loopEnd;
    u8 sustainStart;
    u8 sustainEnd;
    u8 unknown0e[2];} Envelope;
typedef struct {
    u8 volume;
    u8 pan;
    u8 flags;
    u8 ownedData;
    u16 fadeout;
    s8 pitch;
    u8 vibratoType;
    u8 vibratoSweep;
    u8 vibratoDepth;
    u8 vibratoRate;
    u8 unknown0b;
    ds_ptr sampleMap;
    ds_ptr pitchMap;
    ds_ptr envelopes[3];} Instrument;
typedef struct {
    ds_ptr samples;
    ds_ptr instruments;
    u8 unknown08[0x27];
    u8 instrumentCount;} Player;
typedef struct {
    ds_ptr player;
    u32 unknown04;
    ds_ptr arena;
    u8 unknown0c[0xc];
    u32 used;
    u32 capacity;} LoaderState;
typedef struct {
    u8 unknown00[0x20];
    u32 envelopeTicks;
    u32 envelopeValues;
    u32 unknown28;
    u32 instruments;
    u8 unknown30[0xc];
    u32 envelopes;
    u32 sampleMaps;
    u32 pitchMaps;} FileTables;
typedef struct {
    u8 volume;
    u8 pan;
    u8 flags;
    u8 unknown03;
    u16 fadeout;
    s8 pitch;
    u8 vibratoType;
    u8 vibratoSweep;
    u8 vibratoDepth;
    u8 vibratoRate;
    u8 unknown0b;
    u16 sampleMap;
    u16 pitchMap;
    u16 envelopes[3];} InstrumentHeader;
typedef struct {
    u8 flags;
    u8 pointCount;
    u8 loopStart;
    u8 loopEnd;
    u8 sustainStart;
    u8 sustainEnd;
    u16 ticks;
    u16 values;} EnvelopeHeader;

/* The original loader records span several separately named BSS fragments.
 * Keep the owning symbols' declarations and view their observed field layouts. */

static inline s32 cardChanged(void) {
    if ((DS_GLOBAL(u32, data_027e02a8) & 0x800u) != 0u) {
        u32 id;
        MIi_LockCard();
        id = CARDi_ReadRomID();
        MIi_UnlockCard();
        if (id != DS_GLOBAL(u32, data_02101d7c)) {
            return 1;
        }
    }
    return 0;
}
static inline void allocationFailure(void) {
    if (cardChanged()) {
        game_error_show_message(0);
        for (;;) {
        }
    }
}

void game_audio_load_instruments(s32 heap) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr instrumentIndicesVa = ds_stack_alloc((u32)sizeof(u16) * 100u);
    ds_ptr instrumentHeaderVa = ds_stack_alloc((u32)sizeof(InstrumentHeader));
    ds_ptr envelopeHeaderVa = ds_stack_alloc((u32)sizeof(EnvelopeHeader));
    ds_ptr offsetVa = ds_stack_alloc((u32)sizeof(u32));

    u16 *instrumentIndices = DS_PTR(u16, instrumentIndicesVa);
    u16 sampleMapIndices[100];
    u16 pitchMapIndices[100];
    u16 envelopeIndices[100][3];
    InstrumentHeader *instrumentHeader = DS_PTR(InstrumentHeader, instrumentHeaderVa);
    EnvelopeHeader *envelopeHeader = DS_PTR(EnvelopeHeader, envelopeHeaderVa);

    u32 offset;
    u32 savedPosition;
    s32 i, k, slot;
    ds_ptr instrumentVa;
    s32 envelopeSlot;
    ds_ptr envelopeVa;

    LoaderState *loader = DS_PTR(LoaderState, DS_ADDR(data_0210daf0));
    Player *player = DS_PTR(Player, loader->player);
    FileTables *tables = DS_PTR(FileTables, DS_ADDR(data_0210dbd0));

    game_audio_read_archive((s32)instrumentIndicesVa, (s32)player->instrumentCount * 2);
    savedPosition = (u32)func_020ba7c8();
    for (i = 0; i < 100; i++) {
        sampleMapIndices[i] = 0xffff;
        pitchMapIndices[i]  = 0xffff;
        for (k = 0; k < 3; k++) {
            envelopeIndices[i][k] = 0xffff;
        }
    }
    if (heap) {
        player->instruments = game_heap_alloc(
            ((u32)player->instrumentCount + 1u) * (u32)sizeof(Instrument), 3u, 4);
        if (player->instruments == 0u) {
            allocationFailure();
        }
    } else {
        player->instruments = (u32)loader->arena + (u32)loader->used;
        loader->used += (((u32)player->instrumentCount + 1u) * (u32)sizeof(Instrument) + 3u) & ~3u;
        if (loader->used >= loader->capacity) {
            allocationFailure();
        }
    }
    func_0205e624(player->instruments, 0u,
                  ((u32)player->instrumentCount + 1u) * (u32)sizeof(Instrument));
    for (i = 1; i < (s32)player->instrumentCount + 1; i++) {
        offset = (u32)tables->instruments + (u32)instrumentIndices[i - 1] * 0x18u;
        func_020ba778((s32)offset, 0);
        game_audio_read_archive((s32)instrumentHeaderVa, (s32)sizeof(InstrumentHeader));
        instrumentVa = (u32)player->instruments + (u32)i * (u32)sizeof(Instrument);
        {
            Instrument *instrument = DS_PTR(Instrument, instrumentVa);
            instrument->volume       = instrumentHeader->volume;
            instrument->pan          = instrumentHeader->pan;
            instrument->flags        = instrumentHeader->flags;
            instrument->fadeout      = instrumentHeader->fadeout;
            instrument->pitch        = instrumentHeader->pitch;
            instrument->vibratoType  = instrumentHeader->vibratoType;
            instrument->vibratoSweep = instrumentHeader->vibratoSweep;
            instrument->vibratoDepth = instrumentHeader->vibratoDepth;
            instrument->vibratoRate  = instrumentHeader->vibratoRate;
            instrument->unknown0b    = instrumentHeader->unknown0b;
            sampleMapIndices[i]      = instrumentHeader->sampleMap;
            pitchMapIndices[i]       = instrumentHeader->pitchMap;
            for (k = 0; k < 3; k++) {
                envelopeIndices[i][k] = instrumentHeader->envelopes[k];
            }

            instrument->sampleMap = 0u;
            for (k = i - 1; k >= 1; k--) {
                if (sampleMapIndices[i] == sampleMapIndices[k]) {
                    instrument->sampleMap = DS_PTR(Instrument,
                        (u32)player->instruments + (u32)k * (u32)sizeof(Instrument))->sampleMap;
                    break;
                }
            }
            if (instrument->sampleMap == 0u) {
                instrument->ownedData |= 1;
                if (heap) {
                    instrument->sampleMap = game_heap_alloc(120u, 3u, 4);
                    if (instrument->sampleMap == 0u) {
                        allocationFailure();
                    }
                } else {
                    instrument->sampleMap = (u32)loader->arena + (u32)loader->used;
                    loader->used += 120u;
                    if (loader->used >= loader->capacity) {
                        allocationFailure();
                    }
                }
                offset = (u32)tables->sampleMaps + (u32)sampleMapIndices[i] * 120u;
                func_020ba778((s32)offset, 0);
                instrument->sampleMap = (ds_ptr)game_audio_read_archive((s32)instrument->sampleMap, 120);
            }

            instrument->pitchMap = 0u;
            for (k = i - 1; k >= 1; k--) {
                if (pitchMapIndices[i] == pitchMapIndices[k]) {
                    instrument->pitchMap = DS_PTR(Instrument,
                        (u32)player->instruments + (u32)k * (u32)sizeof(Instrument))->pitchMap;
                    break;
                }
            }
            if (instrument->pitchMap == 0u) {
                instrument->ownedData |= 2;
                if (heap) {
                    instrument->pitchMap = game_heap_alloc(120u, 3u, 4);
                    if (instrument->pitchMap == 0u) {
                        allocationFailure();
                    }
                } else {
                    instrument->pitchMap = (u32)loader->arena + (u32)loader->used;
                    loader->used += 120u;
                    if (loader->used >= loader->capacity) {
                        allocationFailure();
                    }
                }
                offset = (u32)tables->pitchMaps + (u32)pitchMapIndices[i] * 120u;
                func_020ba778((s32)offset, 0);
                instrument->pitchMap = (ds_ptr)game_audio_read_archive((s32)instrument->pitchMap, 120);
            }

            for (envelopeSlot = 2; envelopeSlot >= 0; envelopeSlot--) {
                instrument->envelopes[envelopeSlot] = 0u;
                if (envelopeIndices[i][envelopeSlot] != 0xffff) {
                    for (k = i - 1; k >= 1; k--) {
                        for (slot = 2; slot >= 0; slot--) {
                            if (envelopeIndices[i][envelopeSlot] == envelopeIndices[k][slot]) {
                                instrument->envelopes[envelopeSlot] =
                                    DS_PTR(Instrument, (u32)player->instruments +
                                        (u32)k * (u32)sizeof(Instrument))->envelopes[slot];
                                slot = 0;
                                k = 0;
                            }
                        }
                    }
                    if (instrument->envelopes[envelopeSlot] == 0u) {
                        instrument->ownedData |= (u8)(4 << envelopeSlot);
                        offset = (u32)tables->envelopes +
                                 (u32)envelopeIndices[i][envelopeSlot] * 12u;
                        func_020ba778((s32)offset, 0);
                        game_audio_read_archive((s32)envelopeHeaderVa, (s32)sizeof(EnvelopeHeader));
                        if (heap) {
                            instrument->envelopes[envelopeSlot] = game_heap_alloc(
                                16u + ((u32)envelopeHeader->pointCount + 1u) * 3u, 3u, 4);
                            if (instrument->envelopes[envelopeSlot] == 0u) {
                                allocationFailure();
                            }
                        } else {
                            instrument->envelopes[envelopeSlot] = (u32)loader->arena + (u32)loader->used;
                            loader->used += (16u + ((u32)envelopeHeader->pointCount + 1u) * 3u + 3u) & ~3u;
                            if (loader->used >= loader->capacity) {
                                allocationFailure();
                            }
                        }
                        envelopeVa = instrument->envelopes[envelopeSlot];
                        {
                            Envelope *envelope = DS_PTR(Envelope, envelopeVa);
                            u16 *ticks;
                            s8 *values;
                            envelope->flags        = envelopeHeader->flags;
                            envelope->pointCount   = envelopeHeader->pointCount;
                            envelope->loopStart    = envelopeHeader->loopStart;
                            envelope->loopEnd      = envelopeHeader->loopEnd;
                            envelope->sustainStart = envelopeHeader->sustainStart;
                            envelope->sustainEnd   = envelopeHeader->sustainEnd;
                            envelope->ticks        = (u32)(envelopeVa + (u32)sizeof(Envelope));
                            envelope->values       = (u32)envelope->ticks +
                                                     ((u32)envelope->pointCount + 1u) * 2u;
                            ticks  = DS_PTR(u16, envelope->ticks);
                            values = DS_PTR(s8, envelope->values);
                            func_020ba778((s32)((u32)tables->envelopeTicks +
                                                 (u32)envelopeHeader->ticks * 4u), 0);
                            game_audio_read_archive((s32)offsetVa, 4);
                            offset = DS_FIELD_R(u32, offsetVa, 0);
                            func_020ba778((s32)offset, 0);
                            game_audio_read_archive((s32)envelope->ticks, (s32)envelope->pointCount * 2);
                            ticks[envelope->pointCount] = ticks[envelope->pointCount - 1] + 1;
                            func_020ba778((s32)((u32)tables->envelopeValues +
                                                 (u32)envelopeHeader->values * 4u), 0);
                            game_audio_read_archive((s32)offsetVa, 4);
                            offset = DS_FIELD_R(u32, offsetVa, 0);
                            func_020ba778((s32)offset, 0);
                            game_audio_read_archive((s32)envelope->values, (s32)envelope->pointCount);
                            values[envelope->pointCount] = values[envelope->pointCount - 1];
                        }
                    }
                }
            }
        }
    }
    func_020ba778((s32)savedPosition, 0);
    ds_stack_restore(mark);
}
