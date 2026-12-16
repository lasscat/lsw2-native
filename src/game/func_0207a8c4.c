/* Converted from lsw2-cpp (func_0207a8c4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Obj {
    u8 pad0[0xD0];
    u8 mode;
    u8 padD1[2];
    s8 count;
    u8 dir;
    u8 padD5[0xE4 - 0xD5];
    ds_ptr btnA;
    ds_ptr btnB;
    u8 padEC[0xF4 - 0xEC];
    ds_ptr sprites[7];
    ds_ptr sprites2[7];} Obj;

typedef struct Ent {
    u8 pad0[0x4E];
    s16 x;
    s16 y;
    u8 pad52[0xA2 - 0x52];
    s16 x2;
    s16 y2;} Ent;

enum {
    SLIDE_STEPS_MAX    = 13, /* offset = (13 - remaining steps) * 4 pixels */
    SLIDE_STEP_PIXELS  = 4,
    SPRITE_COUNT       = 7,
    POS_ENTRY_SIZE     = 12, /* bytes per entry of the position table */
    MODE_TWO_POSITIONS = 1
};

/* Advances one step of a slide animation (returns 0 when idle, 1 otherwise); moves the 7 sprites
 * by a per-step pixel offset, and when the last step is done calls func_02077414 and hides both
 * buttons. Field names guessed from callers. */
s32 func_0207a8c4(ds_ptr this_va) {
    Obj *this = (this_va != 0u) ? DS_PTR(Obj, this_va) : NULL;
    s32 off;
    u32 i;
    Ent *e;

    if (this->count > 0) {
        off = (SLIDE_STEPS_MAX - this->count) * SLIDE_STEP_PIXELS;
        if (this->dir == 0) {
            off = -off;
            game_sprite_set_frame(this->btnB, 1);
        } else {
            game_sprite_set_frame(this->btnA, 1);
        }
        this->count--;
        e = DS_PTR(Ent, DS_ADDR(data_020ee580));
        for (i = 0; i < SPRITE_COUNT; i++, e = (Ent *) ((u8 *) e + POS_ENTRY_SIZE)) {
            if (this->mode == MODE_TWO_POSITIONS) {
                func_0201c1e4(this->sprites[i], off + e->x, e->y);
                func_0201c1e4(this->sprites2[i], off + e->x2, e->y2);
            } else {
                func_0201c1e4(this->sprites[i], off + e->x2, e->y2);
            }
        }
        if (this->count == 0) {
            func_02077414(this_va);
            game_sprite_set_frame(this->btnA, 0);
            game_sprite_set_frame(this->btnB, 0);
        }
        return 1;
    }
    return 0;
}
