#ifndef LSW2_DS_DEBUG_H
#define LSW2_DS_DEBUG_H

#include <stdbool.h>
#include <stddef.h>
#include "ds_types.h"

#ifdef __cplusplus
extern "C" {
#endif

enum {
    DS_DEBUG_SLOT_COUNT = 74,
    DS_DEBUG_CHAR_COUNT = 100,
    DS_DEBUG_MAX_MOVE_SPEED = 5,
    DS_DEBUG_CANTINA_SLOT = 14
};

typedef enum DsDebugFreecamMode {
    DS_FREECAM_OFF     = 0,
    DS_FREECAM_SOURCE  = 1, /* Game's built-in DS camera mode 2 (func_020a41f4) */
    DS_FREECAM_REGULAR = 2  /* Native free-flying camera (WASD + look) */
} DsDebugFreecamMode;

typedef enum DsDebugEventKind {
    DS_DEBUG_EV_MOVE_SPEED  = 0,
    DS_DEBUG_EV_GOD_MODE    = 1,
    DS_DEBUG_EV_MOON_JUMP   = 2,
    DS_DEBUG_EV_NOCLIP      = 3,
    DS_DEBUG_EV_WARP        = 4,
    DS_DEBUG_EV_FREEZE_GAME = 5,
    DS_DEBUG_EV_FREECAM     = 6,
    DS_DEBUG_EV_CHAR_SWAP   = 7,
    DS_DEBUG_EV_UNLOCK_100  = 8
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
    u8 char_id;          /* 0..99, or 0xFF if no active player */
    s32 pos_x, pos_y, pos_z; /* 20.12 fixed point */
    s16 hp, max_hp;
    u8 cam_mode;
    s32 cam_x, cam_y, cam_z; /* 20.12 fixed point */
    u16 cam_rx, cam_ry;
    u8 save_percent;
    u32 update_count;
} DsDebugStatus;

typedef bool (*ds_debug_warp_fn)(u32 slot);
typedef bool (*ds_debug_char_swap_fn)(u32 char_id);
typedef bool (*ds_debug_char_name_fn)(u32 char_id, char *out, size_t cap);
typedef bool (*ds_debug_unlock_fn)(void);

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

/* World freeze: pauses level logic, scripts, actors, and physics while keeping 3D rendering live. */
void ds_debug_set_freeze_game(bool enabled);
bool ds_debug_freeze_game(void);
bool ds_debug_is_world_frozen(void);
void ds_debug_request_freeze_step(void);
void ds_debug_consume_freeze_step(void);

/* Freecam: Off, Source (DS mode 2), or Regular (native WASD + mouse/arrow look). */
void ds_debug_set_freecam_mode(DsDebugFreecamMode mode);
DsDebugFreecamMode ds_debug_freecam_mode(void);
void ds_debug_freecam_set_input(float move_fwd, float move_right, float move_up,
                                float yaw_step, float pitch_step);
void ds_debug_freecam_add_look(float yaw_delta, float pitch_delta);
void ds_debug_freecam_reset_pose(void);
void ds_debug_freecam_apply(ds_ptr cam_va, u32 player_idx);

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

/* Anytime character swap queue executed at the func_0205ed08 update boundary. */
void ds_debug_set_char_swap_executor(ds_debug_char_swap_fn fn);
void ds_debug_set_char_name_resolver(ds_debug_char_name_fn fn);
bool ds_debug_request_char_swap(u32 char_id);
bool ds_debug_has_pending_char_swap(void);
int  ds_debug_pending_char_swap(void);
void ds_debug_cancel_char_swap(void);
bool ds_debug_tick_char_swap(void);
void ds_debug_set_bypass_swap_fit(bool bypass);
bool ds_debug_bypass_swap_fit(void);
void ds_debug_char_name(u32 char_id, char *out, size_t cap);
const char *ds_debug_char_tag(u32 char_id);

/* 100% progress unlock & save queue executed at the func_0205ed08 update boundary. */
void ds_debug_set_unlock_100_executor(ds_debug_unlock_fn fn);
bool ds_debug_request_unlock_100(void);
bool ds_debug_has_pending_unlock_100(void);
void ds_debug_cancel_unlock_100(void);
bool ds_debug_tick_unlock_100(void);

/* Safe snapshot of live game state from Main RAM. */
void ds_debug_read_status(DsDebugStatus *out);

/* Human-readable metadata for all 74 USA (AL7E) level slots. */
const char *ds_debug_slot_name(u32 slot);
const char *ds_debug_slot_kind(u32 slot);

#ifdef __cplusplus
}
#endif

#endif /* LSW2_DS_DEBUG_H */
