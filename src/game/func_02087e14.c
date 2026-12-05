/* Converted from lsw2-cpp (func_02087e14) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    FX_100   = 0x64000, // 100.0 in 20.12 fixed point
    PCT_MAX  = 100,
    PCT_DIV  = 101,
    SEG_STEP = 10,
    SEG_MAX  = 9,
};

typedef struct {
    u8 pad0[0xd4];
    ds_ptr flags_owner;
    ds_ptr tbl;
    s32 num;
    s32 den;} Obj;

// Fills a row of ten 16-bit entries (two parallel rows, +0x68 and +0xa8 bytes into the table at
// self->tbl): a 0..100 value from num/den is split into one 0..9 level per step of 10 and each
// level selects an entry from the same table. Over 100 sets bit 0 of flags_owner[2] and calls func_0208c674.
void func_02087e14(ds_ptr self_va) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    struct {
        s32 a;
        s32 b;
        u8 d[10];
    } L;
    u8 *dp;
    u16 *dst;
    s32 pct;
    u32 i;
    s64 t;
    s32 q;
    u8 *p;

    /* ARM: ldr r4,[r6,#0xd8] -> the table ds_ptr; all table entries are
     * halfwords addressed from that base, so use a u16 host view of it. */
    dst  = DS_PTR(u16, self->tbl);
    p    = L.d;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    q    = FX_Div(self->num << 12, self->den << 12);
    L.a = L.b = FX_100; // FAKE: dead stores keep two 100.0 (20.12) stack slots, as in the original frame
    t         = (s64) q * L.a + 0x800;
    pct       = (s32) (t >> 12) >> 12;
    if (pct > PCT_MAX) {
        /* ARM: ldr r3,[r6,#0xd4]; ldr r2,[r3,#8]; orr #1; str [r3,#8]. */
        DS_FIELD_R(u32, self->flags_owner, 0x8) |= 1;
        pct = PCT_MAX;
        /* ARM: ldr r1,=data_0210930c; ldr r1,[r1,#0x68]; ldrb r1,[r1,#0x47a];
         * ldr r0,=data_02104dc4; bl func_0208c674. */
        func_0208c674(DS_ADDR(data_02104dc4),
                      DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x47a));
    }
    // The hardware divider (0x04000280) yields the remainder of pct / 101, capped at SEG_MAX.
    dp = L.d;
    do {
        DS_MMIO_W16(0x4000280u, 0);                  /* strh [ip]      */
        DS_MMIO_W32(0x4000290u, pct);                /* str  [ip,#16]  */
        DS_MMIO_W32(0x4000298u, PCT_DIV);            /* str  [ip,#24]  */
        DS_MMIO_W32(0x400029cu, 0);                  /* str  [ip,#28]  */
        while (DS_MMIO_R16(0x4000280u) & 0x8000) {   /* ldrh [ip]      */
        }
        *dp = DS_MMIO_R32(0x40002a8u);               /* ldr  [ip,#40]  */
        if (*dp > SEG_MAX) {
            *dp = SEG_MAX;
        }
        pct -= SEG_STEP;
        dp++;
    } while (pct > 0);
    dst[0x34] = dst[L.d[0] + 0x340];
    dst[0x54] = dst[L.d[0] + 0x360];
    p         = &L.d[1];
    for (i = 1; i < 9; i++) {
        dst[0x34 + i] = dst[*p + 0x380];
        dst[0x54 + i] = dst[*p++ + 0x3a0];
    }
    dst[0x3d] = dst[L.d[9] * 2 + 0x3c0];
    dst[0x5d] = dst[L.d[9] * 2 + 0x3e0];
    dst[0x3e] = dst[L.d[9] * 2 + 0x3c1];
    dst[0x5e] = dst[L.d[9] * 2 + 0x3e1];
}
