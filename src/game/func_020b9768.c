/* Converted from lsw2-cpp (func_020b9768) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct Params {
    u8 near;
    u8 far;
    u8 pan_peak;
    u8 pan_end;
    u32 falloff;} Params;

typedef struct Owner {
    u8 pad0[8];
    s32 flags;
    u8 pad1[0xb0 - 0xc];
    Vec3 pos;} Owner;

typedef struct Emitter {
    Vec3 pos;
    ds_ptr owner;
    s32 last_dist;
    s32 handle;
    u16 sound;
    u8 flags;
    u8 active;} Emitter;

typedef struct Manager {
    u8 pad0[0x38];
    Vec3 listener;
    Vec3 dir;
    ds_ptr params;} Manager;

static inline void vec_sub(const Vec3 *a, const Vec3 *b, Vec3 *out) {
    s32 z  = a->z - b->z;
    s32 y  = a->y - b->y;
    s32 x  = a->x - b->x;
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

enum {
    HW_BUSY      = 0x8000,     /* DIVCNT / SQRTCNT busy bit */
    ATTEN_SILENT = 0xff,  /* beyond p->far: fully attenuated */
    ATTEN_STOP   = 0x40,    /* at or above: stop the voice, below: (re)start it */
    PAN_CENTER   = 0x20,
    PAN_MIN      = 0x10,
    PAN_MAX      = 0x70,
};

/* Per-frame update of a positional sound emitter (e = record built by
 * func_020b95f4, walked by func_020b9c90).
 *  1. Drop the owner link if the owner has flag 2 set; the source position is
 *     owner+0xb0 when linked, else the emitter's own Vec3.
 *  2. d = source - listener (manager +0x38); dist = ds_sqrt(|d|^2) via the
 *     hardware square-root unit; numer = (d . manager+0x44) << 6 (fx32).
 *  3. Attenuation: 0 up to p->near, then ((dist - near) << 6) * falloff >> 36,
 *     ATTEN_SILENT at or beyond p->far.
 *  4. Pan (inside p->pan_end): hardware divide numer / dist, scaled by a ramp
 *     peaking at p->pan_peak, mapped to PAN_CENTER + r * 100 / 256 and clamped
 *     to [PAN_MIN, PAN_MAX]; PAN_CENTER otherwise. Distances are in units of
 *     the u8 params << 12.
 *  5. Start the voice (func_020b8f70) when attenuation falls below ATTEN_STOP,
 *     stop it (func_020b9068) and return when it rises to ATTEN_STOP.
 *  6. Look the voice up (func_020ba83c); if gone, release the emitter
 *     (func_020b973c) unless flag 2 is set. Else apply attenuation/pan
 *     (func_020baedc) and, with flag 1, feed the distance change since the
 *     last frame to func_020bae80; last_dist keeps this frame's distance. */
void func_020b9768(ds_ptr e_va) {
    Emitter *e = (e_va != 0u) ? DS_PTR(Emitter, e_va) : NULL;
    Manager *mgr = DS_PTR(Manager, DS_ADDR(data_0210db30));
    Params *p = DS_PTR(Params, mgr->params);
    ds_ptr owner;
    s32 pan;
    s32 atten = 0;
    Vec3 d; /* emitter position relative to the listener */
    Vec3 tmp;
    const Vec3 *src;
    s32 numer;
    u32 dist;
    s32 flag;
    ds_ptr ch;
    s32 qnum;
    s32 qden;
    u64 sq_param;

    d.x = 0;
    d.y = 0;
    d.z = 0;
    owner = e->owner;
    if (owner != 0u && (DS_FIELD_R(s32, owner, 0x8) & 2) == 2) {
        e->owner = 0;
        owner    = 0;
    }
    if (owner != 0u) {
        src = DS_PTR(Vec3, (u32) (owner + 0xb0));
    } else {
        src = &e->pos;
    }
    vec_sub(src, &mgr->listener, &tmp);
    vec_set(&d, &tmp);

    /* Frozen ARM MMIO sequence: SQRTCNT halfword 1, then the 64-bit square
     * argument as two word stores at +8 / +0xC (0x40002b8 / 0x40002bc). */
    sq_param = (u64) (s64) ((s64) d.x * d.x + (s64) d.y * d.y + (s64) d.z * d.z);
    DS_MMIO_W16(0x40002b0u, 1u);
    DS_MMIO_W32(0x40002b8u, (u32) sq_param);
    DS_MMIO_W32(0x40002bcu, (u32) (sq_param >> 32));
    numer =
        (s32) (((s64) d.x * mgr->dir.x + (s64) d.y * mgr->dir.y + (s64) d.z * mgr->dir.z + 0x800) >>
               12)
        << 6;
    while (DS_MMIO_R16(0x40002b0u) & HW_BUSY) {
    }
    dist = DS_MMIO_R32(0x40002b4u);

    if (dist >= (u32) p->far << 12) {
        atten = ATTEN_SILENT;
    } else {
        if (dist >= (u32) p->pan_end << 12) {
            flag = 1;
        } else {
            flag = 0;
            /* Two inlined ARM DIV copies. The DIV register writes use the
             * bridge functions; the audited fourth word store in each copy
             * uses DS_MMIO_W32 exactly as arm.txt:91 and 97 enumerate it. */
            if (dist == 0) {
                ds_mmio_w16(0x04000280u, 0u);
                ds_mmio_w32(0x04000290u, (u32) numer);
                ds_mmio_w32(0x04000298u, 1u);
                ds_mmio_w32(0x0400029cu, 0u);
                DS_MMIO_W32(0x40002b8u, 0u);
            } else {
                ds_mmio_w16(0x04000280u, 0u);
                ds_mmio_w32(0x04000290u, (u32) numer);
                ds_mmio_w32(0x04000298u, dist);
                ds_mmio_w32(0x0400029cu, 0u);
                DS_MMIO_W32(0x40002b8u,
                            (u32) ((dist - ((u32) p->near << 12)) << 6));
            }
        }
        if (dist > (u32) p->near << 12) {
            s32 t = (s32) ((dist - ((u32) p->near << 12)) << 6);
            atten = (s32) (((s64) t * p->falloff) >> 36);
        }
        if (flag == 0) {
            while (DS_MMIO_R16(0x4000280u) & HW_BUSY) {
            }
            pan = (s32) DS_MMIO_R32(0x40002a0u);
            if (dist < (u32) p->pan_peak << 12) {
                qnum = (s32) dist * pan;
                qden = (s32) ((u32) p->pan_peak << 12);
                pan  = _s32_div_f(qnum, qden);
            } else {
                qden = (s32) (((u32) p->pan_end << 12) - dist);
                qnum = pan * qden;
                qden = (s32) (((u32) p->pan_end - (u32) p->pan_peak) << 12);
                pan  = _s32_div_f(qnum, qden);
            }
            pan *= 100;
            pan >>= 8;
            pan += PAN_CENTER;
            if (pan < PAN_MIN) {
                pan = PAN_MIN;
            } else if (pan > PAN_MAX) {
                pan = PAN_MAX;
            }
        } else {
            pan = PAN_CENTER;
        }
    }

    if (e->active == 0) {
        if (atten < ATTEN_STOP) {
            e->active = 1;
            e->handle = game_audio_play_sfx(e->sound, 0);
        }
    } else if (atten >= ATTEN_STOP) {
        e->active = 0;
        func_020b9068(e->handle);
        return;
    }
    ch = (ds_ptr) func_020ba83c(e->handle);
    if (ch == 0u) {
        if (!(e->flags & 2)) {
            func_020b973c(e_va);
        }
        return;
    }
    func_020baedc(ch, (s8) atten, (s8) pan);
    if (!(e->flags & 1)) {
        return;
    }
    if (e->last_dist == 0) {
        e->last_dist = (s32) dist;
        return;
    }
    func_020bae80(ch, e->last_dist - (s32) dist);
    e->last_dist = (s32) dist;
}
