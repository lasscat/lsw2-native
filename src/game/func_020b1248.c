/* Converted from lsw2-cpp (func_020b1248) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Partial interface: unknown virtuals keep the observed slot positions.
 * Declarations only: the vtable stays in the ROM data. */

typedef s32 BOOL;

typedef struct {
    s32 x, y, z;
} Vec3;

typedef struct {
    u16 v;
} Ang;

typedef struct {
    Ang x, y, z, w;
} Rot;

typedef struct {
    s16 x, y, z;
} Rot16;

typedef struct {
    s32 mtx[9];
    Vec3 pos;
    Vec3 scale;
    Rot16 rot;
    u8 pad42[2];
    u8 f44;
    u8 f45;
} Xform;

typedef struct {
    u8 len;
    u8 type;
    u16 value;
    union {
        u8 b[0x24];
        s8 sb[0x24];
        u16 h[0x12];
        s32 w[9];
        Vec3 v;
        struct {
            s32 id;
            Vec3 v;
        } idv;
        struct {
            u16 h[3][5];
            u8 b[3];
        } slots;
        struct {
            u8 pad[6];
            Ang a;
        } ang;
    } u;
} Record;

typedef struct Sub {
    u8 pad0[0xe];
    u8 fe;
} Sub;

typedef struct Ent {
    ds_ptr vt;
    u8 pad4[4];
    u32 flags;
    u16 mode;
    u8 padE[0x40 - 0xe];
    u8 f40;
    u8 pad41[0xb0 - 0x41];
    Vec3 pos;
    u8 padBC[0xc8 - 0xbc];
    Rot rot;
    u8 rot_dirty;
    u8 pos_dirty;
    u8 padD2[0x5e0 - 0xd2];
    u8 list[0x18];
    ds_ptr f5f8;
    u8 pad5fc[0x6a0 - 0x5fc];
    Vec3 f6a0;
} Ent;

typedef struct Hero {
    ds_ptr vt;
    u8 pad4[0x60 - 4];
    Vec3 f60;
    u8 pad6c[0x6bb - 0x6c];
    u8 f6bb;
} Hero;

typedef struct {
    u8 pad0[0x28];
    u8 part[4];
} Cam;

typedef struct {
    u8 pad0[4];
    ds_ptr cam;
} Scene;

typedef struct {
    u8 pad0[0x38c];
    ds_ptr scene;
} World;

typedef struct {
    u8 pad0[0x4c];
    ds_ptr hero[2];
    u8 pad54[0x68 - 0x54];
    ds_ptr world;
} Globals;

typedef struct {
    u8 pad0[4];
    s32 kind;
    u8 pad8[0x28 - 8];
    u8 f28[4]; /* Size unknown: only its address is passed on (cases 64, 65). */
} Node;

typedef struct {
    ds_ptr f0;
    ds_ptr f4;
    u8 pad8[0x28 - 8];
    s32 f28;
    u8 pad2c[0x58 - 0x2c];
    s32 f58;
} Pres;

typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7;
    s32 f8;
    u8 fc;
    u8 padD[3];
    ds_ptr f10;
    u8 pad14[0x3c - 0x14];
    u32 f3c;
    u8 f40;
    s8 f41;
    u8 f42;
    u8 pad43;
    Vec3 pos;
    u8 f50;
} Sess;

typedef struct {
    u8 pad0[0x29];
    u8 count;
    u8 local_id;
} Cfg;

typedef struct {
    u16 level;
    u16 bars[5];
    u8 padC[0x1a - 0xc];
    u8 f1a;
    u8 f1b;
    u8 pad1c[0x40 - 0x1c];
} Hud;

typedef struct {
    u16 h[5];
    u8 b;
    u8 pad;
} Slot;

typedef struct {
    u8 pad0[6];
    u8 f6;
} Menu;

typedef struct {
    u32 flag0 : 1;
    u32 rest : 31;
    u8 pad4[0x50 - 4];
    u8 f50;
    s8 f51;
    u8 pad52[0x2248 - 0x52];
    Hud hud[4];
    u8 pad2348[0x28d1 - 0x2348];
    u8 f28d1;
    u8 f28d2;
    u8 f28d3;
    u8 pad28d4[0x2ad0 - 0x28d4];
    ds_ptr f2ad0;
    u8 pad2ad4[0x2bb8 - 0x2ad4];
    ds_ptr menu;
    u8 pad2bbc[0x443e - 0x2bbc];
    Slot slots[4][3];
} Data;

typedef struct {
    u16 kind;
    u8 pad2[0xe];
    u8 f10;
    u8 pad11[7];
} Params;

typedef struct {
    u32 id;
    u16 name[10];
    u8 pad18[0x5c - 0x18];
} NameMsg;

typedef struct {
    u8 month;
    u8 day;
} OSBirthday;

typedef struct {
    u8 language;
    u8 favoriteColor;
    OSBirthday birthday;
    u16 nickName[10];
    u16 nickNameLength;
    u16 comment[26];
    u16 commentLength;
} OSOwnerInfo;

static inline s32 node_kind(ds_ptr n_va) {
    return (n_va != 0u) ? DS_PTR(const Node, n_va)->kind : 0;
}

static inline void node_cmd(ds_ptr node_va, u8 type, ds_ptr arg_va) {
    s32 k = node_kind(node_va);
    if (k == 0x28) {
        switch (type) {
            case 2:
            case 3:
            case 6:
                func_0207376c(node_va, type, arg_va);
                break;
            case 4:
                func_0207375c(node_va);
                break;
            case 9:
                break;
        }
    } else if (k == 0x29) {
        switch (type) {
            case 2:
            case 3:
                func_02099ba0(node_va, type, arg_va);
                break;
            case 4:
                func_02099334(node_va);
                break;
            case 9:
                func_02099ba0(node_va, type, arg_va);
                break;
        }
    } else if (k == 0x36) {
        switch (type) {
            case 3:
                func_0209e6f4(node_va, type, arg_va);
                break;
        }
    }
}

static inline s32 vec_ne(const Vec3 *a, const Vec3 *b) {
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        return 1;
    }
    return 0;
}

static inline u32 ent_flags(const Ent *e) {
    return e->flags;
}

static inline void vec_make(Vec3 *d, s32 x, s32 y, s32 z) {
    d->x = x;
    d->y = y;
    d->z = z;
}

static inline void xform_at(ds_ptr xf_va, ds_ptr q_va) {
    ds_ptr mark     = ds_stack_mark();
    ds_ptr pos_va   = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr rot_va   = ds_stack_alloc((u32)sizeof(Rot));
    ds_ptr scale_va = ds_stack_alloc((u32)sizeof(Vec3));
    Vec3 *scale     = DS_PTR(Vec3, scale_va);
    Rot *rot        = DS_PTR(Rot, rot_va);
    const s16 *d    = DS_PTR(const s16, *DS_PTR(const ds_ptr, q_va));
    scale->x        = 0x1000;
    scale->y        = 0x1000;
    scale->z        = 0x1000;
    rot->x.v        = 0;
    rot->y.v        = 0;
    rot->z.v        = 0;
    vec_make(DS_PTR(Vec3, pos_va), (s32)d[0] << 12, (s32)d[1] << 12, (s32)d[2] << 12);
    func_020accac(xf_va, pos_va, rot_va, scale_va);
    ds_stack_restore(mark);
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline const Vec3 *ent_pos(const Ent *e) {
    return &e->pos;
}

static inline void ent_set_pos(Ent *e, const Vec3 *p) {
    if (vec_ne(&e->pos, p)) {
        vec_set(&e->pos, p);
        e->pos_dirty = 1;
    }
}

static inline s32 ang_eq_p(const Ang *a, const Ang *b) {
    return a->v == b->v;
}

static inline s32 ang_eq(const Ang *a, Ang b) {
    return ang_eq_p(a, &b);
}

static inline void ang_assign(Ang *d, Ang s) {
    d->v = s.v;
}

static inline void ent_set_rot(Ent *e, const Rot *r) {
    s32 same = ang_eq(&r->x, e->rot.x) && ang_eq(&r->y, e->rot.y) && ang_eq(&r->z, e->rot.z);
    if (!same) {
        ang_assign(&e->rot.x, r->x);
        ang_assign(&e->rot.y, r->y);
        ang_assign(&e->rot.z, r->z);
        e->rot_dirty = 1;
    }
}

static inline void ent_set_roty(Ent *e, Ang a) {
    if (!ang_eq(&e->rot.y, a)) {
        ang_assign(&e->rot.y, a);
        e->rot_dirty = 1;
    }
}

static inline u16 fx_to_ang(s32 v) {
    return (u16)(((s64)v * 0x28BE60DB9391LL + 0x80000000000LL) >> 44);
}

static inline void ent_place(Ent *e, ds_ptr q_va, Vec3 *t, Rot *r) {
    const s16 *d = DS_PTR(const s16, *DS_PTR(const ds_ptr, q_va));
    s32 same;
    vec_make(t, (s32)d[0] << 12, (s32)d[1] << 12, (s32)d[2] << 12);
    ent_set_pos(e, t);
    r->x.v = 0;
    r->y.v = fx_to_ang(d[3]);
    r->z.v = 0;
    same   = ang_eq(&r->x, e->rot.x) && ang_eq(&r->y, e->rot.y) && ang_eq(&r->z, e->rot.z);
    if (!same) {
        ang_assign(&e->rot.x, r->x);
        ang_assign(&e->rot.y, r->y);
        ang_assign(&e->rot.z, r->z);
        e->rot_dirty = 1;
    }
}

static inline void xform_init(Xform *t) {
    t->pos.x   = 0;
    t->pos.y   = 0;
    t->pos.z   = 0;
    t->scale.x = 0x1000;
    t->scale.y = 0x1000;
    t->scale.z = 0x1000;
    t->rot.x   = 0;
    t->rot.y   = 0;
    t->rot.z   = 0;
    t->f44     = 1;
    t->f45     = 1;
}

static inline void xform_make(ds_ptr xf_va, ds_ptr pos_va) {
    ds_ptr mark     = ds_stack_mark();
    ds_ptr scale_va = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr rot_va   = ds_stack_alloc((u32)sizeof(Rot));
    Vec3 *scale     = DS_PTR(Vec3, scale_va);
    Rot *rot        = DS_PTR(Rot, rot_va);
    scale->x        = 0x1000;
    scale->y        = 0x1000;
    scale->z        = 0x1000;
    rot->x.v        = 0;
    rot->y.v        = 0;
    rot->z.v        = 0;
    func_020accac(xf_va, pos_va, rot_va, scale_va);
    ds_stack_restore(mark);
}

static inline BOOL is_remote(u8 idx) {
    return idx != 0 && idx != DS_GLOBAL(Cfg, data_021027f8).local_id;
}

void func_020b1248(ds_ptr mgr, ds_ptr rec_va, u8 idx) {
    Record *rec      = (rec_va != 0u) ? DS_PTR(Record, rec_va) : NULL;
    ds_ptr *ents     = DS_PTR(ds_ptr, DS_ADDR(data_02109358));
    u8 *cam_slots    = DS_PTR(u8, DS_ADDR(data_021090d0));
    const u16 *snds  = DS_PTR(const u16, DS_ADDR(data_020f79c0));
    u8 type;
    ds_ptr e_va;
    ds_ptr e2_va;
    ds_ptr o_va;
    Ent *e;
    ds_ptr q_va;
    ds_ptr p_va;
    Sess *m;
    s8 slot;
    u8 i;
    u8 j;
    u32 k;
    u32 n;
    Vec3 v28;
    Vec3 v29;
    Vec3 v30;
    Vec3 v56;
    Vec3 t15;
    Vec3 t30;
    Rot r15;
    Rot r30;

    type = rec->type;
    switch (type) {
        case 5: {
            ds_ptr vobj_va = DS_GLOBAL(ds_ptr, data_021092f4);
            if (DS_VCALL(vobj_va, 0x1cu, s32 (*)(ds_ptr), vobj_va) == 0 && idx == 1) {
                if (node_kind(DS_GLOBAL(Pres, data_02102900).f4) == 0x28) {
                    func_02073604(DS_GLOBAL(Pres, data_02102900).f4);
                    func_020b04f0(DS_ADDR(data_0210794c), 5u, 0u, 0xffu);
                }
            } else if (idx == 0) {
                func_02073604(DS_GLOBAL(Pres, data_02102900).f4);
            }
            break;
        }
        case 2:
        case 3:
        case 4:
        case 6:
        case 9:
            node_cmd(DS_GLOBAL(Pres, data_02102900).f4, type, rec_va + 4u);
            break;
        case 7:
            game_party_swap_slot_character(DS_ADDR(data_0210930c), rec->u.b[2], (s32)rec->u.h[0]);
            e_va = ents[rec->u.b[2]];
            if (DS_PTR(const Ent, e_va)->f40 == 0) {
                func_02004b78(e_va, 0xd);
            }
            break;
        case 8:
            game_state_request_transition((s32)DS_ADDR(data_02102900), 4, 0, 9, rec->u.b[0], rec->u.b[1]);
            game_state_request_transition((s32)DS_ADDR(data_02102900), 0x30, 1, 0, 0, 0);
            break;
        case 10:
            func_02062a40((s32)rec->u.h[2]);
            func_02072cf4((s32)rec->u.b[6]);
            break;
        case 11:
            func_02072bc8();
            game_state_request_transition((s32)DS_ADDR(data_02102900), 4, 0, 0x11, 0xe, 0);
            game_state_request_transition((s32)DS_ADDR(data_02102900), 0x30, 1, 0, 0, 0);
            game_input_set_player_count(DS_ADDR(data_021027f8), 1);
            break;
        case 12:
            func_02072bc8();
            game_state_request_transition((s32)DS_ADDR(data_02102900), 4, 0, 0x11, 9, 0);
            game_state_request_transition((s32)DS_ADDR(data_02102900), 0x30, 1, 0, 0, 0);
            game_input_set_player_count(DS_ADDR(data_021027f8), 1);
            break;
        case 13: {
            ds_ptr s_va = DS_GLOBAL(Data, data_02104d90).f2ad0;
            game_state_request_transition((s32)DS_ADDR(data_02102900), 4, 0, 0xf, DS_PTR(const Sess, s_va)->f40, 0);
            game_state_request_transition((s32)DS_ADDR(data_02102900), 0x2a, 1, 0, 0, 0);
            func_0209b6e4(s_va);
            break;
        }
        case 14:
            func_020b2f80(mgr, rec_va);
            break;
        case 15: {
            ds_ptr world_va = DS_GLOBAL(Globals, data_0210930c).world;
            ds_ptr scene_va = DS_PTR(const World, world_va)->scene;
            func_020a3458(game_camera_get(), 1);
            e_va = ents[rec->u.b[1]];
            e    = DS_PTR(Ent, e_va);
            q_va = func_02066ff0(scene_va, rec->u.b[0], 0u);
            ent_place(e, q_va, &t15, &r15);
            if (rec->u.b[1] != DS_PTR(const Sess, DS_GLOBAL(Data, data_02104d90).f2ad0)->f41) {
                break;
            }
            e2_va = func_020931b0((s32)DS_ADDR(data_0210930c), 0x17);
            ent_set_pos(DS_PTR(Ent, e2_va), ent_pos(e));
            ent_set_rot(DS_PTR(Ent, e2_va), &e->rot);
            break;
        }
        case 16: {
            ds_ptr mark      = ds_stack_mark();
            ds_ptr params_va = ds_stack_alloc((u32)sizeof(Params));
            Params *params   = DS_PTR(Params, params_va);
            e_va = func_0200fdd8((u32)rec->u.w[0]);
            e    = DS_PTR(Ent, e_va);
            func_020370ec(params_va);
            params->kind = 0x6bu;
            params->f10  = 1u;
            ent_set_roty(e, rec->u.ang.a);
            p_va = func_0205e80c(0x10u, 1u, 4);
            if (p_va != 0u) {
                func_020363f4(p_va, (s32)e_va, rec->u.sb[4]);
            }
            func_0202c1a8((s32)(e_va + 0x5e0u), (s32)p_va);
            p_va = func_0205e80c(0x28u, 1u, 4);
            if (p_va != 0u) {
                func_02037128(p_va, (s32)e_va, params_va);
            }
            func_0202c1a8((s32)(e_va + 0x5e0u), (s32)p_va);
            ds_stack_restore(mark);
            break;
        }
        case 17:
            e_va = func_0200fdd8((u32)rec->u.w[0]);
            e    = DS_PTR(Ent, e_va);
            ent_set_roty(e, rec->u.ang.a);
            p_va = func_0205e80c(0x10u, 1u, 4);
            if (p_va != 0u) {
                func_020363f4(p_va, (s32)e_va, rec->u.sb[4]);
            }
            func_0202c1a8((s32)(e_va + 0x5e0u), (s32)p_va);
            break;
        case 18: {
            ds_ptr s_va = DS_GLOBAL(Data, data_02104d90).f2ad0;
            m           = DS_PTR(Sess, s_va);
            if (m->f50 == 0) {
                break;
            }
            m->f50 = 0;
            if (m->f10 != 0u) {
                func_0209d150(m->f10, (s32)(u8)(m->f3c / 60u));
            }
            {
                ds_ptr vobj_va = DS_GLOBAL(ds_ptr, data_021092f4);
                DS_VCALL(vobj_va, 0x18u, void (*)(ds_ptr, s32), vobj_va, 0);
            }
            game_state_request_transition((s32)DS_ADDR(data_02102900), 0x2c, 1, 0, 0, 0);
            game_state_request_transition((s32)DS_ADDR(data_02102900), 0x2b, 0, 0, 0, 0);
            break;
        }
        case 19: {
            ds_ptr mark    = ds_stack_mark();
            ds_ptr info_va = ds_stack_alloc((u32)sizeof(OSOwnerInfo));
            ds_ptr msg_va  = ds_stack_alloc((u32)sizeof(NameMsg));
            const OSOwnerInfo *info;
            NameMsg *msg;
            ds_ptr vobj_va = DS_GLOBAL(ds_ptr, data_021092f4);
            if (node_kind(DS_GLOBAL(Pres, data_02102900).f4) == 0x22) {
                game_state_request_transition((s32)DS_ADDR(data_02102900), 0x27, 1, 0, 0, 0);
                game_state_request_transition((s32)DS_ADDR(data_02102900), 0xf, 0, 0, 0, 0);
            }
            func_020730d0(rec->u.b[1]);
            func_02073054(rec->u.b[0]);
            game_input_set_player_count(DS_ADDR(data_021027f8), (s8)rec->u.b[0]);
            OS_GetOwnerInfo(info_va);
            info = DS_PTR(const OSOwnerInfo, info_va);
            msg  = DS_PTR(NameMsg, msg_va);
            for (i = 0; i < info->nickNameLength; i++) {
                msg->name[i] = info->nickName[i];
            }
            for (; i < 10; i++) {
                msg->name[i] = 0;
            }
            msg->id = (u32)DS_VCALL(vobj_va, 0x1cu, s32 (*)(ds_ptr), vobj_va);
            func_020b04f0(DS_ADDR(data_0210794c), 0x14u, msg_va, (u8)sizeof(NameMsg));
            ds_stack_restore(mark);
            break;
        }
        case 20:
            func_0209bcf8((s32)DS_GLOBAL(Data, data_02104d90).f2ad0, idx, (s32)(rec_va + 8u));
            break;
        case 61:
            for (j = 0; j < 3; j++) {
                for (i = 0; i < 5; i++) {
                    DS_GLOBAL(Data, data_02104d90).slots[idx][j].h[i] = rec->u.slots.h[j][i];
                }
                DS_GLOBAL(Data, data_02104d90).slots[idx][j].b = rec->u.slots.b[j];
            }
            break;
        case 67:
            for (k = 0; k < 12; k++) {
                if (rec->u.b[k] != 100) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), rec->u.b[k]);
                }
            }
            break;
        case 62:
            func_020a3458(game_camera_get(), 1);
            break;
        case 63:
            func_0208fa1c(DS_GLOBAL(Globals, data_0210930c).world, 0, (s8)rec->u.b[1], (s16)rec->u.b[0]);
            break;
        case 21: {
            ds_ptr vobj_va = DS_GLOBAL(ds_ptr, data_021092f4);
            func_02093c6c((s32)DS_ADDR(data_0210930c), 0);
            if (DS_VCALL(vobj_va, 0x1cu, s32 (*)(ds_ptr), vobj_va) == 0) {
                func_02088b84(DS_ADDR(data_02104df4), game_world_get_level_id(DS_ADDR(data_0210930c)));
                game_state_request_transition((s32)DS_ADDR(data_02102900), 4, 0, 0xe, game_world_get_level_id(DS_ADDR(data_0210930c)), 0);
                game_state_request_transition((s32)DS_ADDR(data_02102900), DS_GLOBAL(Pres, data_02102900).f28, 1, 0, 0, 0);
            } else {
                game_state_request_transition((s32)DS_ADDR(data_02102900), 4, 0, 0x11, 0xe, 0);
                game_state_request_transition((s32)DS_ADDR(data_02102900), DS_GLOBAL(Pres, data_02102900).f28, 1, 0, 0, 0);
            }
            if (DS_GLOBAL(Cfg, data_021027f8).local_id == 0) {
                func_020b111c(DS_GLOBAL(Data, data_02104d90).menu, is_remote(idx));
            } else {
                func_02072bc8();
            }
            break;
        }
        case 22:
        case 23:
        case 24:
            e_va = func_0200fdd8((u32)rec->u.w[0]);
            if (e_va == 0u) {
                break;
            }
            e = DS_PTR(Ent, e_va);
            if ((ent_flags(e) & 2u) == 2u || (ent_flags(e) & 0x800u) == 0x800u) {
                break;
            }
            if (e->mode & 3u) {
                e->f6a0.x = rec->u.w[1];
                e->f6a0.y = rec->u.w[2];
                e->f6a0.z = rec->u.w[3];
                if (rec->type == 0x18u) {
                    func_02004b78(e_va, 0x29);
                } else if (rec->type == 0x17u) {
                    DS_VCALL(e_va, 0x40u, void (*)(ds_ptr, s32), e_va, 0);
                } else {
                    e->flags |= 2u;
                }
            } else if (rec->type != 0x18u && rec->type != 0x17u) {
                e->flags |= 2u;
            }
            break;
        case 25:
            func_02090124((s32)DS_GLOBAL(Globals, data_0210930c).world, 7, (s32)(rec_va + 4u));
            break;
        case 27:
            p_va = func_02096adc(DS_ADDR(data_0210930c), rec->u.w[0]);
            if (p_va != 0u) {
                func_0209678c((s32)DS_ADDR(data_0210930c), p_va);
            }
            break;
        case 26: {
            ds_ptr world_va = DS_GLOBAL(Globals, data_0210930c).world;
            ds_ptr scene_va = DS_PTR(const World, world_va)->scene;
            ds_ptr cam_va   = DS_PTR(const Scene, scene_va)->cam;
            if (rec->u.h[0] != 0u) {
                func_0206763c(cam_va + 0x28u, rec->u.h[0]);
            }
            if (rec->u.b[2] != 0u) {
                func_020675d8(cam_va + 0x28u, rec->u.b[2]);
            }
            break;
        }
        case 28: {
            ds_ptr mark  = ds_stack_mark();
            ds_ptr xf_va = ds_stack_alloc((u32)sizeof(Xform));
            o_va         = func_0205e80c(0x6f8u, 0u, 4);
            if (o_va != 0u) {
                xform_init(DS_PTR(Xform, xf_va));
                o_va = func_020029c4(o_va, 2, 0x17u, 0, xf_va);
            }
            ds_stack_restore(mark);
            m     = DS_PTR(Sess, DS_GLOBAL(Data, data_02104d90).f2ad0);
            v28.x = 0;
            v28.y = 0;
            v28.z = 0;
            vec_set(&v28, &m->pos);
            ent_set_pos(DS_PTR(Ent, o_va), &v28);
            m->f6  = 1;
            m->f8  = 0;
            m->f42 = 0;
            func_0209bd50((s32)DS_GLOBAL(Data, data_02104d90).f2ad0, -1);
            break;
        }
        case 29: {
            game_state_push_slot(0);
            m    = DS_PTR(Sess, DS_GLOBAL(Data, data_02104d90).f2ad0);
            slot = m->f41;
            if (slot != -1) {
                ds_ptr mark  = ds_stack_mark();
                ds_ptr xf_va = ds_stack_alloc((u32)sizeof(Xform));
                func_02006220(ents[slot], 0u);
                o_va = func_0205e80c(0x6f8u, 0u, 4);
                if (o_va != 0u) {
                    xform_init(DS_PTR(Xform, xf_va));
                    o_va = func_020029c4(o_va, 2, 0x17u, 0, xf_va);
                }
                ds_stack_restore(mark);
                m     = DS_PTR(Sess, DS_GLOBAL(Data, data_02104d90).f2ad0);
                v29.x = 0;
                v29.y = 0;
                v29.z = 0;
                vec_set(&v29, &m->pos);
                ent_set_pos(DS_PTR(Ent, o_va), &v29);
                if (m->f10 != 0u) {
                    func_0209d038((s32)m->f10, (u8)slot);
                }
                func_0209bce0((s32)DS_GLOBAL(Data, data_02104d90).f2ad0, (u8)slot, 5);
                m->f6 = 1;
                m->f8 = 0;
                func_0209bd50((s32)DS_GLOBAL(Data, data_02104d90).f2ad0, -1);
                m->f42 = 0;
            }
            game_state_pop_slot();
            break;
        }
        case 30: {
            ds_ptr mark  = ds_stack_mark();
            ds_ptr xf_va = ds_stack_alloc((u32)sizeof(Xform));
            m            = DS_PTR(Sess, DS_GLOBAL(Data, data_02104d90).f2ad0);
            if (m->f8 != 0 || m->fc != 0) {
                ds_stack_restore(mark);
                break;
            }
            m->fc = 1;
            vec_make(&v30, rec->u.v.x, rec->u.v.y, rec->u.v.z);
            o_va = func_0205e80c(0x6f8u, 0u, 4);
            if (o_va != 0u) {
                xform_init(DS_PTR(Xform, xf_va));
                o_va = func_020029c4(o_va, 2, 0x17u, 0, xf_va);
            }
            ds_stack_restore(mark);
            if (DS_PTR(const Sess, DS_GLOBAL(Data, data_02104d90).f2ad0)->f6 == 0) {
                ent_set_pos(DS_PTR(Ent, o_va), &v30);
            } else {
                ds_ptr scene_va = DS_PTR(const World, DS_GLOBAL(Globals, data_0210930c).world)->scene;
                q_va            = func_02066ff0(scene_va, 0xcu, 0u);
                ent_place(DS_PTR(Ent, o_va), q_va, &t30, &r30);
                DS_PTR(Sess, DS_GLOBAL(Data, data_02104d90).f2ad0)->f6 = 0;
            }
            func_0209bbf0(DS_GLOBAL(Data, data_02104d90).f2ad0);
            DS_PTR(Sess, DS_GLOBAL(Data, data_02104d90).f2ad0)->f42 = 0;
            func_0209bd50((s32)DS_GLOBAL(Data, data_02104d90).f2ad0, -1);
            break;
        }
        case 31:
            m      = DS_PTR(Sess, DS_GLOBAL(Data, data_02104d90).f2ad0);
            m->f3c = (u32)rec->u.w[0];
            func_0209b6d4(DS_GLOBAL(Data, data_02104d90).f2ad0, rec->u.b[4]);
            m->f40 = rec->u.b[5];
            break;
        case 32:
            DS_GLOBAL(s32, data_02101ad4) = rec->u.w[0];
            break;
        case 33:
            i = func_02093fd0(game_world_get_level_id(DS_ADDR(data_0210930c)));
            if (i != func_02093fd0(rec->u.b[0])) {
                func_02088b78(DS_ADDR(data_02104df4));
                DS_GLOBAL(Data, data_02104d90).f50 = 0;
                DS_GLOBAL(Data, data_02104d90).f51 = -1;
            } else {
                func_02088b84(DS_ADDR(data_02104df4), game_world_get_level_id(DS_ADDR(data_0210930c)));
            }
            func_0206dd60();
            game_state_request_transition((s32)DS_ADDR(data_02102900), 0x1e, 1, 0, 0, 0);
            game_state_request_transition((s32)DS_ADDR(data_02102900), 4, 0, 4, rec->u.b[0], rec->u.b[1]);
            break;
        case 34:
            if (rec->u.b[0] != 0) {
                for (n = 0; n < 4; n++) {
                    for (k = 0; k < 5; k++) {
                        DS_GLOBAL(Data, data_02104d90).hud[n].bars[k] = 250;
                    }
                    DS_GLOBAL(Data, data_02104d90).hud[n].level = 100;
                    DS_GLOBAL(Data, data_02104d90).hud[n].f1b   = 0;
                }
                if (rec->u.b[1] != 100) {
                    DS_GLOBAL(Data, data_02104d90).hud[0].level = rec->u.b[1];
                    DS_GLOBAL(Data, data_02104d90).hud[0].f1b   = 1;
                }
                if (rec->u.b[2] != 100) {
                    DS_GLOBAL(Data, data_02104d90).hud[1].level = rec->u.b[2];
                    DS_GLOBAL(Data, data_02104d90).hud[1].f1b   = 1;
                }
                if (rec->u.b[3] != 100) {
                    DS_GLOBAL(Data, data_02104d90).hud[2].level = rec->u.b[3];
                    DS_GLOBAL(Data, data_02104d90).hud[2].f1b   = 1;
                }
                if (rec->u.b[4] != 100) {
                    DS_GLOBAL(Data, data_02104d90).hud[3].level = rec->u.b[4];
                    DS_GLOBAL(Data, data_02104d90).hud[3].f1b   = 1;
                }
            }
            DS_GLOBAL(Pres, data_02102900).f58 = rec->u.b[5];
            break;
        case 35: {
            ds_ptr mark   = ds_stack_mark();
            ds_ptr v35_va = ds_stack_alloc((u32)sizeof(Vec3));
            vec_make(DS_PTR(Vec3, v35_va), rec->u.v.x, rec->u.v.y, rec->u.v.z);
            func_020aa890(game_camera_get(), v35_va);
            ds_stack_restore(mark);
            break;
        }
        case 36: {
            ds_ptr world_va = DS_GLOBAL(Globals, data_0210930c).world;
            ds_ptr scene_va = DS_PTR(const World, world_va)->scene;
            ds_ptr cam_va   = DS_PTR(const Scene, scene_va)->cam;
            func_0206769c(cam_va + 0x28u, rec->u.w[0], rec->u.w[1]);
            break;
        }
        case 37: {
            ds_ptr sub_va = DS_PTR(const Ent, ents[rec->u.b[0]])->f5f8;
            if (sub_va == 0u || DS_PTR(const Sub, sub_va)->fe != 1) {
                break;
            }
            func_02048a54(sub_va, rec->u.b[1]);
            break;
        }
        case 42:
            game_party_swap_slots(DS_ADDR(data_0210930c), rec->u.b[0], rec->u.b[1]);
            break;
        case 43:
            func_0208ce8c(DS_GLOBAL(Pres, data_02102900).f0);
            break;
        case 44:
            func_02093c6c((s32)DS_ADDR(data_0210930c), 0);
            game_state_request_transition((s32)DS_ADDR(data_02102900), DS_GLOBAL(Pres, data_02102900).f28, 1, 0, 0, 0);
            break;
        case 45:
            func_02093c6c((s32)DS_ADDR(data_0210930c), 0);
            if (idx == 0 || idx == DS_GLOBAL(Cfg, data_021027f8).local_id) {
                game_state_request_transition((s32)DS_ADDR(data_02102900), 4, 0, 0x11, 0xe, 0);
                game_state_request_transition((s32)DS_ADDR(data_02102900), DS_GLOBAL(Pres, data_02102900).f28, 1, 0, 0, 0);
            } else {
                game_state_request_transition((s32)DS_ADDR(data_02102900), DS_GLOBAL(Pres, data_02102900).f28, 1, 0, 0, 0);
            }
            if (DS_GLOBAL(Cfg, data_021027f8).local_id == 0) {
                func_020b111c(DS_GLOBAL(Data, data_02104d90).menu, 1);
            } else {
                func_02072bc8();
            }
            break;
        case 46:
            e_va = ents[rec->u.b[0]];
            if (e_va != 0u) {
                func_0207b370((s32)e_va, rec->u.b[1], rec->u.b[2]);
            }
            break;
        case 47:
            e_va = ents[rec->u.b[0]];
            if (e_va != 0u) {
                func_0207b3bc(e_va, rec->u.b[1]);
            }
            break;
        case 48:
            game_save_set_flag((s32)DS_ADDR(data_02104d90), 10, 0);
            game_state_request_transition((s32)DS_ADDR(data_02102900), 0xf, 0, 0, 0, 0);
            game_state_request_transition((s32)DS_ADDR(data_02102900), 0x1c, 1, rec->u.b[2], rec->u.b[3], rec->u.h[0]);
            break;
        case 49:
            game_save_set_flag((s32)DS_ADDR(data_02104d90), 10, 1);
            func_02088b78(DS_ADDR(data_02104df4));
            DS_GLOBAL(Data, data_02104d90).f50          = 0;
            DS_GLOBAL(Data, data_02104d90).f51          = -1;
            DS_GLOBAL(Data, data_02104d90).hud[0].level =
                DS_PTR(const Hero, DS_GLOBAL(Globals, data_0210930c).hero[0])->f6bb;
            DS_GLOBAL(Data, data_02104d90).hud[1].level =
                DS_PTR(const Hero, DS_GLOBAL(Globals, data_0210930c).hero[1])->f6bb;
            game_state_request_transition((s32)DS_ADDR(data_02102900), 4, 0, 4, rec->u.b[2], rec->u.h[0]);
            game_state_request_transition((s32)DS_ADDR(data_02102900), 0x30, 1, 0, 0, 0);
            break;
        case 50:
            if (node_kind(DS_GLOBAL(Pres, data_02102900).f0) != 4) {
                break;
            }
            game_state_queue_slot_message((s32)DS_ADDR(data_02102900), 0, 0x19, 1, rec->u.b[0]);
            break;
        case 51:
            if (DS_PTR(const Node, DS_GLOBAL(Pres, data_02102900).f4)->kind == 0x1c) {
                break;
            }
            DS_GLOBAL(Data, data_02104d90).flag0 = 1u;
            for (k = 0; k < DS_GLOBAL(Cfg, data_021027f8).count; k++) {
                ds_ptr hero_va = DS_GLOBAL(Globals, data_0210930c).hero[k];
                DS_VCALL(hero_va, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), hero_va, 0, 0, 1, 0);
                vec_set(&DS_PTR(Hero, hero_va)->f60, DS_PTR(const Vec3, DS_ADDR(data_020ff9b4)));
            }
            game_state_queue_slot_message((s32)DS_ADDR(data_02102900), 1, 0x17, 5, rec->u.b[4], rec->u.b[5], rec->u.b[6],
                          rec->u.h[0], rec->u.h[1]);
            break;
        case 52: {
            ds_ptr mark  = ds_stack_mark();
            ds_ptr xf_va = ds_stack_alloc((u32)sizeof(Xform));
            q_va         = func_02090668(DS_GLOBAL(Globals, data_0210930c).world, rec->u.h[0], 0u);
            o_va         = func_0205e80c(0x6f8u, 0u, 4);
            if (o_va != 0u) {
                xform_at(xf_va, q_va);
                o_va = func_020029c4(o_va, 2, rec->u.b[2], 0, xf_va);
            }
            ds_stack_restore(mark);
            func_02093690(DS_ADDR(data_0210930c), o_va);
            func_02004b78(o_va, 0x22);
            break;
        }
        case 53:
            if (func_02060198(DS_ADDR(data_02102900)) != 0) {
                break;
            }
            game_dialog_open((s32)DS_ADDR(data_02102900), 0, (s32)snds[rec->u.w[0]], -1, 4, 1);
            break;
        case 54:
            func_02086810(DS_ADDR(data_02104d90), rec->u.w[0], 1);
            break;
        case 55:
            if (node_kind(DS_GLOBAL(Pres, data_02102900).f4) == 0x1e) {
                break;
            }
            DS_GLOBAL(Data, data_02104d90).f28d1 = rec->u.b[0xd];
            DS_GLOBAL(Data, data_02104d90).f28d2 = rec->u.b[0xe];
            DS_GLOBAL(Data, data_02104d90).f28d3 = 0;
            if (DS_GLOBAL(Data, data_02104d90).f28d2 == 0xf) {
                DS_GLOBAL(Data, data_02104d90).f28d3 = 1;
            }
            func_02097cb8(rec->u.h[0], rec->u.h[1], rec->u.w[1], rec->u.w[2], rec->u.b[0xc]);
            break;
        case 56: {
            e_va = func_0200fdd8((u32)rec->u.w[0]);
            vec_make(&v56, rec->u.idv.v.x, rec->u.idv.v.y, rec->u.idv.v.z);
            vec_set(&DS_PTR(Ent, e_va)->f6a0, &v56);
            break;
        }
        case 57:
            func_020a9a24((s32)game_camera_get(), (s8)rec->u.b[1], rec->u.b[0]);
            break;
        case 58: {
            ds_ptr mark   = ds_stack_mark();
            ds_ptr xf_va  = ds_stack_alloc((u32)sizeof(Xform));
            ds_ptr v58_va = ds_stack_alloc((u32)sizeof(Vec3));
            vec_make(DS_PTR(Vec3, v58_va), rec->u.v.x, rec->u.v.y, rec->u.v.z);
            xform_make(xf_va, v58_va);
            p_va = func_02015138(0x1bu, 0u, xf_va);
            ds_stack_restore(mark);
            func_02015dcc(p_va, 0u, rec->u.b[0xc], 0u, 0u, 0u);
            func_0208fec8(DS_GLOBAL(Globals, data_0210930c).world, p_va);
            break;
        }
        case 59:
            func_020871d8(DS_ADDR(data_02104d90), rec->u.sb[0]);
            break;
        case 60:
            func_02093c6c((s32)DS_ADDR(data_0210930c), 0);
            func_0208642c((s32)DS_ADDR(data_02104d90));
            func_0208896c(DS_ADDR(data_02104df4));
            for (i = 0; i < 2; i++) {
                ds_ptr hero_va = DS_GLOBAL(Globals, data_0210930c).hero[i];
                if (hero_va != 0u &&
                    game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), DS_PTR(const Hero, hero_va)->f6bb) != 0 &&
                    DS_PTR(const Hero, hero_va)->f6bb < 0x54) {
                    DS_GLOBAL(Data, data_02104d90).hud[i].level = DS_PTR(const Hero, hero_va)->f6bb;
                    DS_GLOBAL(Data, data_02104d90).hud[i].f1a   = 4;
                    DS_GLOBAL(Data, data_02104d90).hud[i].f1b   = 1;
                }
            }
            game_state_request_transition((s32)DS_ADDR(data_02102900), 4, 0, 4, 0xe, 0);
            game_state_request_transition((s32)DS_ADDR(data_02102900), DS_GLOBAL(Pres, data_02102900).f28, 1, 0, 0, 0);
            break;
        case 64:
            func_0207d8f8(DS_GLOBAL(Pres, data_02102900).f4 + 0x28u);
            break;
        case 65:
            func_0207da48((s32)(DS_GLOBAL(Pres, data_02102900).f4 + 0x28u));
            break;
        case 66:
            i = DS_GLOBAL(Cfg, data_021027f8).local_id;
            func_02093c6c((s32)DS_ADDR(data_0210930c), 0);
            if (DS_PTR(const Menu, DS_GLOBAL(Data, data_02104d90).menu)->f6 != 0) {
                func_020b111c(DS_GLOBAL(Data, data_02104d90).menu, 1);
            } else {
                func_02072bc8();
            }
            if (i == idx) {
                game_state_request_transition((s32)DS_ADDR(data_02102900), 0x11, 0, 0, 0, 0);
                game_state_request_transition((s32)DS_ADDR(data_02102900), 0xf, 1, 0, 0, 0);
            } else {
                game_state_request_transition((s32)DS_ADDR(data_02102900), 0x30, 1, 0, 0, 0);
            }
            break;
        case 68:
            cam_slots[rec->u.b[0]] = func_020aae08((s32)game_camera_get(), rec->u.b[0]);
            break;
        case 69:
            j = rec->u.b[0];
            func_020a9a24((s32)game_camera_get(), (s8)cam_slots[j], j);
            break;
    }
}
