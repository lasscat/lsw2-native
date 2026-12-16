/* Converted from lsw2-cpp (func_0204a938) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x, y, z;
} Vec3;

typedef struct Ang {
    u16 v;
} Ang;

typedef struct Fx {
    s32 v;
} Fx;

typedef struct Rot {
    Ang x, y, z;
} Rot;

/* Partial interface: unknown virtuals retain their observed vtable slots.
 * Declarations only: the original vtable remains in the ROM data. */
typedef struct Entity {
    ds_ptr vtable;
    u8 pad4[4];
    u32 flags;
    u8 padC[0x60 - 0xC];
    Vec3 vel;
    u8 pad6C[0xB0 - 0x6C];
    Vec3 pos;
    u8 padBC[0xC8 - 0xBC];
    Rot rot;
    u8 padCE[2];
    u8 rot_dirty;
    u8 pos_dirty;
    u8 padD2[0xF4 - 0xD2];
    u8 sub[0x2C];
    ds_ptr link;
    u8 pad124[0x1A8 - 0x124];
    u16 field_1a8;
    u8 pad1AA[0x212 - 0x1AA];
    u16 kind;
    u8 pad214[0x5D6 - 0x214];
    u8 busy;
    u8 pad5D7[3];
    u8 player;
    u8 pad5DB[0x6AC - 0x5DB];
    ds_ptr target;
    u8 pad6B0[0x6BA - 0x6B0];
    u8 field_6ba;
} Entity;

typedef struct Msg {
    u8 pad0[4];
    ds_ptr obj;
    u8 pad8[4];
    u8 flags_c;
    u8 state;
    u8 padE[2];
    ds_ptr target;
    u8 field_14;
    s8 field_15;
    u8 pad16[2];
    s32 pitch;
    s32 yaw;
    s32 goal_pitch;
    s32 goal_yaw;
    s32 speed;
    u8 pad2C[0x3C - 0x2C];
    u8 active;
    u8 timer;
    u8 pad3E[2];
    Vec3 pos;
    u8 field_4c;
    u8 field_4d;
} Msg;

typedef struct Globals {
    u8 pad[0x2A];
    u8 field_2a;
} Globals;

typedef struct Cam {
    u8 pad[0x340];
    Vec3 offset;
} Cam;

typedef struct Player {
    u8 pad[4];
    s32 id;
} Player;

typedef struct Session {
    u8 pad[4];
    ds_ptr player;
} Session;

static inline s32 vec_differs(const Vec3 *a, const Vec3 *b) {
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        return 1;
    }
    return 0;
}

static inline void vec_set(Vec3 *dst, const Vec3 *src) {
    if (dst != src) {
        dst->x = src->x;
        dst->y = src->y;
        dst->z = src->z;
    }
}

static inline s32 ang_eq(const Ang *a, Ang b) {
    return a->v == b.v;
}

static inline void ang_set(Ang *a, Ang b) {
    a->v = b.v;
}

static inline s32 rot_eq(const Rot *a, const Rot *b) {
    return ang_eq(&a->x, b->x) && ang_eq(&a->y, b->y) && ang_eq(&a->z, b->z);
}

static inline void rot_set(Rot *a, const Rot *b) {
    ang_set(&a->x, b->x);
    ang_set(&a->y, b->y);
    ang_set(&a->z, b->z);
}

static inline void set_pos(Entity *e, const Vec3 *p) {
    if (vec_differs(&e->pos, p)) {
        vec_set(&e->pos, p);
        e->pos_dirty = 1;
    }
}

static inline void set_vel(Entity *e, const Vec3 *v) {
    vec_set(&e->vel, v);
}

static inline void set_rot_x(Entity *e, Ang a) {
    if (e->rot.x.v != a.v) {
        e->rot.x.v   = a.v;
        e->rot_dirty = 1;
    }
}

static inline void set_rot_y(Entity *e, Ang a) {
    if (e->rot.y.v != a.v) {
        e->rot.y.v   = a.v;
        e->rot_dirty = 1;
    }
}

static inline s32 ang_to_deg(u16 a) {
    return (s32)(((s64)a * 0x1680000 + 0x80000) >> 20);
}

static inline Ang deg_to_ang(s32 d) {
    Ang a;
    a.v = (u16)(((s64)d * 0xB60B60B60BLL + 0x80000000000LL) >> 44);
    return a;
}

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32)(((s64)a * b + 0x800) >> 12);
}

static inline s32 fx_val(const Fx *f) {
    return f->v;
}

static inline s32 fx_scale(s32 a, Fx s) {
    return fx_mul(a, fx_val(&s));
}

static inline Fx to_fx(s32 v) {
    Fx f;
    f.v = v;
    return f;
}

static inline s32 fx_sqrt(Fx a) {
    return FX_Sqrt(a.v);
}

static inline s32 length_precheck(s32 value) {
    Fx length = to_fx(value);
    return fx_sqrt(length);
}

static inline s32 length_for_normalize(s32 value) {
    return fx_sqrt(to_fx(value));
}

static inline Fx reciprocal_length(s32 length) {
    return to_fx(FX_Div(0x1000, length));
}

static inline Fx speed_value(s32 value) {
    return to_fx(value);
}

static inline Fx speed_factor(s32 value) {
    return speed_value(value);
}

static inline s32 scale_component(s32 value, Fx factor) {
    return fx_scale(value, factor);
}

static inline void normalize_delta(s32 *dx, s32 *dy, s32 sq) {
    s32 len = length_for_normalize(sq);
    if (len > 0) {
        Fx inv = reciprocal_length(len);
        *dx    = fx_scale(*dx, inv);
        *dy    = fx_scale(*dy, inv);
    } else {
        *dy = *dx = 0;
    }
}

static inline void scale_delta(s32 *dx, s32 *dy, s32 speed) {
    Fx spd = speed_factor(speed);
    *dx    = scale_component(*dx, spd);
    *dy    = fx_scale(*dy, spd);
}

static inline void apply_speed(s32 *dx, s32 *dy, s32 speed) {
    scale_delta(dx, dy, speed);
}

static inline u32 pressed(const Entity *e, s32 mask) {
    return game_input_is_held((s32)DS_ADDR(data_021027f8), mask, e->player);
}

static inline s32 player_id(void) {
    ds_ptr p_va = DS_GLOBAL(Session, data_02102900).player;
    if (p_va != 0u) {
        return DS_PTR(const Player, p_va)->id;
    }
    return 0;
}

static inline void cam_set_offset(const Vec3 *v) {
    Cam *cam = DS_PTR(Cam, game_camera_get());
    vec_set(&cam->offset, v);
}

static inline void set_rot_x_deg(Entity *e, s32 d) {
    set_rot_x(e, deg_to_ang(d));
}

static inline void set_rot_y_deg(Entity *e, s32 d) {
    set_rot_y(e, deg_to_ang(d));
}

static inline s32 len_sq2(s32 x, s32 y) {
    return fx_mul(x, x) + fx_mul(y, y);
}

void func_0204a938(ds_ptr arg0_va) {
    Msg *arg0 = (arg0_va != 0u) ? DS_PTR(Msg, arg0_va) : NULL;
    Vec3 zero;
    Vec3 *src;
    ds_ptr obj_va;
    Entity *obj;
    Entity *tgt_init;
    s32 accel;
    s32 dx;
    s32 dy;
    s32 pitch;
    s32 yaw;
    s32 goal_pitch;
    s32 goal_yaw;

    tgt_init = (arg0->target != 0u) ? DS_PTR(Entity, arg0->target) : NULL;
    obj_va   = arg0->obj;
    obj      = DS_PTR(Entity, obj_va);
    if ((tgt_init != NULL && (tgt_init->flags & 2u)) || (obj->flags & 0x802u)) {
        func_0204b29c(arg0_va);
        return;
    }
    switch (arg0->state) {
        case 0:
            if (obj->target != 0u) {
                arg0->target = obj->target;
            } else {
                arg0->flags_c |= 1u;
                return;
            }
            game_actor_clear_slot_flag((s32)obj_va, 5);
            game_actor_clear_slot_flag((s32)obj_va, 4);
            obj->field_6ba = 1;
            obj->flags |= 0x800000u;
            obj->flags |= 0x2000000u;
            obj->flags |= 0x2000u;
            arg0->state = 1;
            src         = &obj->pos;
            vec_set(&arg0->pos, src);
            {
                ds_ptr tgt_va = arg0->target;
                Entity *tgt   = DS_PTR(Entity, tgt_va);
                set_pos(obj, &tgt->pos);
                if (!rot_eq(&tgt->rot, &obj->rot)) {
                    rot_set(&obj->rot, &tgt->rot);
                    obj->rot_dirty = 1;
                }
            }
            DS_VCALL(obj_va, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj_va, 0x6C, 1, 1, 0);
            zero.x = 0;
            zero.y = 0;
            zero.z = 0;
            src    = &zero;
            set_vel(obj, src);
            arg0->field_4d = (u8)player_id();
            arg0->field_4c = func_020aae08((s32)game_camera_get(), DS_GLOBAL(Globals, data_021027f8).field_2a);
            if (obj->player == DS_GLOBAL(Globals, data_021027f8).field_2a) {
                if (DS_GLOBAL(u32, data_027e02a8) & 0x40u) {
                    ds_ptr mark   = ds_stack_mark();
                    ds_ptr buf_va = ds_stack_alloc(28u);
                    DS_PTR(u8, buf_va)[0] = DS_GLOBAL(Globals, data_021027f8).field_2a;
                    func_020b04f0(DS_ADDR(data_0210794c), 0x44u, buf_va, 0xFFu);
                    ds_stack_restore(mark);
                }
                func_020a99bc(game_camera_get(), 10u);
                switch (DS_PTR(const Entity, arg0->target)->kind) {
                    case 0x166: {
                        Vec3 off;
                        off.x = 0;
                        off.y = 0xA000;
                        off.z = -0xC000;
                        src   = &off;
                        cam_set_offset(src);
                        break;
                    }
                    case 0x5D:
                    case 0x68: {
                        Vec3 off;
                        off.x = 0;
                        off.y = 0xF000;
                        off.z = -0x12000;
                        src   = &off;
                        cam_set_offset(src);
                        break;
                    }
                    default: {
                        Vec3 off;
                        off.x = 0x7000;
                        off.y = 0x14000;
                        off.z = -0x18000;
                        src   = &off;
                        cam_set_offset(src);
                        break;
                    }
                }
            }
            {
                const Entity *tgt = DS_PTR(const Entity, arg0->target);
                s32 x             = ang_to_deg(tgt->rot.x.v);
                s32 y             = ang_to_deg(tgt->rot.y.v);
                arg0->pitch       = y;
                arg0->yaw         = x;
            }
            {
                const Entity *tgt = DS_PTR(const Entity, arg0->target);
                s32 x             = ang_to_deg(tgt->rot.x.v);
                s32 y             = ang_to_deg(tgt->rot.y.v);
                arg0->goal_pitch  = y;
                arg0->goal_yaw    = x;
            }
            arg0->speed = 0;
            {
                u16 tkind = DS_PTR(const Entity, arg0->target)->kind;
                if (tkind == 0xD6u || tkind == 0x166u) {
                    arg0->field_14 = 1;
                    arg0->field_15 = 2;
                    DS_VCALL(obj_va, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj_va, 0x6C, 1, 1, 0);
                } else if (tkind == 0x5Du || tkind == 0x68u) {
                    arg0->field_14 = 3;
                    arg0->field_15 = -1;
                    DS_VCALL(obj_va, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj_va, 0x6D, 1, 1, 0);
                }
            }
            {
                Vec3 zero2;
                zero2.x = 0;
                zero2.y = 0;
                zero2.z = 0;
                src     = &zero2;
                set_vel(obj, src);
            }
            {
                Entity *tgt = DS_PTR(Entity, arg0->target);
                tgt->field_1a8 &= (u16)~0xCu;
                tgt->link = arg0_va;
            }
            func_020c3c34(arg0->target + 0xF4u, (s32)DS_ADDR(func_0204bd88), 0, 6, 2);
            return;
        case 1:
            break;
        default:
            return;
    }
    if (pressed(obj, 0xF0) && obj->busy == 0) {
        u16 tkind = DS_PTR(const Entity, arg0->target)->kind;
        arg0->active = 1;
        if (pressed(obj, 0x40) && !(tkind == 0x5Du || tkind == 0x68u)) {
            arg0->goal_yaw += 0x4000;
        } else if (pressed(obj, 0x80) && !(tkind == 0x5Du || tkind == 0x68u)) {
            arg0->goal_yaw -= 0x4000;
        }
        if (pressed(obj, 0x20)) {
            arg0->goal_pitch += 0x4000;
        } else if (pressed(obj, 0x10)) {
            arg0->goal_pitch -= 0x4000;
        }
        if (arg0->goal_yaw < -0x19000) {
            arg0->goal_yaw = -0x19000;
        }
        if (arg0->goal_yaw > 0x22000) {
            arg0->goal_yaw = 0x22000;
        }
    } else if (arg0->active) {
        arg0->active     = 0;
        arg0->goal_pitch = arg0->pitch;
        arg0->goal_yaw   = arg0->yaw;
    }
    goal_yaw   = arg0->goal_yaw;
    yaw        = arg0->yaw;
    goal_pitch = arg0->goal_pitch;
    pitch      = arg0->pitch;
    dx         = goal_pitch;
    dy         = goal_yaw - yaw;
    dx -= pitch;
    {
        ds_ptr mark     = ds_stack_mark();
        ds_ptr accel_va = ds_stack_alloc(4u);
        func_02007f24(accel_va, 0.5);
        accel = *DS_PTR(const s32, accel_va);
        ds_stack_restore(mark);
    }
    arg0->speed += accel;
    if (arg0->speed > 0x3000) {
        arg0->speed = 0x3000;
    }
    if (length_precheck(len_sq2(dx, goal_yaw - yaw)) > arg0->speed) {
        normalize_delta(&dx, &dy, fx_mul(dx, dx) + fx_mul(goal_yaw - yaw, goal_yaw - yaw));
        apply_speed(&dx, &dy, arg0->speed);
    } else {
        arg0->speed = 0;
    }
    pitch       = arg0->pitch;
    yaw         = arg0->yaw;
    arg0->pitch = pitch + dx;
    arg0->yaw   = yaw + dy;
    set_rot_y_deg(obj, arg0->pitch);
    set_rot_x_deg(obj, arg0->yaw);
    if (arg0->timer != 0) {
        arg0->timer--;
    }
    if (pressed(obj, 0x800) && arg0->timer == 0 && obj->busy == 0) {
        func_0204b4b8(arg0_va, obj_va);
    }
    if (pressed(obj, 2) && obj->busy == 0) {
        func_0204b29c(arg0_va);
    }
    if (DS_PTR(const Entity, arg0->target)->kind != 0x166u) {
        return;
    }
    set_rot_x_deg(obj, 0);
}
