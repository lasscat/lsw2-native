/* Converted from lsw2-cpp (func_0208fbd8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    u16 color;
    u16 pad;} Light;

typedef struct {
    u8 pad[0x80];
    u32 lightVec[4];
    u8 pad90[0x18];
    u32 lightColor[4];
    u8 pad_b8[0x44];
    s32 fc;} Glb;

typedef struct {
    u8 pad[0x24];
    s32 a[3];
    s32 b[3];
    u16 c[4];
    u8 f44;
    u8 f45;} G;

typedef struct {
    u8 pad00[8];
    u32 f008;
    u8 pad00C[0x80];
    G g;
    u8 pad_d4[0x20];
    u8 fF4[0xB4];
    u16 f1A8;} Obj;

typedef struct {
    ds_ptr obj;
    u8 pad04[0x20];} Slot;

typedef struct {
    Slot slots[26];
    u8 pad3A8[0x20];
    u32 f3C8;} Mgr;

enum {
    LIGHT_COMP_MASK = 0x3ff,
    GLB_DIRTY_CLEAR = 0xa4,
};

/* Packs the 4 global light vectors/colors into DS_GLOBAL(Glb, NNS_G3dGlb), flushes the first object's light state, then draws every visible
 * object. */
void func_0208fbd8(ds_ptr m_va) {
    u32 i;
    s32 k;
    ds_ptr o;
    ds_ptr light_base = DS_ADDR(data_027e0874);

    func_020932e8(DS_ADDR(data_0210930c));
    for (k = 0; k < 4; k++) {
        Light *light = DS_PTR(Light, light_base + (u32)k * 0x10);
        s32 lx = light->x;
        s32 ly = light->y;
        s32 lz = light->z;
        u16 color = light->color;
        DS_GLOBAL(Glb, NNS_G3dGlb).lightVec[k] = (((s16)lx >> 3) & LIGHT_COMP_MASK) |
                                 (((s16)ly >> 3) & LIGHT_COMP_MASK) << 10 |
                                 (((s16)lz >> 3) & LIGHT_COMP_MASK) << 20 | ((u32)k << 30);
        DS_GLOBAL(Glb, NNS_G3dGlb).lightColor[k] = ((u32)k << 30) | color;
    }
    o = DS_FIELD_R(ds_ptr, m_va, 0);
    func_020c4304(o + 0xBC);
    func_020c42dc(o + 0xB0);
    if (DS_FIELD_R(u8, o, 0xD0) != 0) {
        DS_FIELD_W(u8, o, 0xD1, 1);
        DS_FIELD_W(u8, o, 0xD0, 0);
        func_01ffa6f8(o + 0x8C, o + 0xC8);
    }
    MI_Copy36B(o + 0x8C, DS_ADDR(data_027e0cd0));
    DS_GLOBAL(Glb, NNS_G3dGlb).fc &= ~GLB_DIRTY_CLEAR;
    func_020c4234();
    for (i = 0; i < DS_FIELD_R(u32, m_va, 0x3C8); i++) {
        o = DS_FIELD_R(ds_ptr, m_va, (u32)i * 0x24);
        if ((DS_FIELD_R(u32, o, 8) & 1) == 1) {
            if (!(DS_FIELD_R(u16, o, 0x1A8) & 8)) {
                NNS_G3dDraw(o + 0xF4);
                func_020c4234();
            }
        }
    }
}
