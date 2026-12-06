#include "ds_debug.h"
#include "ds_mem.h"

#include <string.h>

enum {
    STATE_MGR_BASE    = 0x02102900u,
    STATE_MGR_OVER    = 0x02102904u,
    STATE_PENDING_0   = 0x02102948u,
    UPDATE_COUNTER    = 0x02102988u,
    CUT_FLAG_ADDR     = 0x02104D90u,
    PLAYER_INDEX_ADDR = 0x02102822u,
    PLAYER_TABLE_ADDR = 0x02109358u,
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
static u16 g_buttons;
static int g_pending_warp = -1;
static ds_debug_warp_fn g_warp_executor;

static bool read_main32(ds_ptr va, u32 *out) {
    if (!g_ds_mem.main_ram || va < DS_MAIN_RAM_BASE ||
        va > DS_MAIN_RAM_BASE + DS_MAIN_RAM_SIZE - 4u) {
        return false;
    }
    const u8 *p = g_ds_mem.main_ram + (va - DS_MAIN_RAM_BASE);
    *out = (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24);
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

static bool read_main8(ds_ptr va, u8 *out) {
    if (!g_ds_mem.main_ram || va < DS_MAIN_RAM_BASE ||
        va >= DS_MAIN_RAM_BASE + DS_MAIN_RAM_SIZE) {
        return false;
    }
    *out = g_ds_mem.main_ram[va - DS_MAIN_RAM_BASE];
    return true;
}

void ds_debug_reset(void) {
    g_move_speed = 1;
    g_god_mode = false;
    g_moon_jump = false;
    g_noclip = false;
    g_buttons = 0u;
    g_pending_warp = -1;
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
        return true;
    }
    return false;
}

void ds_debug_read_status(DsDebugStatus *out) {
    if (!out) return;
    memset(out, 0, sizeof(*out));
    out->base_state = 0xFFu;
    out->level_slot = 0xFFu;
    out->overlay_state = 0xFFu;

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
    if (read_main32(CUT_FLAG_ADDR, &cut)) {
        out->in_cutscene = (cut & 1u) != 0u;
    }
    if (read_main32(UPDATE_COUNTER, &upd)) {
        out->update_count = upd;
    }

    u8 pidx = 0u;
    u32 player = 0u;
    if (read_main8(PLAYER_INDEX_ADDR, &pidx) &&
        read_main32(PLAYER_TABLE_ADDR + 4u * (u32)(pidx & 3u), &player) &&
        player != 0u) {
        out->player_va = player;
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

const char *ds_debug_slot_name(u32 slot) {
    return slot < DS_DEBUG_SLOT_COUNT ? g_slots[slot].name : "Unknown";
}

const char *ds_debug_slot_kind(u32 slot) {
    return slot < DS_DEBUG_SLOT_COUNT ? g_slots[slot].kind : "unknown";
}
