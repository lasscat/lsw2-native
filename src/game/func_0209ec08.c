/* Converted from lsw2-cpp (func_0209ec08) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} Fixed;

typedef struct {
    u16 ax;
    u16 ay;
    Fixed sx;
    Fixed sy;} Xform;

typedef struct {
    u8 b[6];} Six;

typedef struct {
    u16 first;
    Six rows[16];} Table;

static inline u16 ang_add(u16 a, u16 b) {
    u16 r = a;
    r += b;
    return r;
}

static inline s32 ang_sub(u16 a, u16 b) {
    return (s16) ang_add(a, -b);
}

/* State byte 0x6BB values ROW_KIND_FIRST..ROW_KIND_LAST select one of the 16
 * six-byte rows of DS_GLOBAL(Table, data_020f7804); the selected row index is cached in
 * self+0x32 and the cache flush only runs when it changes. */
enum {
    ROW_KIND_FIRST = 0x54,
    ROW_KIND_LAST  = 0x63
};

void func_0209ec08(ds_ptr self) {
    s32 idx;
    ds_ptr state;
    u32 kind;
    Xform xf;

    state = DS_PTR(u32, DS_ADDR(data_02109358))[DS_PTR(u8, DS_ADDR(data_021027f8))[0x2A]];
    kind  = DS_FIELD_R(u8, state, 0x6BB);
    if (kind >= ROW_KIND_FIRST && kind <= ROW_KIND_LAST) {
        idx = kind - ROW_KIND_FIRST;
        if (DS_FIELD_R(u8, self, 0x32) != idx) {
            clearDataAndInstructionCache(DS_FIELD_R(ds_ptr, self, 0x14), DS_ADDR(data_020f7804) + 2u + (u32)idx * 6u);
            DS_FIELD_W(u8, self, 0x32, idx);
        }
    }
    xf.ay   = 0x8000;
    xf.ax   = 0x8000;
    xf.sx.v = 0x1000;
    xf.sy.v = 0x1000;
    func_0201a934(DS_FIELD_R(ds_ptr, self, 0x14), xf.sx.v, xf.sy.v, ang_sub(0x8000, DS_FIELD_R(u16, state, 0xCA)));
}
