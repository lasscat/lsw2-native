/* Converted from lsw2-cpp (func_0201f318) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Declaration-only partial interface; action is slot 0x24, unknown54 is slot 0x54.
/* Lowered decl-only C++ vtable class Entity1F318 to DS_VCALL */
typedef struct {
    s32 v;} UnkVal;
typedef struct {
    u16 flag_a : 1;
    u16 flag_b : 1;} UnkFlags;
typedef struct {
    u8 pad[0x4c];
    ds_ptr entities[1];} EntityList;
// fixed-point position: func_0200b10c and func_0201ed28 read it (or 0 when the
// pointer is null) and compare its integer part with a u16 count.
typedef struct PositionState {
    s32 position;} PositionState;
// Address of the position word, or null when no state object is attached.
static inline s32 *positionOf(PositionState *state) {
    return state ? &state->position : 0;
}
enum {
    PROXIMITY_RADIUS          = 0x19000,
    HORIZONTAL_DISTANCE_LIMIT = 0x32000,
    SEPARATION_RESET_VALUE    = 0x190,
    PROXIMITY_ACTION          = 0x57,
    COUNTDOWN_ACTION          = 0x56,
};

/* Advance this callback's entity state machine. States 1 and 2 test the global
 * entity list for proximity and horizontal separation, respectively. State 4
 * waits for a signed countdown, then dispatches an action, rewinds the +0x148
 * position to zero, clears flag bit 0 at +0x14e and updates the linked object. The state/flag meanings and distance units are
 * not established. Every path forwards the saved by-value argument to the common update.
 */
void func_0201f318(ds_ptr self, s32 forwardedArg, ...) {
    s32 horizontalDistance;
    UnkVal radius;
    switch (DS_FIELD_R(u8, self, 0x1bc)) {
        case 0:
        case 6:
            break;
        case 1: {
            u32 entityIndex;
            for (entityIndex = 0; entityIndex < DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x29); entityIndex++) {
                ds_ptr other = DS_GLOBAL(EntityList, data_0210930c).entities[entityIndex];
                if (other != 0) {
                    radius.v = PROXIMITY_RADIUS;
                    if (func_0200aef8(self + 0xb0, (u8 *) other + 0xb0, radius) != 0) {
                        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, PROXIMITY_ACTION, 0, 1, 0);
                        DS_FIELD_W(u8, self, 0x1bc, 2);
                        break;
                    }
                }
            }
        } break;
        case 2:
            if (((UnkFlags *) (self + 0x14e))->flag_b == 1) {
                u32 entityIndex;
                for (entityIndex = 0; entityIndex < DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x29); entityIndex++) {
                    ds_ptr other = DS_GLOBAL(EntityList, data_0210930c).entities[entityIndex];
                    if (other != 0) {
                        func_02007eb4(&horizontalDistance, (s32 *) (self + 0xb0), (s32 *) ((u8 *) other + 0xb0));
                        if (horizontalDistance > HORIZONTAL_DISTANCE_LIMIT) {
                            DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0, 0, 1, 0);
                            DS_FIELD_W(u8, self, 0x1bc, 1);
                            DS_FIELD_W(s32, self, 0x218, SEPARATION_RESET_VALUE);
                            break;
                        }
                    }
                }
            }
            break;
        case 3:
            if (DS_FIELD_R(ds_ptr, self, 0x21c) != 0) {
                DS_FIELD_W(u8, self, 0x1bc, 6);
                DS_FIELD_W(s32, self, 0x194, 0);
            }
            break;
        case 4:
            DS_FIELD_W(s16, self, 0x1be, DS_FIELD_R(s16, self, 0x1be) - 1);
            if (DS_FIELD_R(s16, self, 0x1be) == 0) {
                DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, COUNTDOWN_ACTION, 0, 1, 1);
                *positionOf(DS_FIELD_R(ds_ptr, self, 0x148)) = 0;
                DS_FIELD_R(u16, self, 0x14e) &= ~1;
                ds_ptr other = DS_FIELD_R(ds_ptr, self, 0x21c);
                if (other != 0) {
                    DS_VCALL(other, 0x54u, void (*)(ds_ptr), other);
                }
                DS_FIELD_W(u8, self, 0x1bc, 5);
            }
            break;
        case 5: {
            ds_ptr other = DS_FIELD_R(ds_ptr, self, 0x21c);
            if (other != 0 && ((UnkFlags *) ((u8 *) other + 0x14e))->flag_b == 1) {
                DS_FIELD_W(u8, self, 0x1bc, 0);
            }
        } break;
    }
    func_02012744(self, forwardedArg);
}
