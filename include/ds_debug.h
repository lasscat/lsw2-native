#ifndef LSW2_DS_DEBUG_H
#define LSW2_DS_DEBUG_H

#include <stdbool.h>
#include "ds_types.h"

#ifdef __cplusplus
extern "C" {
#endif

enum {
    DS_DEBUG_SLOT_COUNT = 74,
    DS_DEBUG_MAX_MOVE_SPEED = 5,
    DS_DEBUG_CANTINA_SLOT = 14
};

typedef enum DsDebugEventKind {
    DS_DEBUG_EV_MOVE_SPEED = 0,
    DS_DEBUG_EV_GOD_MODE   = 1,
    DS_DEBUG_EV_MOON_JUMP  = 2,
    DS_DEBUG_EV_NOCLIP     = 3,
    DS_DEBUG_EV_WARP       = 4
} DsDebugEventKind;

typedef struct DsDebugStatus {
    u32 base_state;
    u32 level_slot;
    u32 overlay_state;
    bool in_cutscene;
    bool scripted;
    bool in_level;
    bool transition_busy;
    ds_ptr player_va;
    s32 pos_x, pos_y, pos_z; /* 20.12 fixed point */
    s16 hp, max_hp;
    u32 update_count;
} DsDebugStatus;

typedef bool (*ds_debug_warp_fn)(u32 slot);

void ds_debug_reset(void);

/* Runtime gameplay debug flags (0 / 1x = disabled, preserving bit-exact parity). */
void ds_debug_set_move_speed(int mult);
int  ds_debug_move_speed(void);
void ds_debug_set_god_mode(bool enabled);
bool ds_debug_god_mode(void);
void ds_debug_set_moon_jump(bool enabled);
bool ds_debug_moon_jump(void);
void ds_debug_set_noclip(bool enabled);
bool ds_debug_noclip(void);
bool ds_debug_any_gameplay_mod(void);

/* Current frame buttons fed by hardware.c so Moon Jump / Noclip match --replay. */
void ds_debug_set_buttons(u16 buttons);
u16  ds_debug_buttons(void);

/* Returns true if obj_va is the currently active player actor. */
bool ds_debug_is_active_player(ds_ptr obj_va);

/* Level warp queue executed cleanly at the func_0205ed08 update boundary. */
void ds_debug_set_warp_executor(ds_debug_warp_fn fn);
bool ds_debug_request_warp(u32 slot);
bool ds_debug_has_pending_warp(void);
int  ds_debug_pending_warp(void);
void ds_debug_cancel_warp(void);
bool ds_debug_tick_warp(void);

/* Safe snapshot of live game state from Main RAM. */
void ds_debug_read_status(DsDebugStatus *out);

/* Human-readable metadata for all 74 USA (AL7E) level slots. */
const char *ds_debug_slot_name(u32 slot);
const char *ds_debug_slot_kind(u32 slot);

#ifdef __cplusplus
}
#endif

#endif /* LSW2_DS_DEBUG_H */
