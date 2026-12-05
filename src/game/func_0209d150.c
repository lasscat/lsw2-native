/* Converted from lsw2-cpp (func_0209d150) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad0[0x24];
    s16 unk24[4];} Mgr;

typedef struct {
    u8 pad0[0x6bb];
    u8 unk6bb;} Entry;

typedef struct {
    u8 pad0[0x6];
    s8 best[0x1e];      /* 0x06 */
    s32 unk24[4];       /* 0x24 */
    u8 pad34[0x30];
    s32 unk64[4];       /* 0x64 */
    s32 unk74[4];       /* 0x74 */
    s32 unk84[4];       /* 0x84 */
    u8 pad94[0x8];
    s32 unk9c[4];       /* 0x9c */
    u8 padac[0x10];
    u32 unkbc[4];       /* 0xbc */
    s32 unkcc[4];       /* 0xcc */
    u16 unkdc[4];       /* 0xdc */
    u16 unke4[4];       /* 0xe4 */
    u8 padec[0x4];
    s8 unkf0;           /* 0xf0 */
    u8 padf1;
    u16 unkf2[4];       /* 0xf2 */
    u16 unkfa[4];       /* 0xfa */
    u16 unk102[4];      /* 0x102 */
    u16 unk10a[4];      /* 0x10a */
    u16 unk112[4];      /* 0x112 */
    u16 unk11a[4];      /* 0x11a */
    u16 unk122[4];      /* 0x122 */} Obj;

static inline s32 FxMul(s32 a, s64 b) {
    return (s32) ((a * b + 0x800) >> 12);
}

void func_0209d150(ds_ptr obj_va, s32 n) {
    Obj *obj = (obj_va != 0u) ? DS_PTR(Obj, obj_va) : NULL;
    u8 i;
    u8 idx;
    s32 ok;
    s32 r;
    s32 t5;
    s64 fn;
    u32 t10;
    s32 hi;
    s32 lo;

    if (n == 0) {
        n = 1;
    }
    fn = n << 12;
    hi = FxMul(0x64000, fn);
    lo = FxMul(0x32000, fn);
    t10 = n * 10;
    t5 = n * 5;
    for (i = 0; i < 4; i++) {
        if (obj->unk11a[i] >= n * 2 && (obj->best[0x00] == -1 || obj->unk11a[i] > obj->unk11a[obj->best[0x00]])) {
            obj->best[0x00] = i;
        }
        if (obj->unk122[i] >= t5 && (obj->best[0x01] == -1 || obj->unk122[i] > obj->unk122[obj->best[0x01]])) {
            obj->best[0x01] = i;
        }
        if (obj->unk112[i] >= n && (obj->best[0x02] == -1 || obj->unk112[i] > obj->unk112[obj->best[0x02]])) {
            obj->best[0x02] = i;
        }
        ok = obj->unk24[i] >= hi && (obj->best[0x03] == -1 || obj->unk24[i] > obj->unk24[obj->best[0x03]]);
        if (ok) {
            obj->best[0x03] = i;
        }
        r = FX_Div(obj->unk24[i], obj->unkcc[i] << 12);
        ok = r >= FxMul(FX_Div(0x64000, 0x5000), fn) && (obj->best[0x04] == -1 || r > FX_Div(obj->unk24[obj->best[0x04]], obj->unkcc[obj->best[0x04]] << 12));
        if (ok) {
            obj->best[0x04] = i;
        }
        if (obj->unk64[i] <= 5 && (obj->best[0x05] == -1 || obj->unk64[i] < obj->unk64[obj->best[0x05]])) {
            obj->best[0x05] = i;
        }
        if (obj->unk74[i] == 0) {
            obj->unk84[i] = obj->unk74[i] = (s64) DS_GLOBAL(s32, data_02109258) - obj->unk9c[i];
        }
        if (obj->unk74[i] >= 45 && (obj->best[0x06] == -1 || obj->unk74[i] > obj->unk74[obj->best[0x06]])) {
            obj->best[0x06] = i;
        }
        if (obj->unk84[i] <= 10 && (obj->best[0x07] == -1 || obj->unk84[i] < obj->unk84[obj->best[0x07]])) {
            obj->best[0x07] = i;
        }
        if (obj->unk84[i] >= 20 && (obj->best[0x08] == -1 || obj->unk84[i] > obj->unk84[obj->best[0x08]])) {
            obj->best[0x08] = i;
        }
        {
            ds_ptr mgr = DS_GLOBAL(ds_ptr, data_02107860);
            s16 bv = 0;
            s16 v = DS_FIELD_R(s16, mgr, 0x24 + (u32) i * 2);
            s8 b = obj->best[0x09];
            if (b != -1) {
                bv = DS_FIELD_R(s16, mgr, 0x24 + (u32) (u8) b * 2);
            }
            if (v >= t5 && (b == -1 || v > bv)) {
                obj->best[0x09] = i;
            }
        }
        if (obj->unkbc[i] >= t10 && (obj->best[0x0a] == -1 || obj->unkbc[i] > obj->unkbc[obj->best[0x0a]])) {
            obj->best[0x0a] = i;
        }
        if (obj->unkdc[i] >= n * 2 && (obj->best[0x0b] == -1 || obj->unkdc[i] > obj->unkdc[obj->best[0x0b]])) {
            obj->best[0x0b] = i;
        }
        r = FX_Div(obj->unkdc[i] << 12, (obj->unke4[i] + 1) << 12);
        ok = r >= FX_Div(0x2000, 0x1000) && (obj->best[0x0c] == -1 || r > FX_Div(obj->unkdc[obj->best[0x0c]] << 12, (obj->unke4[obj->best[0x0c]] + 1) << 12));
        if (ok) {
            obj->best[0x0c] = i;
        }
        if (obj->unke4[i] > n) {
            r = FX_Div(obj->unkdc[i] << 12, (obj->unke4[i] + 1) << 12);
            ok = r <= FX_Div(0x2000, 0x1000) && (obj->best[0x0d] == -1 || r < FX_Div(obj->unkdc[obj->best[0x0d]] << 12, (obj->unke4[obj->best[0x0d]] + 1) << 12));
            if (ok) {
                obj->best[0x0d] = i;
            }
        }
        ok = obj->unk24[i] <= lo && (obj->best[0x0e] == -1 || obj->unk24[i] < obj->unk24[obj->best[0x0e]]);
        if (ok) {
            obj->best[0x0e] = i;
        }
        if (obj->unkf2[i] >= n * 2 && (obj->best[0x10] == -1 || obj->unkf2[i] > obj->unkf2[obj->best[0x10]])) {
            obj->best[0x10] = i;
        }
        if (obj->unkfa[i] >= n && (obj->best[0x11] == -1 || obj->unkfa[i] > obj->unkfa[obj->best[0x11]])) {
            obj->best[0x11] = i;
        }
        if (obj->unk102[i] >= n && (obj->best[0x12] == -1 || obj->unk102[i] > obj->unk102[obj->best[0x12]])) {
            obj->best[0x12] = i;
        }
        if (obj->unk10a[i] >= n * 2 && (obj->best[0x13] == -1 || obj->unk10a[i] > obj->unk10a[obj->best[0x13]])) {
            obj->best[0x13] = i;
        }
    }
    if (obj->unkf0 != -1) {
        obj->best[0x0f] = obj->unkf0;
    }
    idx = func_0209bad8(DS_GLOBAL(ds_ptr, data_02107860));
    {
        ds_ptr ent = DS_FIELD_R(ds_ptr, DS_ADDR(data_02109358), (u32) idx * 4);
        switch (DS_FIELD_R(u8, ent, 0x6bb)) {
    case 0x14: obj->best[0x14] = idx; break;
    case 0x00: obj->best[0x15] = idx; break;
    case 0x07: obj->best[0x16] = idx; break;
    case 0x08: obj->best[0x17] = idx; break;
    case 0x0d: obj->best[0x18] = idx; break;
    case 0x1b: obj->best[0x19] = idx; break;
    case 0x22: obj->best[0x1a] = idx; break;
    case 0x24: obj->best[0x1b] = idx; break;
    case 0x47: obj->best[0x1c] = idx; break;
    case 0x1d: obj->best[0x1d] = idx; break;
        }
    }
}
