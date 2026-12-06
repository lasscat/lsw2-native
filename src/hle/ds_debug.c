#include "ds_debug.h"
#include "ds_mem.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

enum {
    STATE_MGR_BASE    = 0x02102900u,
    STATE_MGR_OVER    = 0x02102904u,
    STATE_PENDING_0   = 0x02102948u,
    UPDATE_COUNTER    = 0x02102988u,
    SAVE_BASE_ADDR    = 0x02104D90u,
    PLAYER_INDEX_ADDR = 0x02102822u,
    PLAYER_TABLE_ADDR = 0x02109358u,
    CAMERA_OBJ_ADDR   = 0x02109C88u,
    CHAR_TABLE_ADDR   = 0x020EEDACu,
    CHAR_AUX_ADDR     = 0x020EF57Cu,
    LEVEL_STATE       = 4u,
    OVERLAY_LOADING   = 0x1Eu
};

typedef struct SlotInfo {
    const char *name;
    const char *kind;
} SlotInfo;

static const SlotInfo g_slots[DS_DEBUG_SLOT_COUNT] = {
    {"ANH Final Cutscene", "cutscene"},      /* 0 */
    {"Asteroid Chase 1", "story"},           /* 1 */
    {"Asteroid Chase 2", "story"},           /* 2 */
    {"Asteroid Chase 3", "story"},           /* 3 */
    {"Jabba's Tower", "story"},              /* 4 */
    {"Mos Eisley Streets", "story"},         /* 5 */
    {"Blockade Runner 1", "story"},          /* 6 */
    {"Blockade Runner 2", "story"},          /* 7 */
    {"Blockade Runner 3", "story"},          /* 8 */
    {"Cantina Arena Lobby", "story"},        /* 9 */
    {"Cantina Episode IV", "hub"},           /* 10 */
    {"Cantina Episode V", "hub"},            /* 11 */
    {"Cantina Episode VI", "hub"},           /* 12 */
    {"Cantina Hangar", "hub"},               /* 13 */
    {"Cantina Main", "hub"},                 /* 14 */
    {"Character Creator", "hub"},            /* 15 */
    {"Cloud City Escape 1", "story"},        /* 16 */
    {"Cloud City Escape 2", "story"},        /* 17 */
    {"Cloud City Escape 3", "cutscene"},     /* 18 */
    {"Cloud City Trap 1", "story"},          /* 19 */
    {"Cloud City Trap 2", "story"},          /* 20 */
    {"Cloud City Trap 3", "cutscene"},       /* 21 */
    {"Death Star 2 Battle 1", "story"},      /* 22 */
    {"Death Star 2 Battle 2", "story"},      /* 23 */
    {"Death Star 2 Battle 3", "story"},      /* 24 */
    {"Death Star 2 Battle 4", "story"},      /* 25 */
    {"Death Star Escape 1", "story"},        /* 26 */
    {"Death Star Escape 2", "cutscene"},     /* 27 */
    {"Death Star Escape 3", "story"},        /* 28 */
    {"Death Star Escape 4", "cutscene"},     /* 29 */
    {"Death Star Rescue 1", "story"},        /* 30 */
    {"Death Star Rescue 2", "story"},        /* 31 */
    {"Death Star Rescue 2 Reactor", "story"},/* 32 */
    {"Death Star Rescue 3", "story"},        /* 33 */
    {"Death Star Rescue 4", "cutscene"},     /* 34 */
    {"Emperor Fight 1", "story"},            /* 35 */
    {"Emperor Fight 2", "story"},            /* 36 */
    {"Endor Battle 1", "cutscene"},          /* 37 */
    {"Endor Battle 2", "story"},             /* 38 */
    {"Endor Battle 3", "story"},             /* 39 */
    {"Endor Battle 4", "story"},             /* 40 */
    {"Endor Battle 5", "story"},             /* 41 */
    {"ESB Final Cutscene", "cutscene"},      /* 42 */
    {"Hoth Battle 1", "story"},              /* 43 */
    {"Hoth Battle 2", "story"},              /* 44 */
    {"Hoth Battle 3", "cutscene"},           /* 45 */
    {"Hoth Escape 1", "story"},              /* 46 */
    {"Hoth Escape 2", "story"},              /* 47 */
    {"Hoth Escape 3", "story"},              /* 48 */
    {"Hoth Escape 4", "story"},              /* 49 */
    {"Jabba's Palace 1", "story"},           /* 50 */
    {"Jabba's Palace 2", "cutscene"},        /* 51 */
    {"Jabba's Palace 3", "story"},           /* 52 */
    {"Mos Eisley 1", "story"},               /* 53 */
    {"Mos Eisley 2", "story"},               /* 54 */
    {"Mos Eisley 3", "story"},               /* 55 */
    {"Mos Eisley Cantina", "story"},         /* 56 */
    {"ROTJ Final Cutscene", "cutscene"},     /* 57 */
    {"Sandbox", "test"},                     /* 58 */
    {"Sarlacc Pit 1", "story"},              /* 59 */
    {"Sarlacc Pit 2", "story"},              /* 60 */
    {"Sarlacc Pit 3", "story"},              /* 61 */
    {"Sarlacc Pit 4", "story"},              /* 62 */
    {"Space Cutscene", "story"},             /* 63 */
    {"Speeder Chase 1", "story"},            /* 64 */
    {"Speeder Chase 2", "cutscene"},         /* 65 */
    {"Speeder Chase 3", "story"},            /* 66 */
    {"Speeder Chase 4", "story"},            /* 67 */
    {"Speeder Chase 5", "story"},            /* 68 */
    {"Tatooine 1", "story"},                 /* 69 */
    {"Tatooine 2", "story"},                 /* 70 */
    {"Trench Run 1", "story"},               /* 71 */
    {"Trench Run 2", "cutscene"},            /* 72 */
    {"Test Map", "test"}                     /* 73 */
};

static int g_move_speed = 1;
static bool g_god_mode;
static bool g_moon_jump;
static bool g_noclip;
static bool g_freeze_game;
static int g_freeze_step_frames;
static DsDebugFreecamMode g_freecam_mode = DS_FREECAM_OFF;
static bool g_saved_cam_mode_valid;
static u8 g_saved_cam_mode = 1u;
static bool g_saved_cam_pose_valid;
static u32 g_saved_cam_x, g_saved_cam_y, g_saved_cam_z;
static u16 g_saved_cam_rx, g_saved_cam_ry, g_saved_cam_rz;

/* Regular freecam pose & per-frame input state. */
static bool g_fc_initialized;
static u32 g_fc_seeded_slot = 0xFFu;
static double g_fc_x, g_fc_y, g_fc_z; /* 20.12 fixed-point units */
static double g_fc_rx, g_fc_ry;       /* radians */
static float g_fc_in_fwd, g_fc_in_right, g_fc_in_up;
static float g_fc_in_yaw_step, g_fc_in_pitch_step;
static float g_fc_look_yaw, g_fc_look_pitch;

static u16 g_buttons;
static int g_pending_warp = -1;
static int g_pending_char_swap = -1;
static bool g_pending_unlock_100;
static bool g_bypass_swap_fit;

static ds_debug_warp_fn g_warp_executor;
static ds_debug_char_swap_fn g_char_swap_executor;
static ds_debug_char_name_fn g_char_name_resolver;
static ds_debug_unlock_fn g_unlock_100_executor;

static bool read_main32(ds_ptr va, u32 *out) {
    if (!g_ds_mem.main_ram || va < DS_MAIN_RAM_BASE ||
        va > DS_MAIN_RAM_BASE + DS_MAIN_RAM_SIZE - 4u) {
        return false;
    }
    const u8 *p = g_ds_mem.main_ram + (va - DS_MAIN_RAM_BASE);
    *out = (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24);
    return true;
}

static bool write_main32(ds_ptr va, u32 val) {
    if (!g_ds_mem.main_ram || va < DS_MAIN_RAM_BASE ||
        va > DS_MAIN_RAM_BASE + DS_MAIN_RAM_SIZE - 4u) {
        return false;
    }
    u8 *p = g_ds_mem.main_ram + (va - DS_MAIN_RAM_BASE);
    p[0] = (u8)(val & 0xFFu);
    p[1] = (u8)((val >> 8) & 0xFFu);
    p[2] = (u8)((val >> 16) & 0xFFu);
    p[3] = (u8)((val >> 24) & 0xFFu);
    return true;
}

static bool read_main16(ds_ptr va, u16 *out) {
    if (!g_ds_mem.main_ram || va < DS_MAIN_RAM_BASE ||
        va > DS_MAIN_RAM_BASE + DS_MAIN_RAM_SIZE - 2u) {
        return false;
    }
    const u8 *p = g_ds_mem.main_ram + (va - DS_MAIN_RAM_BASE);
    *out = (u16)((u16)p[0] | ((u16)p[1] << 8));
    return true;
}

static bool write_main16(ds_ptr va, u16 val) {
    if (!g_ds_mem.main_ram || va < DS_MAIN_RAM_BASE ||
        va > DS_MAIN_RAM_BASE + DS_MAIN_RAM_SIZE - 2u) {
        return false;
    }
    u8 *p = g_ds_mem.main_ram + (va - DS_MAIN_RAM_BASE);
    p[0] = (u8)(val & 0xFFu);
    p[1] = (u8)((val >> 8) & 0xFFu);
    return true;
}

static bool read_main8(ds_ptr va, u8 *out) {
    if (!g_ds_mem.main_ram || va < DS_MAIN_RAM_BASE ||
        va >= DS_MAIN_RAM_BASE + DS_MAIN_RAM_SIZE) {
        return false;
    }
    *out = g_ds_mem.main_ram[va - DS_MAIN_RAM_BASE];
    return true;
}

static bool write_main8(ds_ptr va, u8 val) {
    if (!g_ds_mem.main_ram || va < DS_MAIN_RAM_BASE ||
        va >= DS_MAIN_RAM_BASE + DS_MAIN_RAM_SIZE) {
        return false;
    }
    g_ds_mem.main_ram[va - DS_MAIN_RAM_BASE] = val;
    return true;
}

static void capture_cam_pose(void) {
    if (g_saved_cam_pose_valid) return;
    if (read_main32(CAMERA_OBJ_ADDR + 0x28u, &g_saved_cam_x) &&
        read_main32(CAMERA_OBJ_ADDR + 0x2Cu, &g_saved_cam_y) &&
        read_main32(CAMERA_OBJ_ADDR + 0x30u, &g_saved_cam_z) &&
        read_main16(CAMERA_OBJ_ADDR + 0x40u, &g_saved_cam_rx) &&
        read_main16(CAMERA_OBJ_ADDR + 0x42u, &g_saved_cam_ry) &&
        read_main16(CAMERA_OBJ_ADDR + 0x44u, &g_saved_cam_rz)) {
        g_saved_cam_pose_valid = true;
    }
}

static void restore_cam_pose(void) {
    if (!g_saved_cam_pose_valid) return;
    write_main32(CAMERA_OBJ_ADDR + 0x28u, g_saved_cam_x);
    write_main32(CAMERA_OBJ_ADDR + 0x2Cu, g_saved_cam_y);
    write_main32(CAMERA_OBJ_ADDR + 0x30u, g_saved_cam_z);
    write_main16(CAMERA_OBJ_ADDR + 0x40u, g_saved_cam_rx);
    write_main16(CAMERA_OBJ_ADDR + 0x42u, g_saved_cam_ry);
    write_main16(CAMERA_OBJ_ADDR + 0x44u, g_saved_cam_rz);
    write_main8(CAMERA_OBJ_ADDR + 0x48u, 1u);
    write_main8(CAMERA_OBJ_ADDR + 0x49u, 1u);
    g_saved_cam_pose_valid = false;
}

static void restore_source_cam_mode(void) {
    if (!g_saved_cam_mode_valid) return;
    u8 pidx = 0u;
    if (read_main8(PLAYER_INDEX_ADDR, &pidx)) {
        u8 mode = g_saved_cam_mode;
        if (mode == 0u || mode == 2u) mode = 1u;
        write_main8(CAMERA_OBJ_ADDR + 0x208u + (u32)(pidx & 3u), mode);
    }
    g_saved_cam_mode_valid = false;
}

void ds_debug_reset(void) {
    restore_source_cam_mode();
    g_move_speed = 1;
    g_god_mode = false;
    g_moon_jump = false;
    g_noclip = false;
    g_freeze_game = false;
    g_freeze_step_frames = 0;
    g_freecam_mode = DS_FREECAM_OFF;
    g_saved_cam_mode_valid = false;
    g_saved_cam_mode = 1u;
    g_saved_cam_pose_valid = false;
    g_fc_initialized = false;
    g_fc_seeded_slot = 0xFFu;
    g_fc_x = g_fc_y = g_fc_z = 0.0;
    g_fc_rx = g_fc_ry = 0.0;
    g_fc_in_fwd = g_fc_in_right = g_fc_in_up = 0.0f;
    g_fc_in_yaw_step = g_fc_in_pitch_step = 0.0f;
    g_fc_look_yaw = g_fc_look_pitch = 0.0f;
    g_buttons = 0u;
    g_pending_warp = -1;
    g_pending_char_swap = -1;
    g_pending_unlock_100 = false;
    g_bypass_swap_fit = false;
}

void ds_debug_set_move_speed(int mult) {
    if (mult < 1) mult = 1;
    if (mult > DS_DEBUG_MAX_MOVE_SPEED) mult = DS_DEBUG_MAX_MOVE_SPEED;
    g_move_speed = mult;
}

int ds_debug_move_speed(void) {
    return g_move_speed;
}

void ds_debug_set_god_mode(bool enabled) {
    g_god_mode = enabled;
}

bool ds_debug_god_mode(void) {
    return g_god_mode;
}

void ds_debug_set_moon_jump(bool enabled) {
    g_moon_jump = enabled;
}

bool ds_debug_moon_jump(void) {
    return g_moon_jump;
}

void ds_debug_set_noclip(bool enabled) {
    g_noclip = enabled;
}

bool ds_debug_noclip(void) {
    return g_noclip;
}

bool ds_debug_any_gameplay_mod(void) {
    return g_move_speed > 1 || g_god_mode || g_moon_jump || g_noclip;
}

void ds_debug_set_freeze_game(bool enabled) {
    g_freeze_game = enabled;
    g_freeze_step_frames = 0;
}

bool ds_debug_freeze_game(void) {
    return g_freeze_game;
}

bool ds_debug_is_world_frozen(void) {
    if (!g_freeze_game || g_freeze_step_frames > 0 || g_pending_warp >= 0) {
        return false;
    }
    DsDebugStatus st;
    ds_debug_read_status(&st);
    return st.in_level && !st.transition_busy;
}

void ds_debug_request_freeze_step(void) {
    if (g_freeze_game && g_freeze_step_frames < 2) {
        g_freeze_step_frames = 2;
    }
}

void ds_debug_consume_freeze_step(void) {
    if (g_freeze_step_frames > 0) {
        g_freeze_step_frames--;
    }
}

void ds_debug_set_freecam_mode(DsDebugFreecamMode mode) {
    if (mode < DS_FREECAM_OFF || mode > DS_FREECAM_REGULAR) {
        mode = DS_FREECAM_OFF;
    }
    if (mode == g_freecam_mode) return;

    if (g_freecam_mode == DS_FREECAM_OFF && mode != DS_FREECAM_OFF) {
        capture_cam_pose();
    }
    if (g_freecam_mode == DS_FREECAM_SOURCE) {
        restore_source_cam_mode();
    }

    g_freecam_mode = mode;

    if (mode == DS_FREECAM_SOURCE) {
        u8 pidx = 0u, cur = 1u;
        if (read_main8(PLAYER_INDEX_ADDR, &pidx) &&
            read_main8(CAMERA_OBJ_ADDR + 0x208u + (u32)(pidx & 3u), &cur)) {
            g_saved_cam_mode = (cur == 2u) ? 1u : cur;
            g_saved_cam_mode_valid = true;
            write_main8(CAMERA_OBJ_ADDR + 0x208u + (u32)(pidx & 3u), 2u);
        }
    } else if (mode == DS_FREECAM_REGULAR) {
        g_fc_initialized = false;
        g_fc_look_yaw = 0.0f;
        g_fc_look_pitch = 0.0f;
    } else {
        restore_cam_pose();
        g_fc_initialized = false;
        g_fc_in_fwd = g_fc_in_right = g_fc_in_up = 0.0f;
        g_fc_in_yaw_step = g_fc_in_pitch_step = 0.0f;
        g_fc_look_yaw = g_fc_look_pitch = 0.0f;
    }
}

DsDebugFreecamMode ds_debug_freecam_mode(void) {
    return g_freecam_mode;
}

void ds_debug_freecam_set_input(float move_fwd, float move_right, float move_up,
                                float yaw_step, float pitch_step) {
    g_fc_in_fwd = move_fwd;
    g_fc_in_right = move_right;
    g_fc_in_up = move_up;
    g_fc_in_yaw_step = yaw_step;
    g_fc_in_pitch_step = pitch_step;
}

void ds_debug_freecam_add_look(float yaw_delta, float pitch_delta) {
    g_fc_look_yaw += yaw_delta;
    g_fc_look_pitch += pitch_delta;
}

void ds_debug_freecam_reset_pose(void) {
    if (g_saved_cam_pose_valid) {
        write_main32(CAMERA_OBJ_ADDR + 0x28u, g_saved_cam_x);
        write_main32(CAMERA_OBJ_ADDR + 0x2Cu, g_saved_cam_y);
        write_main32(CAMERA_OBJ_ADDR + 0x30u, g_saved_cam_z);
        write_main16(CAMERA_OBJ_ADDR + 0x40u, g_saved_cam_rx);
        write_main16(CAMERA_OBJ_ADDR + 0x42u, g_saved_cam_ry);
        write_main16(CAMERA_OBJ_ADDR + 0x44u, g_saved_cam_rz);
    }
    g_fc_initialized = false;
    g_fc_look_yaw = 0.0f;
    g_fc_look_pitch = 0.0f;
}

void ds_debug_freecam_apply(ds_ptr cam_va, u32 player_idx) {
    (void)player_idx;
    if (g_freecam_mode != DS_FREECAM_REGULAR || cam_va == 0u) return;

    static const double kTwoPi = 6.28318530717958647692;
    static const double kMaxPitch = 1.4835298641951802; /* ~85 deg */

    DsDebugStatus st;
    ds_debug_read_status(&st);
    if (!g_fc_initialized || (st.in_level && st.level_slot != g_fc_seeded_slot)) {
        u32 px = 0u, py = 0u, pz = 0u;
        u16 rx = 0u, ry = 0u;
        if (read_main32(cam_va + 0x28u, &px) &&
            read_main32(cam_va + 0x2Cu, &py) &&
            read_main32(cam_va + 0x30u, &pz) &&
            read_main16(cam_va + 0x40u, &rx) &&
            read_main16(cam_va + 0x42u, &ry)) {
            g_fc_x = (double)(s32)px;
            g_fc_y = (double)(s32)py;
            g_fc_z = (double)(s32)pz;
            g_fc_rx = (double)(s16)rx * (kTwoPi / 65536.0);
            g_fc_ry = (double)(s16)ry * (kTwoPi / 65536.0);
            if (g_fc_rx > kMaxPitch) g_fc_rx = kMaxPitch;
            if (g_fc_rx < -kMaxPitch) g_fc_rx = -kMaxPitch;
            g_fc_seeded_slot = st.level_slot;
            g_fc_initialized = true;
        } else {
            return;
        }
    }

    g_fc_ry += (double)g_fc_in_yaw_step + (double)g_fc_look_yaw;
    g_fc_rx += (double)g_fc_in_pitch_step + (double)g_fc_look_pitch;
    g_fc_look_yaw = 0.0f;
    g_fc_look_pitch = 0.0f;
    if (g_fc_rx > kMaxPitch) g_fc_rx = kMaxPitch;
    if (g_fc_rx < -kMaxPitch) g_fc_rx = -kMaxPitch;

    /* Matches func_01ffa9e8 (Rz=0):
     *   Right   (local +X) = (cos(ry), 0, -sin(ry))
     *   Forward (local -Z) = (-cos(rx)*sin(ry), sin(rx), -cos(rx)*cos(ry))
     */
    double sx = sin(g_fc_rx);
    double cx = cos(g_fc_rx);
    double sy = sin(g_fc_ry);
    double cy = cos(g_fc_ry);

    double fwd = (double)g_fc_in_fwd;
    double right = (double)g_fc_in_right;
    double up = (double)g_fc_in_up;

    g_fc_x += (-cx * sy) * fwd + cy * right;
    g_fc_y += sx * fwd + up;
    g_fc_z += (-cx * cy) * fwd + (-sy) * right;

    s32 ix = (s32)llround(g_fc_x);
    s32 iy = (s32)llround(g_fc_y);
    s32 iz = (s32)llround(g_fc_z);
    u16 irx = (u16)(s16)llround(g_fc_rx * (65536.0 / kTwoPi));
    u16 iry = (u16)(s32)llround(g_fc_ry * (65536.0 / kTwoPi));

    write_main32(cam_va + 0x28u, (u32)ix);
    write_main32(cam_va + 0x2Cu, (u32)iy);
    write_main32(cam_va + 0x30u, (u32)iz);
    write_main16(cam_va + 0x40u, irx);
    write_main16(cam_va + 0x42u, iry);
    write_main16(cam_va + 0x44u, 0u);
    write_main8(cam_va + 0x48u, 1u); /* rotDirty */
    write_main8(cam_va + 0x49u, 1u); /* posDirty */
}

void ds_debug_set_buttons(u16 buttons) {
    g_buttons = buttons;
}

u16 ds_debug_buttons(void) {
    return g_buttons;
}

bool ds_debug_is_active_player(ds_ptr obj_va) {
    if (obj_va == 0u) return false;
    u8 pidx = 0u;
    u32 player = 0u;
    if (!read_main8(PLAYER_INDEX_ADDR, &pidx)) return false;
    if (!read_main32(PLAYER_TABLE_ADDR + 4u * (u32)(pidx & 3u), &player)) return false;
    return player != 0u && obj_va == player;
}

void ds_debug_set_warp_executor(ds_debug_warp_fn fn) {
    g_warp_executor = fn;
}

bool ds_debug_request_warp(u32 slot) {
    if (slot >= DS_DEBUG_SLOT_COUNT) return false;
    g_pending_warp = (int)slot;
    return true;
}

bool ds_debug_has_pending_warp(void) {
    return g_pending_warp >= 0;
}

int ds_debug_pending_warp(void) {
    return g_pending_warp;
}

void ds_debug_cancel_warp(void) {
    g_pending_warp = -1;
}

bool ds_debug_tick_warp(void) {
    if (g_pending_warp < 0 || !g_warp_executor) return false;
    DsDebugStatus st;
    ds_debug_read_status(&st);
    if (!st.in_level || st.transition_busy) return false;
    u32 target = (u32)g_pending_warp;
    if (g_warp_executor(target)) {
        g_pending_warp = -1;
        g_saved_cam_pose_valid = false;
        g_fc_initialized = false;
        return true;
    }
    return false;
}

void ds_debug_set_char_swap_executor(ds_debug_char_swap_fn fn) {
    g_char_swap_executor = fn;
}

void ds_debug_set_char_name_resolver(ds_debug_char_name_fn fn) {
    g_char_name_resolver = fn;
}

bool ds_debug_request_char_swap(u32 char_id) {
    if (char_id >= DS_DEBUG_CHAR_COUNT) return false;
    g_pending_char_swap = (int)char_id;
    return true;
}

bool ds_debug_has_pending_char_swap(void) {
    return g_pending_char_swap >= 0;
}

int ds_debug_pending_char_swap(void) {
    return g_pending_char_swap;
}

void ds_debug_cancel_char_swap(void) {
    g_pending_char_swap = -1;
}

bool ds_debug_tick_char_swap(void) {
    if (g_pending_char_swap < 0 || !g_char_swap_executor) return false;
    DsDebugStatus st;
    ds_debug_read_status(&st);
    if (!st.in_level || st.transition_busy || st.player_va == 0u) return false;
    u32 target = (u32)g_pending_char_swap;
    g_pending_char_swap = -1;
    bool ok = g_char_swap_executor(target);
    if (ok && g_freeze_game) {
        ds_debug_request_freeze_step();
    }
    return ok;
}

void ds_debug_set_bypass_swap_fit(bool bypass) {
    g_bypass_swap_fit = bypass;
}

bool ds_debug_bypass_swap_fit(void) {
    return g_bypass_swap_fit;
}

void ds_debug_char_name(u32 char_id, char *out, size_t cap) {
    if (!out || cap == 0u) return;
    if (char_id >= DS_DEBUG_CHAR_COUNT) {
        snprintf(out, cap, "Unknown");
        return;
    }
    if (g_char_name_resolver && g_char_name_resolver(char_id, out, cap) && out[0] != '\0') {
        return;
    }
    if (char_id >= 73u && char_id <= 75u) {
        snprintf(out, cap, "Custom %u", char_id - 72u);
    } else if (char_id >= 76u && char_id <= 78u) {
        snprintf(out, cap, "Custom P2-%u", char_id - 75u);
    } else {
        snprintf(out, cap, "Character #%02u", char_id);
    }
}

const char *ds_debug_char_tag(u32 char_id) {
    if (char_id >= DS_DEBUG_CHAR_COUNT) return "unknown";
    if (char_id >= 0x54u) return "vehicle";
    if (char_id >= 0x49u && char_id <= 0x4Eu) return "custom";
    u8 kind = 0u;
    if (read_main8(CHAR_TABLE_ADDR + char_id * 0x14u, &kind) && kind == 6u) {
        return "hidden";
    }
    u8 aux = 0u;
    if (read_main8(CHAR_AUX_ADDR + char_id * 0x18u + 2u, &aux) && aux == 2u) {
        return "vehicle";
    }
    return "playable";
}

void ds_debug_set_unlock_100_executor(ds_debug_unlock_fn fn) {
    g_unlock_100_executor = fn;
}

bool ds_debug_request_unlock_100(void) {
    g_pending_unlock_100 = true;
    return true;
}

bool ds_debug_has_pending_unlock_100(void) {
    return g_pending_unlock_100;
}

void ds_debug_cancel_unlock_100(void) {
    g_pending_unlock_100 = false;
}

bool ds_debug_tick_unlock_100(void) {
    if (!g_pending_unlock_100 || !g_unlock_100_executor) return false;
    g_pending_unlock_100 = false;
    return g_unlock_100_executor();
}

void ds_debug_read_status(DsDebugStatus *out) {
    if (!out) return;
    memset(out, 0, sizeof(*out));
    out->base_state = 0xFFu;
    out->level_slot = 0xFFu;
    out->overlay_state = 0xFFu;
    out->char_id = 0xFFu;

    u32 base = 0u, over = 0u, pending = 0u, cut = 0u, upd = 0u;
    if (read_main32(STATE_MGR_BASE, &base) && base != 0u) {
        u32 type = 0xFFu;
        if (read_main32(base + 4u, &type)) {
            out->base_state = type;
            if (type == LEVEL_STATE) {
                u32 slot = 0xFFu;
                if (read_main32(base + 0x0Cu, &slot)) {
                    out->level_slot = slot;
                }
                out->in_level = true;
            }
        }
    }
    if (read_main32(STATE_MGR_OVER, &over) && over != 0u) {
        u32 otype = 0xFFu;
        if (read_main32(over + 4u, &otype)) out->overlay_state = otype;
    }
    if (read_main32(STATE_PENDING_0, &pending) && pending != 0u) {
        out->transition_busy = true;
    }
    if (out->overlay_state == OVERLAY_LOADING) {
        out->transition_busy = true;
    }
    if (read_main32(SAVE_BASE_ADDR, &cut)) {
        out->in_cutscene = (cut & 1u) != 0u;
    }
    (void)read_main8(SAVE_BASE_ADDR + 0x455Fu, &out->save_percent);
    if (read_main32(UPDATE_COUNTER, &upd)) {
        out->update_count = upd;
    }

    u8 pidx = 0u;
    u32 player = 0u;
    if (read_main8(PLAYER_INDEX_ADDR, &pidx)) {
        (void)read_main8(CAMERA_OBJ_ADDR + 0x208u + (u32)(pidx & 3u), &out->cam_mode);
        u32 cx = 0u, cy = 0u, cz = 0u;
        if (read_main32(CAMERA_OBJ_ADDR + 0x28u, &cx)) out->cam_x = (s32)cx;
        if (read_main32(CAMERA_OBJ_ADDR + 0x2Cu, &cy)) out->cam_y = (s32)cy;
        if (read_main32(CAMERA_OBJ_ADDR + 0x30u, &cz)) out->cam_z = (s32)cz;
        (void)read_main16(CAMERA_OBJ_ADDR + 0x40u, &out->cam_rx);
        (void)read_main16(CAMERA_OBJ_ADDR + 0x42u, &out->cam_ry);

        if (read_main32(PLAYER_TABLE_ADDR + 4u * (u32)(pidx & 3u), &player) &&
            player != 0u) {
            out->player_va = player;
            u8 cid = 0xFFu;
            if (read_main8(player + 0x6BBu, &cid)) out->char_id = cid;
            u8 sc = 0u;
            if (read_main8(player + 0x5D6u, &sc)) out->scripted = sc != 0u;
            u32 px = 0u, py = 0u, pz = 0u;
            if (read_main32(player + 0xB0u, &px)) out->pos_x = (s32)px;
            if (read_main32(player + 0xB4u, &py)) out->pos_y = (s32)py;
            if (read_main32(player + 0xB8u, &pz)) out->pos_z = (s32)pz;
            u16 hp = 0u, max_hp = 0u;
            if (read_main16(player + 0x6B6u, &hp)) out->hp = (s16)hp;
            if (read_main16(player + 0x6B8u, &max_hp)) out->max_hp = (s16)max_hp;
        }
    }
}

const char *ds_debug_slot_name(u32 slot) {
    return slot < DS_DEBUG_SLOT_COUNT ? g_slots[slot].name : "Unknown";
}

const char *ds_debug_slot_kind(u32 slot) {
    return slot < DS_DEBUG_SLOT_COUNT ? g_slots[slot].kind : "unknown";
}
