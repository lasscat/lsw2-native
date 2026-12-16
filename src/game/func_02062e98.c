/* Converted from lsw2-cpp (func_02062e98) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u32 sig;
    u8 pad[8];
} Entry;

typedef struct {
    u8 pad[8];
    u8 language : 7;
    u8 loaded : 1;
    u8 pad0[0x20 - 9];
    s32 buf;
    Entry ent[3];
    u8 a[3];
    u8 b[3];
    u8 c;
} Block;

enum {
    SLOT_COUNT            = 3,
    BUF_SIZE              = 0xA0,
    BUF_ALIGN             = 4,
    CHECK_FAILED          = 1,
    CHECK_NEEDS_SLOT_INIT = 4
};

/* Boot-time save data setup: allocates the shared buffer, initialises the three slot records,
 * then runs the save checks and ends in func_02062fbc (shutdown path) if any of them fail. */
void game_save_init(void) {
    u32 i;
    s32 r;
    u32 flags;

    DS_GLOBAL(Block, data_02104364).buf = (s32) func_0205e4f8(BUF_SIZE, 3, BUF_ALIGN);
    DS_GLOBAL(Block, data_02104364).c   = 3;
    for (i = 0; i < SLOT_COUNT; i++) {
        game_save_init_slot_record((s32) DS_ADDR(data_02104d90), DS_ADDR(data_02104388) + i * 0xCu);
        DS_GLOBAL(Block, data_02104364).ent[i].sig = 0xFDDB597Du;
        DS_GLOBAL(Block, data_02104364).a[i]       = 0;
        DS_GLOBAL(Block, data_02104364).b[i]       = 0;
    }
    if (game_save_probe_backup() == 0) {
        func_02062fbc(1);
    }
    flags = (u32) func_02063588();
    if (flags == CHECK_FAILED) {
        func_02062fbc(1);
    } else if (flags & CHECK_NEEDS_SLOT_INIT) {
        if (func_0206353c() != 0) {
            for (i = 0; i < SLOT_COUNT; i++) {
                r = game_save_reset_slot((s32) i);
                if (r != 0) {
                    break;
                }
            }
        } else {
            r = 2;
        }
        if (r != 0) {
            func_02062fbc(1);
        }
    }
    func_02066634(DS_GLOBAL(Block, data_02104364).language);
    r = game_save_validate_slots();
    if (r == 1) {
        func_02062fbc(r);
    }
}
