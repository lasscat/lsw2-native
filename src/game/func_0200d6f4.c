/* Converted from lsw2-cpp (func_0200d6f4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} OneWord;

typedef struct Link {
    ds_ptr head;
    ds_ptr tail;} Link;

typedef struct Config {
    u8 pad[0x24];
    s32 f24;
    s32 f28;
    s32 f2c;
    s32 f30;
    s32 f34;
    s32 f38;
    u16 f3c;
    u16 f3e;
    u16 f40;
    u16 f42;
    u8 f44;
    u8 f45;} Config;

typedef struct SlotFlags {
    u8 f0;
    u8 f1;} SlotFlags;

static inline Link *link_at(ds_ptr va) {
    return DS_PTR(Link, va);
}

static inline void link_init(Link *l) {
    l->head = 0;
    l->tail = 0;
}

static inline void cfg_init(Config *cfg) {
    cfg->f24 = 0;
    cfg->f28 = 0;
    cfg->f2c = 0;
    cfg->f30 = 0x1000;
    cfg->f34 = 0x1000;
    cfg->f38 = 0x1000;
    cfg->f3c = 0;
    cfg->f3e = 0;
    cfg->f40 = 0;
    cfg->f44 = 1;
    cfg->f45 = 1;
}

typedef enum { NO, YES } Bool;
ds_ptr game_actor_init_playable(ds_ptr self, s32 a1, s32 a2, s8 a3, s32 a4, ds_ptr a5) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr cfgVa = ds_stack_alloc((u32)sizeof(Config));
    Config *cfg = DS_PTR(Config, cfgVa);
    ds_ptr obj;
    OneWord w;
    u32 slot_off;

    game_actor_init_character_base(self, a1, (u32)a2, a4, a5);
    DS_FIELD_W(ds_ptr, self, 0x0, DS_ADDR(data_020fcf28));
    w.v = 0x78000;
    func_02075be0((s32)((u32)self + 0x6f8u), (s32)w.v);
    DS_FIELD_W(s32, self, 0x800, 0);
    DS_FIELD_W(s32, self, 0x804, 0);
    DS_FIELD_W(s32, self, 0x808, 0);
    DS_FIELD_W(s32, self, 0x80c, 0);
    DS_FIELD_W(s32, self, 0x814, 0);
    DS_FIELD_W(s32, self, 0x818, 0);
    DS_FIELD_W(s32, self, 0x81c, 0);
    link_init(link_at((u32)self + 0x820u));
    link_init(link_at((u32)self + 0x828u));
    DS_FIELD_W(s32, self, 0x830, 0);
    DS_FIELD_W(u32, self, 0x8, DS_FIELD_R(u32, self, 0x8) | 0x4180u);
    DS_FIELD_W(s32, self, 0x84, 0);
    DS_FIELD_W(u16, self, 0x6b8, 4);
    DS_FIELD_W(u16, self, 0x6b6, 4);
    obj = func_0205e80c(0x1ccu, 0u, 4);
    if (obj != 0u) {
        obj = func_0201cf70(obj, 0x20, 0x216, (s32)self,
                            (s32)((DS_FIELD_R(u32, self, 0x8) & 0x80000000u) ? NO : YES));
    }
    DS_FIELD_W(ds_ptr, self, 0x810, obj);
    /* ARM: strb ip, [r3, r5, lsl #1] with r3 = data_02109104 + 1.
     * The lsl #1 scale is written explicitly as * 2u rather than sizeof(). */
    slot_off = ((u32)a2 * 2u) + 1u;
    DS_FIELD_W(u8, DS_ADDR(data_02109104), slot_off, 1);
    func_0204a5f0((u32)self + 0x5ceu, a3);
    if (func_0204a880((u32)self + 0x5ceu) == 0) {
        func_0202bd60((u32)self + 0x608u);
    }
    if (func_0207300c() != 0 && func_02073044() <= 2) {
        obj = func_0205e80c(0x1bcu, 0u, 4);
        if (obj != 0u) {
            cfg_init(cfg);
            obj = func_0200ff50(obj, 8, 0x274, 0, (s32)cfgVa);
        }
        DS_FIELD_W(ds_ptr, self, 0x814, obj);
        if (a3 != (s8)DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a)) {
            ds_ptr o = DS_FIELD_R(ds_ptr, self, 0x814);
            DS_FIELD_W(u32, o, 0x8, DS_FIELD_R(u32, o, 0x8) & ~1u);
        }
    }
    if (game_save_is_extra_enabled((s32)DS_ADDR(data_02104d90), 0xc) != 0 &&
        func_0204a880((u32)self + 0x5ceu) != 0) {
        obj = func_0205e80c(0x1bcu, 0u, 4);
        if (obj != 0u) {
            cfg_init(cfg);
            obj = func_0200ff50(obj, 8, 0x275, 0, (s32)cfgVa);
        }
        DS_FIELD_W(ds_ptr, self, 0x818, obj);
    }
    ds_stack_restore(mark);
    return self;
}
