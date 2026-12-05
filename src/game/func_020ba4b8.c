/* Converted from lsw2-cpp (func_020ba4b8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Ring {
    ds_ptr data;
    u32 pos;
    u32 size;
    u8 hist[0x20];
    u8 wide;} Ring;

typedef struct Filt {
    u8 kind;
    u8 pad[0xB];
    s16 coeff[1];} Filt;

enum {
    RING_POS     = 0x4,
    RING_SIZE    = 0x8,
    RING_HIST    = 0xc,   /* ARM r9 + 12 */
    RING_WIDE    = 0x2c,  /* ARM [r9, #44] */
    FILT_COEFF   = 0xc,   /* ARM sl + 12 */
    TMP_BYTES    = 0x20,  /* ARM func_0205e624(tmp, 0, 0x20) */
};

/*
 * Filters `count` samples of the ring buffer `r` in place, starting at r->pos
 * (16-bit samples when r->wide == 1, else 8-bit). If the run reaches the end of
 * the buffer, the part before the end is filtered here and the rest is handled
 * by a recursive call after r->pos wraps to 0. kind < 2 uses func_02000e0c /
 * func_02001070; other kinds use the 5-coefficient IIR filters func_020ba2ac /
 * func_020ba3b8, which keep their state in r->hist. Afterwards r->hist is
 * rebuilt from the last n samples (old history plus func_020ba6cc output).
 */
void func_020ba4b8(ds_ptr f_va, ds_ptr r_va, u32 count) {
    ds_ptr mark;
    ds_ptr tmp_va;
    ds_ptr base;
    ds_ptr hist_va;
    ds_ptr coeff_va;
    u32 elem;
    u32 chunk;
    u32 rest;
    u32 off;
    u32 n = 0;
    u32 p_off;

    mark    = ds_stack_mark();
    tmp_va  = ds_stack_alloc(TMP_BYTES);
    elem    = (DS_FIELD_R(u8, r_va, RING_WIDE) == 1) ? 2u : 1u;
    func_0205e624(tmp_va, 0, TMP_BYTES);
    if (DS_FIELD_R(u8, f_va, 0) < 2) {
        n = 0x10;
    } else if (DS_FIELD_R(u8, f_va, 0) < 7) {
        n = 3;
    }
    base    = DS_FIELD_R(ds_ptr, r_va, 0);
    off     = DS_FIELD_R(u32, r_va, RING_POS) * elem;
    hist_va = (ds_ptr)((u32)r_va + RING_HIST);
    coeff_va = (ds_ptr)((u32)f_va + FILT_COEFF);
    if (DS_FIELD_R(u32, r_va, RING_POS) + count >= DS_FIELD_R(u32, r_va, RING_SIZE)) {
        chunk  = DS_FIELD_R(u32, r_va, RING_SIZE) - DS_FIELD_R(u32, r_va, RING_POS);
        DS_FIELD_W(u32, r_va, RING_POS, 0);
        rest   = count - chunk;
    } else {
        DS_FIELD_W(u32, r_va, RING_POS, DS_FIELD_R(u32, r_va, RING_POS) + count);
        chunk  = count;
        rest   = 0;
    }
    p_off = 0;
    if (count < n) {
        if (DS_FIELD_R(u8, r_va, RING_WIDE) == 1) {
            u32 i;

            for (i = 0; i < n - count; i++) {
                DS_FIELD_W(s16, tmp_va, p_off,
                           DS_FIELD_R(s16, hist_va, (count + i) * 2u));
                p_off += 2;
            }
            func_020ba6cc(r_va, (s32)((u32)tmp_va + p_off), count);
        } else {
            u32 j;

            for (j = 0; j < n - count; j++) {
                DS_FIELD_W(s8, tmp_va, p_off, DS_FIELD_R(s8, hist_va, count + j));
                p_off += 1;
            }
            func_020ba6cc(r_va, (s32)((u32)tmp_va + p_off), count);
        }
    } else {
        func_020ba6cc(r_va, (s32)tmp_va, n);
    }
    if (DS_FIELD_R(u8, f_va, 0) < 2) {
        if (DS_FIELD_R(u8, r_va, RING_WIDE) == 1) {
            func_02000e0c((ds_ptr)((u32)base + off), (ds_ptr)((u32)base + off),
                          chunk, coeff_va, hist_va);
        } else {
            func_02001070((ds_ptr)((u32)base + off), (ds_ptr)((u32)base + off),
                          chunk, coeff_va, hist_va);
        }
    } else {
        if (DS_FIELD_R(u8, r_va, RING_WIDE) == 1) {
            func_020ba2ac((ds_ptr)((u32)base + off), (ds_ptr)((u32)base + off),
                          chunk, coeff_va, hist_va);
        } else {
            func_020ba3b8((ds_ptr)((u32)base + off), (ds_ptr)((u32)base + off),
                          chunk, coeff_va, hist_va);
        }
    }
    func_0205e6e0((s32)((u32)r_va + RING_HIST), (s32)tmp_va, (s32)(n * elem));
    if (DS_FIELD_R(u8, f_va, 0) >= 3 && DS_FIELD_R(u8, f_va, 0) < 7) {
        func_020ba6cc(r_va, (s32)((u32)r_va + RING_HIST + elem * 3u), 2);
    }
    if (rest != 0) {
        func_020ba4b8(f_va, r_va, rest);
    }
    ds_stack_restore(mark);
}
