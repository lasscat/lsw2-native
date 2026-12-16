/* Converted from lsw2-cpp (func_02085948) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct {
    s32 year;
    s32 month;
    s32 day;
    s32 week;
} Date;

typedef struct {
    s32 hour;
    s32 minute;
    s32 second;
} Time;

typedef struct {
    u8 v[6];
} Entry6;

typedef struct {
    Date date;
    Time time;
} DateTime;

typedef struct {
    s32 f0000;          /* 0x0000 */
    u8 pad0004[0x30];   /* 0x0004 */
    s32 f0034;          /* 0x0034 */
    u8 pad0038[0x1A];   /* 0x0038 */
    Entry6 f0052[3];    /* 0x0052 */
    u8 pad0064[0x2A78]; /* 0x0064 */
    s32 f2adc;          /* 0x2ADC */
    u8 pad2ae0[0xC6];   /* 0x2AE0 */
    u8 f2ba6[10];       /* 0x2BA6 */
    s16 f2bb0;          /* 0x2BB0 */
    u8 f2bb2;           /* 0x2BB2 */
    u8 f2bb3;           /* 0x2BB3 */
    u8 f2bb4;           /* 0x2BB4 */
    u8 pad2bb5;         /* 0x2BB5 */
    u8 f2bb6;           /* 0x2BB6 */
    u8 pad2bb7[0x1755]; /* 0x2BB7 */
    Vec3 f430c[4];      /* 0x430C */
    u8 f433c[4];        /* 0x433C */
    s8 f4340[4];        /* 0x4340 */
    Vec3 f4344[4];      /* 0x4344 */
    u8 pad4374[0xC8];   /* 0x4374 */
    u8 f443c;           /* 0x443C */
    u8 pad443d[0x4B];   /* 0x443D */
    s32 f4488[2];       /* 0x4488 */
    DateTime dt;        /* 0x4490 */
    DateTime dt2;       /* 0x44AC */
    s32 f44c8;          /* 0x44C8 */
    s32 f44cc[4];       /* 0x44CC */
    s32 f44dc[4];       /* 0x44DC */
    s32 f44ec[8];       /* 0x44EC */
    s32 f450c[2];       /* 0x450C */
    s32 f4514;          /* 0x4514 */
    s32 f4518;          /* 0x4518 */
    u32 f451c;          /* 0x451C */
    u32 f4520;          /* 0x4520 */
    u8 f4524[0x39];     /* 0x4524 */
    u8 pad455d[3];      /* 0x455D */
    s8 f4560;           /* 0x4560 */
} Obj;

static void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

void game_save_reset_state(ds_ptr arg0_va) {
    Obj *arg0 = DS_PTR(Obj, arg0_va);
    const Vec3 *one = DS_PTR(Vec3, DS_ADDR(data_020ff9b4));
    s32 i;
    u8 j;
    u32 k;
    u32 n;
    s32 y;
    s32 month;
    s32 days;
    s32 idx;
    Date *d;
    Time *t;
    u32 flags;

    game_rtc_read_datetime((s32)(arg0_va + 0x4490u));
    arg0->f4560 = -1;
    arg0->f2bb6 = 0;
    for (j = 0; j < 4; j++) {
        arg0->f4340[j] = -1;
    }
    for (i = 0; i < 2; i++) {
        arg0->f4488[i] = 0;
    }
    func_0208c60c(arg0_va + 0x34u);
    func_0205e624(arg0_va + 0x4524u, 0u, 0x39u);
    func_0205e624(arg0_va + 0x2ba6u, 0u, 0xAu);
    arg0->f2bb0 = 0x28;
    arg0->f0000 = 0;
    func_02095e8c((s32)(arg0_va + 0x2adcu));
    arg0->f4514 = 0;
    arg0->f4518 = 0;
    for (i = 0; i < 2; i++) {
        arg0->f450c[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        arg0->f44ec[i] = 0;
    }
    arg0->f451c = 0;
    arg0->f4520 = 0;
    /* Inlined exact ARM bit sequence on f451c: set 0x10000 then 0x20000. */
    flags = arg0->f451c;
    flags = (flags & ~0x10000u) | 0x10000u;
    flags = (flags & ~0x20000u) | 0x20000u;
    arg0->f451c = flags;
    arg0->f2bb4 = 0;
    game_save_unlock_level(arg0_va, 0);
    for (i = 0; i < 4; i++) {
        arg0->f44cc[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        arg0->f44dc[i] = 0;
    }
    func_02086330((s32)arg0_va);
    func_020863a4((s32)arg0_va);
    func_020863e4((s32)arg0_va);
    arg0->f443c = 0;
    arg0->f2bb2 = 0xE;
    arg0->f2bb3 = 0;
    arg0->dt2 = arg0->dt;
    d = &arg0->dt2.date;
    t = &arg0->dt2.time;

    days = d->day;
    month = d->month;
    y = d->year + 2000;
    idx = month - 1;
    y -= 2000;
    days += y * 365 + (y >> 2);
    days += DS_FIELD_R(s32, DS_ADDR(data_020f86f8), (u32)idx * 4u);
    days += ((y & 3) != 0 || month > 2);
    arg0->f44c8 = (days - 1) * 86400 + 0x80000000 + (t->second + (t->minute * 60 + t->hour * 3600));

    for (k = 0; k < 4; k++) {
        vec_set(&arg0->f4344[k], one);
    }
    for (n = 0; n < 3; n++) {
        arg0->f0052[n].v[0] = 8;
        arg0->f0052[n].v[1] = 0x90;
        arg0->f0052[n].v[2] = 0x41;
        arg0->f0052[n].v[3] = 0xB2;
        arg0->f0052[n].v[4] = 0xFA;
        arg0->f0052[n].v[5] = 0x1A;
    }
    for (j = 0; j < 4; j++) {
        vec_set(&arg0->f430c[j], one);
        arg0->f433c[j] = 0xFF;
    }
}
