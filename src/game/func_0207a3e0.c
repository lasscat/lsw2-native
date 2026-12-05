/* Converted from lsw2-cpp (func_0207a3e0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Step list positions back by one, wrapping below 0 to the last index.
 *
 * The object keeps seven signed byte positions for each of four modes
 * (0x130, 0x137, 0x13e, 0x145).  o->mode (0xd0) picks which set is moved.
 * Modes 0-2 move all seven positions; mode 3 moves only the position chosen
 * by o->sel (0xd2).  When a position goes below 0 it wraps to the mode's
 * last index, read from the u16 table at DS_ADDR(data_020ee2a0) + 0xe.  In mode 1 a
 * position also keeps moving back while the 20-byte record it points at in
 * DS_ADDR(data_020eedac) has kind 6 (the "skip this entry" kind, see func_02076cb0).
 * func_0207a230 is the forward-step twin (wraps past the last index to 0).
 */
enum {
    NUM_POSITIONS           = 7,
    LAST_INDEX_TABLE_OFFSET = 0xe,
    RECORD_SIZE             = 0x14,
    RECORD_KIND_SKIP        = 6,
};

typedef struct Obj {
    u8 pad0[0xd0];
    u8 mode;
    u8 pad1;
    s8 sel;
    u8 pad2[0x130 - 0xd3];
    s8 pos_mode0[NUM_POSITIONS];
    s8 pos_mode1[NUM_POSITIONS];
    s8 pos_mode2[NUM_POSITIONS];
    s8 pos_mode3[NUM_POSITIONS];} Obj;

static inline u16 last_index(u8 mode) {
    return ((const u16 *) ((const u8 *) DS_ADDR(data_020ee2a0) + LAST_INDEX_TABLE_OFFSET))[mode];
}

void func_0207a3e0(ds_ptr o_va) {
    Obj *o = (o_va != 0u) ? DS_PTR(Obj, o_va) : NULL;
    s32 i;
    s32 j;

    switch (o->mode) {
        case 0:
            for (i = 0; i < NUM_POSITIONS; i++) {
                o->pos_mode0[i] = o->pos_mode0[i] - 1;
                if (o->pos_mode0[i] < 0) {
                    o->pos_mode0[i] = last_index(o->mode);
                }
            }
            break;
        case 1:
            for (j = 0; j < NUM_POSITIONS; j++) {
                o->pos_mode1[j] = o->pos_mode1[j] - 1;
                if (o->pos_mode1[j] < 0) {
                    o->pos_mode1[j] = last_index(o->mode);
                }
                while (DS_FIELD_R(u8, DS_ADDR(data_020eedac),
                                  (u32) o->pos_mode1[j] * RECORD_SIZE) == RECORD_KIND_SKIP) {
                    o->pos_mode1[j]--;
                    if (o->pos_mode1[j] < 0) {
                        o->pos_mode1[j] = last_index(o->mode);
                    }
                }
            }
            break;
        case 2:
            for (i = 0; i < NUM_POSITIONS; i++) {
                o->pos_mode2[i] = o->pos_mode2[i] - 1;
                if (o->pos_mode2[i] < 0) {
                    o->pos_mode2[i] = last_index(o->mode);
                }
            }
            break;
        case 3:
            o->pos_mode3[o->sel] = o->pos_mode3[o->sel] - 1;
            if (o->pos_mode3[o->sel] < 0) {
                o->pos_mode3[o->sel] = last_index(o->mode);
            }
            break;
    }
}
