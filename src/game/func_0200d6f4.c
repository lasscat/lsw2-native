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

static inline Link *link_at(void *p) {
    return (Link *) p;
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
ds_ptr func_0200d6f4(ds_ptr self, s32 a1, s32 a2, s8 a3, s32 a4, ds_ptr a5) {
    void *obj;
    OneWord w;

    func_02001d20(self, a1, a2, a4, a5);
    *(void **) (self + 0x0) = DS_ADDR(data_020fcf28);
    w.v = 0x78000;
    func_02075be0(self + 0x6f8, w);
    *(s32 *) (self + 0x800) = 0;
    *(s32 *) (self + 0x804) = 0;
    *(s32 *) (self + 0x808) = 0;
    *(s32 *) (self + 0x80c) = 0;
    *(s32 *) (self + 0x814) = 0;
    *(s32 *) (self + 0x818) = 0;
    *(s32 *) (self + 0x81c) = 0;
    link_init(link_at(self + 0x820));
    link_init(link_at(self + 0x828));
    *(s32 *) (self + 0x830) = 0;
    *(u32 *) (self + 0x8) |= 0x4180;
    *(s32 *) (self + 0x84) = 0;
    *(u16 *) (self + 0x6b6) = *(u16 *) (self + 0x6b8) = 4;
    obj = func_0205e80c(0x1cc, 0, 4);
    if (obj != 0) {
        obj = func_0201cf70(obj, 0x20, 0x216, self, (*(u32 *) (self + 0x8) & 0x80000000) ? NO : YES);
    }
    *(void **) (self + 0x810) = obj;
    DS_ADDR(data_02109104)[a2].f1 = 1;
    func_0204a5f0(self + 0x5ce, a3);
    if (func_0204a880(self + 0x5ce) == 0) {
        func_0202bd60(self + 0x608);
    }
    if (func_0207300c() != 0 && func_02073044() <= 2) {
        obj = func_0205e80c(0x1bc, 0, 4);
        if (obj != 0) {
            Config cfg;
            cfg_init(&cfg);
            obj = func_0200ff50(obj, 8, 0x274, 0, &cfg);
        }
        *(void **) (self + 0x814) = obj;
        if (a3 != DS_ADDR(data_021027f8)[0x2a]) {
            *(u32 *) (*(u8 **) (self + 0x814) + 0x8) &= ~1;
        }
    }
    if (func_020867ec(DS_ADDR(data_02104d90), 0xc) != 0 && func_0204a880(self + 0x5ce) != 0) {
        obj = func_0205e80c(0x1bc, 0, 4);
        if (obj != 0) {
            Config cfg;
            cfg_init(&cfg);
            obj = func_0200ff50(obj, 8, 0x275, 0, &cfg);
        }
        *(void **) (self + 0x818) = obj;
    }
    return self;
}
