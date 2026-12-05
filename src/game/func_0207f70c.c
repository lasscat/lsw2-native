/* Converted from lsw2-cpp (func_0207f70c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} WordArg;

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    u8 pad0[8];
    u32 flags;
    u8 pad1[0x60 - 0xC];
    Vec3 vel; /* name guessed from callers */} Ent;

typedef struct {
    u8 pad0[4];
    ds_ptr ent;
    s32 path_id;
    u8 pad1[8];
    u32 point_idx;
    s32 arg0;
    s32 arg1;
    u16 timer; /* name guessed from callers */
    u16 pad3;
    u8 no_path; /* set by func_0207f6b8 when path_id == -1 */
    u8 pad4[3];
    Vec3 target; /* waypoint position, filled by func_0207f890 */
    Vec3 step;   /* target minus entity position, from func_0207f890 */} PathFollower;

typedef struct {
    u8 pad0[0x34];
    ds_ptr table;} Sub;

typedef struct {
    u8 pad0[4];
    ds_ptr sub;} Mid;

typedef struct {
    u8 pad0[0x38C];
    ds_ptr mid;} Game;

typedef struct {
    u8 pad0[0x68];
    ds_ptr game;} Globals;

typedef struct {
    u8 pad[6];
    u8 flag;} PathPoint;

enum {
    ENT_FLAG_REMOVED = 0x2, /* name guessed from use */
    ARRIVE_RADIUS    = 0x2000,
};

/* Path-follow step: at each waypoint advance to the next one; returns 1 when the path is finished. */
s32 func_0207f70c(ds_ptr s_va) {
    PathFollower *s = (s_va != 0u) ? DS_PTR(PathFollower, s_va) : NULL;
    Globals *g = DS_PTR(Globals, DS_ADDR(data_0210930c));
    Game *game = DS_PTR(Game, g->game);
    Mid *mid = DS_PTR(Mid, game->mid);
    Sub *sub = DS_PTR(Sub, mid->sub);
    ds_ptr ent;
    s32 arrived;
    Vec3 *dst;
    WordArg radius;
    PathPoint *point;

    ent = s->ent;
    if (ent == 0u || (DS_FIELD_R(u32, ent, 0x8) & ENT_FLAG_REMOVED) == ENT_FLAG_REMOVED) {
        s->ent = 0u;
        func_02090584(g->game, s->arg0, s->arg1);
        return 1;
    }
    radius.v = ARRIVE_RADIUS;
    arrived  = 1;
    if (func_0200aef8((u32)ent + 0xB0, ds_host_to_va(&s->target), radius.v) == 0) {
        s->timer--;
        if (s->timer != 0) {
            arrived = 0;
        }
    }
    if (arrived != 0) {
        if (s->no_path != 0 || ++s->point_idx >= func_02067b18((u32)sub->table + (u32)s->path_id * 8)) {
            dst = DS_PTR(Vec3, (u32)ent + 0x60);
            if (ds_host_to_va(dst) != DS_ADDR(data_020ff9b4)) {
                dst->x = DS_GLOBAL(Vec3, data_020ff9b4).x;
                dst->y = DS_GLOBAL(Vec3, data_020ff9b4).y;
                dst->z = DS_GLOBAL(Vec3, data_020ff9b4).z;
            }
            func_02090584(g->game, s->arg0, s->arg1);
            return 1;
        }
        point = DS_PTR(PathPoint, func_02090688(g->game, s->path_id, s->point_idx));
        if (point->flag != 0) {
            func_020675d8(ds_host_to_va(sub) + 0x28, point->flag);
        }
        func_0207f890(s_va);
    }
    dst = DS_PTR(Vec3, (u32)ent + 0x60);
    if (dst != &s->step) {
        dst->x = s->step.x;
        dst->y = s->step.y;
        dst->z = s->step.z;
    }
    return 0;
}
