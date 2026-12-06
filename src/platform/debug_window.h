#ifndef LSW2_NATIVE_DEBUG_WINDOW_H
#define LSW2_NATIVE_DEBUG_WINDOW_H

#include <SDL3/SDL.h>
#include <stdbool.h>

#include "ds_debug.h"

typedef struct DebugPanelState {
    int game_speed;      /* 1, 2, 4, or 0 (Max) */
    bool turbo_held;
    bool auto_ff_cutscenes;
    bool freeze_game;
    DsDebugFreecamMode freecam_mode;
    int move_speed;      /* 1, 2, 3, or 5 */
    bool god_mode;
    bool moon_jump;
    bool noclip;
    u32 frame;
    int pending_warp;    /* -1 if none */
    int pending_char;    /* -1 if none */
    DsDebugStatus status;
} DebugPanelState;

typedef enum DebugPanelAction {
    DEBUG_ACTION_NONE,
    DEBUG_ACTION_GAME_SPEED_PREV,
    DEBUG_ACTION_GAME_SPEED_NEXT,
    DEBUG_ACTION_TOGGLE_AUTO_FF,
    DEBUG_ACTION_TOGGLE_FREEZE,
    DEBUG_ACTION_FREECAM_PREV,
    DEBUG_ACTION_FREECAM_NEXT,
    DEBUG_ACTION_MOVE_SPEED_PREV,
    DEBUG_ACTION_MOVE_SPEED_NEXT,
    DEBUG_ACTION_TOGGLE_GOD_MODE,
    DEBUG_ACTION_TOGGLE_MOON_JUMP,
    DEBUG_ACTION_TOGGLE_NOCLIP,
    DEBUG_ACTION_CHAR_SWAP_SELECTED,
    DEBUG_ACTION_WARP_SELECTED,
    DEBUG_ACTION_WARP_RELOAD,
    DEBUG_ACTION_WARP_CANTINA,
    DEBUG_ACTION_WARP_PREV,
    DEBUG_ACTION_WARP_NEXT,
    DEBUG_ACTION_UNLOCK_100,
    DEBUG_ACTION_RESET_ALL,
    DEBUG_ACTION_CLOSE
} DebugPanelAction;

bool debug_window_open(SDL_Window *parent, const DebugPanelState *state);
SDL_Window *debug_window_get(void);
void debug_window_refresh(const DebugPanelState *state, const char *notice);
u32 debug_window_selected_slot(void);
void debug_window_select_slot(u32 slot);
u32 debug_window_selected_char(void);
void debug_window_select_char(u32 char_id);
DebugPanelAction debug_window_event(const SDL_Event *event);
void debug_window_close(void);

#endif
