/* Converted from lsw2-cpp (func_02086810) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef s32 BOOL;

typedef struct {
    u8 pad0[0xA];
    u8 flags;} UnkDb14;

typedef struct {
    u8 pad0[0x40];
    u8 fogEnable;
    u8 pad41[3];
    u16 fogSlope;
    u16 fogOffset;} UnkFog;

/* 32-bit words holding one bit per flag id, at self + 0x4518. */
enum {
    FLAG_WORDS = 0x4518,
    DB14_FLAGS = 0xA,
    FOG_ENABLE = 0x40,
    FOG_SLOPE  = 0x44,
    FOG_OFFSET = 0x46
};

static inline int FlagWord(int id) {
    return id >> 5;
}

static inline u8 Db14Flags(ds_ptr p) {
    return DS_FIELD_R(u8, p, DB14_FLAGS);
}

static inline void SetFlag(ds_ptr self, s32 id, s32 value) {
    u32 off = (u32)FLAG_WORDS + (u32)FlagWord(id) * 4u;
    u32 flags = DS_FIELD_R(u32, self, off);
    flags = (flags & ~((u32)1u << (id & 0x1F))) | ((u32)value << (id & 0x1F));
    DS_FIELD_W(u32, self, off, flags);
}

static inline s32 IsFlagSet(ds_ptr self, s32 index, s32 shift) {
    u32 off = (u32)FLAG_WORDS + (u32)index * 4u;
    s32 set = 1;
    if ((DS_FIELD_R(u32, self, off) & ((u32)1u << shift)) == 0) {
        set = 0;
    }
    return set;
}

static inline void StoreFlag(ds_ptr self, s32 id, s32 shift, s32 value) {
    u32 off = (u32)FLAG_WORDS + (u32)FlagWord(id) * 4u;
    u32 flags = DS_FIELD_R(u32, self, off);
    flags &= ~((u32)1u << shift);
    flags |= (u32)value << shift;
    DS_FIELD_W(u32, self, off, flags);
}

static inline void Refresh(ds_ptr self, s32 notify) {
    if (notify != 0) {
        if (DS_GLOBAL(s32, data_027e02a8) & 3) {
            func_02093c9c(DS_ADDR(data_0210930c), 0);
        }
        func_02088b84((ds_ptr)(self + 0x64), game_world_get_level_id(DS_ADDR(data_0210930c)));
        game_state_request_transition(DS_ADDR(data_02102900), 4, 0, 0x12,
                      DS_FIELD_R(u8, self, 0x28D0), 0);
        game_state_request_transition(DS_ADDR(data_02102900), 0x30, 1, 0, 0, 0);
    }
}

static inline void RefreshAll(ds_ptr self, s32 notify) {
    if (notify != 0) {
        u8 i;
        if (DS_GLOBAL(s32, data_027e02a8) & 3) {
            func_02093c9c(DS_ADDR(data_0210930c), 0);
        }
        func_02088b84((ds_ptr)(self + 0x64), game_world_get_level_id(DS_ADDR(data_0210930c)));
        for (i = 0; i < 4; i++) {
            DS_FIELD_W(u16, self, 0x2250u + (u32)i * 0x40u, 0xFAu);
        }
        game_state_request_transition(DS_ADDR(data_02102900), 4, 0, 0x12,
                      DS_FIELD_R(u8, self, 0x28D0), 0);
        game_state_request_transition(DS_ADDR(data_02102900), 0x30, 1, 0, 0, 0);
    }
}

static inline void FogOff(void) {
    DS_FIELD_W(u8, DS_ADDR(data_027e0874), FOG_ENABLE, 0);
    G3X_SetFog(0, 0,
               (s32)DS_FIELD_R(u16, DS_ADDR(data_027e0874), FOG_SLOPE),
               (s32)DS_FIELD_R(u16, DS_ADDR(data_027e0874), FOG_OFFSET));
}

/*
 * Toggles bit `id` in the flag words and returns its new state. Setting any of
 * ids 2, 5, 7, 8, 9 or 14-17 first clears the others in that group (and 6).
 */
s32 func_02086810(ds_ptr self, s32 id, s32 notify) {
    s32 shift = id & 0x1F;
    s32 index = id >> 5;
    s32 state;

    if (IsFlagSet(self, index, shift) ^ 1) {
        state = 1;
    } else {
        state = 0;
    }
    {
        u32 off = (u32)FLAG_WORDS + (u32)index * 4u;
        u32 flags = DS_FIELD_R(u32, self, off);
        flags = (flags & ~((u32)1u << shift)) | ((u32)state << shift);
        DS_FIELD_W(u32, self, off, flags);
    }

    if (state != 0) {
        switch (id) {
            case 2:
            case 5:
            case 7:
            case 8:
            case 9:
            case 14:
            case 15:
            case 16:
            case 17:
                if (Db14Flags(DS_ADDR(data_0210db14)) & 0x20) {
                    ds_ptr db14 = DS_ADDR(data_0210db14);
                    DS_FIELD_W(u8, db14, DB14_FLAGS,
                               (u8)(DS_FIELD_R(u8, db14, DB14_FLAGS) & 0xDFu));
                }
                switch (id) {
                    case 2:
                    case 7:
                    case 8:
                    case 9:
                        switch (id) {
                            case 9:
                                func_020b90e4(0x15, 0xFF);
                                break;
                            case 8:
                                func_020b90e4(0x1B, 0xFF);
                                break;
                            case 7:
                                func_020b90e4(0x1A, 0xFF);
                                break;
                            case 2:
                                func_020b90e4(0x1C, 0xFF);
                                break;
                        }
                        {
                            ds_ptr db14 = DS_ADDR(data_0210db14);
                            DS_FIELD_W(u8, db14, DB14_FLAGS,
                                       (u8)(DS_FIELD_R(u8, db14, DB14_FLAGS) | 0x20u));
                        }
                        break;
                }
                SetFlag(self, 9, 0);
                SetFlag(self, 8, 0);
                SetFlag(self, 7, 0);
                SetFlag(self, 14, 0);
                SetFlag(self, 15, 0);
                SetFlag(self, 16, 0);
                SetFlag(self, 17, 0);
                SetFlag(self, 6, 0);
                SetFlag(self, 5, 0);
                SetFlag(self, 2, 0);
                StoreFlag(self, id, shift, state);
                if (id == 2) {
                    func_020aca00(DS_ADDR(data_027e0874), 0xC);
                }
            case 13:
                RefreshAll(self, notify);
                break;
            case 4:
                if (func_0206af20(DS_FIELD_R(ds_ptr, self, 0x2AD4)) == 0) {
                    func_0206adbc(DS_FIELD_R(ds_ptr, self, 0x2AD4));
                }
                break;
            case 3:
            case 12:
                Refresh(self, notify);
                break;
            case 6:
                if (game_save_is_extra_enabled((s32)self, 2) != 0) {
                    SetFlag(self, 2, 0);
                    RefreshAll(self, notify);
                }
                func_020aca00(DS_ADDR(data_027e0874), 0xB);
                break;
        }
    } else {
        switch (id) {
            case 4:
                if (func_0206af20(DS_FIELD_R(ds_ptr, self, 0x2AD4)) != 0) {
                    func_0206aecc(DS_FIELD_R(ds_ptr, self, 0x2AD4));
                }
                break;
            case 2:
                FogOff();
            case 7:
            case 8:
            case 9:
                {
                    ds_ptr db14 = DS_ADDR(data_0210db14);
                    DS_FIELD_W(u8, db14, DB14_FLAGS,
                               (u8)(DS_FIELD_R(u8, db14, DB14_FLAGS) & 0xDFu));
                }
            case 5:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
                RefreshAll(self, notify);
                break;
            case 3:
            case 12:
                Refresh(self, notify);
                break;
            case 6:
                FogOff();
                break;
        }
    }
    return state;
}
