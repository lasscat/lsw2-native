/* Adapted from lsw2port runtime/nitro-pc/gx3d.c. See LICENSE.nitro-pc. */
#include <stdlib.h>
#include <string.h>

#include "gx_raster.h"
#include "texture_pack.h"
#include "ds_mmio.h"

typedef struct { s32 m[16]; } Mtx;
typedef struct { float x, y, z, w, r, g, b, s, t; } Vtx;
typedef struct { Vtx v[10]; int n; u32 attr, tex, pal; int translucent; } Poly;

#define MAX_POLYS 8192
static Poly polys[2][MAX_POLYS];
static int poly_count[2];
static Poly (*wide_polys)[MAX_POLYS];
static int wide_count[2];
static bool has_perspective[2];
static int build = 0;
static int swap_pending, swap_flags;

static Mtx proj, pos, vec, tex, clip;
static Mtx proj_stack[2], pos_stack[32], vec_stack[32], tex_stack[2];
static int proj_sp, pos_sp, tex_sp, mtx_mode;
static s32 cur_v[3];
static u32 cur_color = 0x7FFF;
static s32 cur_s, cur_t, raw_s, raw_t;
static u32 next_attr, cur_attr, cur_tex, cur_pal;
static u32 dif_amb, spe_emi;
static s32 light_vec[4][3];
static u32 light_col[4];
static u8 shininess[128];
static int use_shine;
static int prim = -1, prim_count;
static Vtx prim_v[4];
static int vp_x1, vp_y1, vp_x2 = 255, vp_y2 = 191;

static void m_id(Mtx *m) {
    memset(m, 0, sizeof(*m));
    m->m[0] = m->m[5] = m->m[10] = m->m[15] = 0x1000;
}

/* out = a * b, au sens du DS (lignes) */
static void m_mul(Mtx *out, const Mtx *a, const Mtx *b) {
    Mtx r;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) {
            u64 sum = 0;
            for (int k = 0; k < 4; k++) sum += (u64)((s64)a->m[i * 4 + k] * b->m[k * 4 + j]);
            r.m[i * 4 + j] = (s32)(u32)(sum >> 12);
        }
    *out = r;
}

static void update_clip(void) { m_mul(&clip, &pos, &proj); }

static Mtx *cur_mtx(void) {
    return mtx_mode == 0 ? &proj : mtx_mode == 3 ? &tex : &pos;
}

static void mul_cur(const Mtx *b) {
    if (mtx_mode == 2) {
        Mtx t;
        m_mul(&t, b, &vec);
        vec = t;
    }
    Mtx *c = cur_mtx();
    Mtx t;
    m_mul(&t, b, c);
    *c = t;
    if (mtx_mode != 3) update_clip();
}

static void load_cur(const Mtx *b) {
    if (mtx_mode == 2) vec = *b;
    *cur_mtx() = *b;
    if (mtx_mode != 3) update_clip();
}

/* ------------------------------------------------------------------ polygones */
static inline u32 c5(u32 c, int shift) { return (c >> shift) & 31; }

static void emit_poly(const Vtx *in, int n);

static void vertex(void) {
    s32 x = cur_v[0], y = cur_v[1], z = cur_v[2];
    Vtx o;
    o.x = ((s64)x * clip.m[0] + (s64)y * clip.m[4] + (s64)z * clip.m[8] + (s64)4096 * clip.m[12]) / (4096.0f * 4096.0f);
    o.y = ((s64)x * clip.m[1] + (s64)y * clip.m[5] + (s64)z * clip.m[9] + (s64)4096 * clip.m[13]) / (4096.0f * 4096.0f);
    o.z = ((s64)x * clip.m[2] + (s64)y * clip.m[6] + (s64)z * clip.m[10] + (s64)4096 * clip.m[14]) / (4096.0f * 4096.0f);
    o.w = ((s64)x * clip.m[3] + (s64)y * clip.m[7] + (s64)z * clip.m[11] + (s64)4096 * clip.m[15]) / (4096.0f * 4096.0f);
    o.r = (float)c5(cur_color, 0);
    o.g = (float)c5(cur_color, 5);
    o.b = (float)c5(cur_color, 10);
    u32 mode = cur_tex >> 30;
    if (mode == 3) {
        /* coordonnees de texture calculees depuis le sommet */
        o.s = (float)((((s64)x * tex.m[0] + (s64)y * tex.m[4] + (s64)z * tex.m[8]) >> 12) + raw_s * 16) / 256.0f;
        o.t = (float)((((s64)x * tex.m[1] + (s64)y * tex.m[5] + (s64)z * tex.m[9]) >> 12) + raw_t * 16) / 256.0f;
    } else {
        o.s = cur_s / 16.0f;
        o.t = cur_t / 16.0f;
    }
    if (prim < 0) return;
    prim_v[prim_count++] = o;
    switch (prim) {
    case 0: /* triangles */
        if (prim_count == 3) { emit_poly(prim_v, 3); prim_count = 0; }
        break;
    case 1: /* quads */
        if (prim_count == 4) { emit_poly(prim_v, 4); prim_count = 0; }
        break;
    case 2: /* bande de triangles */
        if (prim_count == 3) {
            emit_poly(prim_v, 3);
            prim_v[0] = prim_v[1];
            prim_v[1] = prim_v[2];
            prim_count = 2;
            /* l'ordre alterne : on echange pour garder le meme sens */
            static int odd;
            (void)odd;
        }
        break;
    case 3: /* bande de quads */
        if (prim_count == 4) {
            Vtx q[4] = {prim_v[0], prim_v[1], prim_v[3], prim_v[2]};
            emit_poly(q, 4);
            prim_v[0] = prim_v[2];
            prim_v[1] = prim_v[3];
            prim_count = 2;
        }
        break;
    }
}

static int strip_flip;

static inline float plane(const Vtx *v, int p, float x_limit) {
    switch (p) {
    case 0: return v->w * x_limit + v->x;
    case 1: return v->w * x_limit - v->x;
    case 2: return v->w + v->y;
    case 3: return v->w - v->y;
    case 4: return v->w + v->z;
    default: return v->w - v->z;
    }
}

static void lerp(Vtx *o, const Vtx *a, const Vtx *b, float t) {
    o->x = a->x + (b->x - a->x) * t;
    o->y = a->y + (b->y - a->y) * t;
    o->z = a->z + (b->z - a->z) * t;
    o->w = a->w + (b->w - a->w) * t;
    o->r = a->r + (b->r - a->r) * t;
    o->g = a->g + (b->g - a->g) * t;
    o->b = a->b + (b->b - a->b) * t;
    o->s = a->s + (b->s - a->s) * t;
    o->t = a->t + (b->t - a->t) * t;
}

/* decoupage aux 6 plans ; a[] doit tenir 12 sommets. Rend le nombre de sommets, au plus 10, ou 0 si rien ne reste. */
static int clip_poly(Vtx *a, int n, float x_limit) {
    Vtx b[12];
    int na = n;
    for (int p = 0; p < 6; p++) {
        int nb = 0;
        for (int i = 0; i < na; i++) {
            const Vtx *c = &a[i], *d = &a[(i + 1) % na];
            float pc = plane(c, p, x_limit), pd = plane(d, p, x_limit);
            if (pc >= 0) b[nb++] = *c;
            if ((pc >= 0) != (pd >= 0) && nb < 11) lerp(&b[nb++], c, d, pc / (pc - pd));
            if (nb >= 11) break;
        }
        if (nb < 3) return 0;
        na = nb;
        for (int i = 0; i < na; i++) a[i] = b[i];
    }
    return na > 10 ? 10 : na;
}

static void save_poly(Poly *q, const Vtx *a, int na) {
    q->n = na;
    for (int i = 0; i < na; i++) q->v[i] = a[i];
    q->attr = cur_attr;
    q->tex = cur_tex;
    q->pal = cur_pal;
    u32 alpha = (cur_attr >> 16) & 31;
    u32 fmt = (cur_tex >> 26) & 7;
    q->translucent = (alpha != 31 && alpha != 0) || fmt == 1 || fmt == 6;
}

static void emit_poly(const Vtx *in, int n) {
    Vtx a[12];
    for (int i = 0; i < n; i++) a[i] = in[i];
    if (prim == 2) {
        /* dans une bande, un triangle sur deux a le sens inverse */
        if (strip_flip) { Vtx t = a[1]; a[1] = a[2]; a[2] = t; }
        strip_flip = !strip_flip;
    }
    /* Projective orientation in clip space: det([v0, v1, v2] in (x, y, w)).
     * The homogeneous 3x3 determinant is invariant under frustum clipping across
     * w <= 0 and matches the DS geometry engine's backface test. */
    {
        double x0 = a[0].x, y0 = a[0].y, w0 = a[0].w;
        double x1 = a[1].x, y1 = a[1].y, w1 = a[1].w;
        double x2 = a[2].x, y2 = a[2].y, w2 = a[2].w;
        double det = (x1 * y2 - y1 * x2) * w0
                   - (x0 * y2 - y0 * x2) * w1
                   + (x0 * y1 - y0 * x1) * w2;
        if (det > 0.0) {
            if (!(cur_attr & 0x80)) return;
        } else if (det < 0.0) {
            if (!(cur_attr & 0x40)) return;
        } else {
            if (!(cur_attr & 0xC0)) return;
        }
    }
    bool perspective = proj.m[3] || proj.m[7] || proj.m[11];
    bool expand = perspective && vp_x1 == 0 && vp_x2 == DS_SCREEN_WIDTH - 1;
    if (wide_polys && expand && wide_count[build] < MAX_POLYS) {
        Vtx extra[12];
        memcpy(extra, a, (size_t)n * sizeof *extra);
        int count = clip_poly(extra, n, (float)DS_WIDE_WIDTH / DS_SCREEN_WIDTH);
        if (count) {
            has_perspective[build] = true;
            save_poly(&wide_polys[build][wide_count[build]++], extra, count);
        }
    }
    int count = clip_poly(a, n, 1.0f);
    if (!count) return;
    if (poly_count[build] < MAX_POLYS) save_poly(&polys[build][poly_count[build]++], a, count);
    if (wide_polys && !expand && wide_count[build] < MAX_POLYS) {
        save_poly(&wide_polys[build][wide_count[build]++], a, count);
    }
}

static s32 sext10(u32 v) { return (s32)(v << 22) >> 22; }

static void normal(u32 p) {
    s32 n[3] = {sext10(p) * 8, sext10(p >> 10) * 8, sext10(p >> 20) * 8};
    if ((cur_tex >> 30) == 2) {
        /* coordonnees de texture depuis la normale */
        cur_s = (s32)(((s64)n[0] * tex.m[0] + (s64)n[1] * tex.m[4] + (s64)n[2] * tex.m[8]) >> 21) + raw_s;
        cur_t = (s32)(((s64)n[0] * tex.m[1] + (s64)n[1] * tex.m[5] + (s64)n[2] * tex.m[9]) >> 21) + raw_t;
    }
    s32 v[3];
    for (int i = 0; i < 3; i++) v[i] = (s32)(((s64)n[0] * vec.m[0 + i] + (s64)n[1] * vec.m[4 + i] + (s64)n[2] * vec.m[8 + i]) >> 12);
    int r = c5(spe_emi, 16), g = c5(spe_emi, 21), b = c5(spe_emi, 26);
    for (int l = 0; l < 4; l++) {
        if (!(cur_attr & (1u << l))) continue;
        s32 d = -(s32)(((s64)light_vec[l][0] * v[0] + (s64)light_vec[l][1] * v[1] + (s64)light_vec[l][2] * v[2]) >> 12);
        s32 dif = d < 0 ? 0 : d > 0x1000 ? 0x1000 : d;
        /* reflet : direction moitie entre lumiere et vue (0,0,-1) */
        s32 hx = light_vec[l][0], hy = light_vec[l][1], hz = light_vec[l][2] - 0x1000;
        s32 sd = -(s32)(((s64)(hx / 2) * v[0] + (s64)(hy / 2) * v[1] + (s64)(hz / 2) * v[2]) >> 12);
        s32 spec = sd < 0 ? 0 : sd > 0x1000 ? 0x1000 : sd;
        spec = (s32)(((s64)spec * spec) >> 12);
        if (use_shine) spec = shininess[spec * 127 / 0x1000] << 4;
        u32 lc = light_col[l];
        r += (c5(spe_emi, 0) * c5(lc, 0) * spec >> 17) + (c5(dif_amb, 0) * c5(lc, 0) * dif >> 17) + (c5(dif_amb, 16) * c5(lc, 0) >> 5);
        g += (c5(spe_emi, 5) * c5(lc, 5) * spec >> 17) + (c5(dif_amb, 5) * c5(lc, 5) * dif >> 17) + (c5(dif_amb, 21) * c5(lc, 5) >> 5);
        b += (c5(spe_emi, 10) * c5(lc, 10) * spec >> 17) + (c5(dif_amb, 10) * c5(lc, 10) * dif >> 17) + (c5(dif_amb, 26) * c5(lc, 10) >> 5);
    }
    if (r > 31) r = 31;
    if (g > 31) g = 31;
    if (b > 31) b = 31;
    cur_color = r | (g << 5) | (b << 10);
}

/* ------------------------------------------------------------------ commandes */
static const u8 param_count[256] = {
    [0x10] = 1, [0x12] = 1, [0x13] = 1, [0x14] = 1, [0x16] = 16, [0x17] = 12, [0x18] = 16, [0x19] = 12, [0x1A] = 9,
    [0x1B] = 3, [0x1C] = 3, [0x20] = 1, [0x21] = 1, [0x22] = 1, [0x23] = 2, [0x24] = 1, [0x25] = 1, [0x26] = 1,
    [0x27] = 1, [0x28] = 1, [0x29] = 1, [0x2A] = 1, [0x2B] = 1, [0x30] = 1, [0x31] = 1, [0x32] = 1, [0x33] = 1,
    [0x34] = 32, [0x40] = 1, [0x50] = 1, [0x60] = 1, [0x70] = 3, [0x71] = 2, [0x72] = 1,
};

static void write_clip_readback(void) {
    for (int i = 0; i < 16; i++) DS_MMIO_W32(DS_REG_DISPCNT + 0x640 + i * 4, (u32)clip.m[i]);
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++) DS_MMIO_W32(DS_REG_DISPCNT + 0x680 + (i * 3 + j) * 4, (u32)vec.m[i * 4 + j]);
}

/* lsw2port M6 : BOX_TEST (0x70), resultat dans GXSTAT bit 1. Le jeu s'en sert pour savoir si un objet est dans le champ
 * (func_020105fc -> drapeau +0x1A8 bit 3), c'est donc de l'etat du jeu. Avant, la commande etait ignoree et GXSTAT
 * disait toujours "dedans". Meme calcul que melonDS 1.1 (GPU3D::BoxTest, ClipPolygon) : les six faces de la boite,
 * coupees par les plans z, y puis x ; la boite est dedans si une face garde un sommet. Comme melonDS, une face qui
 * passe derriere le plan lointain est rejetee si le bit 12 des attributs du polygone courant est a 0. */
static u32 box_result;
typedef struct { s32 p[4]; } BoxV;

static void box_seg(BoxV *out, const BoxV *vin, const BoxV *vout, int comp, s32 plane) {
    s64 num = (s64)vin->p[3] - (s64)(plane * vin->p[comp]);
    s32 den = (s32)(num - ((s64)vout->p[3] - (s64)(plane * vout->p[comp])));
    for (int k = 0; k < 4; k++)
        if (k != comp) out->p[k] = (s32)(vin->p[k] + ((s64)(s32)((u32)vout->p[k] - (u32)vin->p[k]) * num) / (den ? den : 1));
    out->p[comp] = plane * out->p[3];
}

static int box_plane(BoxV *v, int n, int comp) {
    BoxV t[64];
    int c = 0;
    for (int i = 0; i < n && c < 62; i++) {
        int pr = i ? i - 1 : n - 1, nx = i + 1 < n ? i + 1 : 0;
        BoxV x = v[i];
        if (x.p[comp] > x.p[3]) {
            if (comp == 2 && !(cur_attr & (1u << 12))) return 0;
            if (v[pr].p[comp] <= v[pr].p[3]) box_seg(&t[c++], &x, &v[pr], comp, 1);
            if (v[nx].p[comp] <= v[nx].p[3]) box_seg(&t[c++], &x, &v[nx], comp, 1);
        } else t[c++] = x;
    }
    n = c;
    c = 0;
    for (int i = 0; i < n && c < 62; i++) {
        int pr = i ? i - 1 : n - 1, nx = i + 1 < n ? i + 1 : 0;
        BoxV x = t[i];
        if (x.p[comp] < -x.p[3]) {
            if (t[pr].p[comp] >= -t[pr].p[3]) box_seg(&v[c++], &x, &t[pr], comp, -1);
            if (t[nx].p[comp] >= -t[nx].p[3]) box_seg(&v[c++], &x, &t[nx], comp, -1);
        } else v[c++] = x;
    }
    return c;
}

static void box_test(const u32 *p) {
    s16 x0 = (s16)p[0], y0 = (s16)(p[0] >> 16), z0 = (s16)p[1];
    s16 x1 = (s16)(p[1] >> 16), y1 = (s16)p[2], z1 = (s16)(p[2] >> 16);
    x1 = (s16)(x1 + x0); y1 = (s16)(y1 + y0); z1 = (s16)(z1 + z0);
    const s16 corner[8][3] = {{x0, y0, z0}, {x1, y0, z0}, {x1, y1, z0}, {x0, y1, z0},
                              {x0, y1, z1}, {x0, y0, z1}, {x1, y0, z1}, {x1, y1, z1}};
    static const u8 faces[6][4] = {{0, 1, 2, 3}, {4, 5, 6, 7}, {0, 3, 4, 5}, {1, 2, 7, 6}, {0, 1, 6, 5}, {2, 3, 4, 7}};
    BoxV cube[8];
    for (int i = 0; i < 8; i++)
        for (int k = 0; k < 4; k++)
            cube[i].p[k] = (s32)(((s64)corner[i][0] * clip.m[k] + (s64)corner[i][1] * clip.m[4 + k] +
                                  (s64)corner[i][2] * clip.m[8 + k] + (s64)0x1000 * clip.m[12 + k]) >> 12);
    box_result = 0;
    for (int f = 0; f < 6; f++) {
        BoxV face[64];
        for (int k = 0; k < 4; k++) face[k] = cube[faces[f][k]];
        int n = box_plane(face, 4, 2);
        n = box_plane(face, n, 1);
        n = box_plane(face, n, 0);
        if (n > 0) { box_result = 1; return; }
    }
}

static void execute_command(u32 cmd, const u32 *p) {
    switch (cmd) {
    case 0x10: mtx_mode = p[0] & 3; break;
    case 0x11:
        if (mtx_mode == 0) proj_stack[proj_sp++ & 1] = proj;
        else if (mtx_mode == 3) tex_stack[tex_sp++ & 1] = tex;
        else { pos_stack[pos_sp & 31] = pos; vec_stack[pos_sp & 31] = vec; pos_sp++; }
        break;
    case 0x12: {
        s32 n = (s32)(p[0] << 26) >> 26;
        if (mtx_mode == 0) proj = proj_stack[--proj_sp & 1];
        else if (mtx_mode == 3) tex = tex_stack[--tex_sp & 1];
        else { pos_sp -= n; pos = pos_stack[pos_sp & 31]; vec = vec_stack[pos_sp & 31]; }
        if (mtx_mode != 3) update_clip();
        break;
    }
    case 0x13:
        if (mtx_mode == 0) proj_stack[0] = proj;
        else if (mtx_mode == 3) tex_stack[0] = tex;
        else { pos_stack[p[0] & 31] = pos; vec_stack[p[0] & 31] = vec; }
        break;
    case 0x14:
        if (mtx_mode == 0) proj = proj_stack[0];
        else if (mtx_mode == 3) tex = tex_stack[0];
        else { pos = pos_stack[p[0] & 31]; vec = vec_stack[p[0] & 31]; }
        if (mtx_mode != 3) update_clip();
        break;
    case 0x15: { Mtx m; m_id(&m); load_cur(&m); break; }
    case 0x16: { Mtx m; for (int i = 0; i < 16; i++) m.m[i] = (s32)p[i]; load_cur(&m); break; }
    case 0x17: {
        Mtx m; m_id(&m);
        for (int i = 0; i < 4; i++) for (int j = 0; j < 3; j++) m.m[i * 4 + j] = (s32)p[i * 3 + j];
        load_cur(&m);
        break;
    }
    case 0x18: { Mtx m; for (int i = 0; i < 16; i++) m.m[i] = (s32)p[i]; mul_cur(&m); break; }
    case 0x19: {
        Mtx m; m_id(&m);
        for (int i = 0; i < 4; i++) for (int j = 0; j < 3; j++) m.m[i * 4 + j] = (s32)p[i * 3 + j];
        mul_cur(&m);
        break;
    }
    case 0x1A: {
        Mtx m; m_id(&m);
        for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) m.m[i * 4 + j] = (s32)p[i * 3 + j];
        mul_cur(&m);
        break;
    }
    case 0x1B: {
        /* l'echelle ne touche pas la matrice des vecteurs */
        Mtx m, t; m_id(&m);
        m.m[0] = (s32)p[0]; m.m[5] = (s32)p[1]; m.m[10] = (s32)p[2];
        Mtx *c = cur_mtx();
        m_mul(&t, &m, c);
        *c = t;
        if (mtx_mode != 3) update_clip();
        break;
    }
    case 0x1C: {
        Mtx m; m_id(&m);
        m.m[12] = (s32)p[0]; m.m[13] = (s32)p[1]; m.m[14] = (s32)p[2];
        mul_cur(&m);
        break;
    }
    case 0x20: cur_color = p[0] & 0x7FFF; break;
    case 0x21: normal(p[0]); break;
    case 0x22: {
        raw_s = (s16)p[0];
        raw_t = (s16)(p[0] >> 16);
        if ((cur_tex >> 30) == 1) {
            cur_s = (s32)(((s64)raw_s * tex.m[0] + (s64)raw_t * tex.m[4] + (s64)16 * tex.m[8] + (s64)16 * tex.m[12]) >> 12);
            cur_t = (s32)(((s64)raw_s * tex.m[1] + (s64)raw_t * tex.m[5] + (s64)16 * tex.m[9] + (s64)16 * tex.m[13]) >> 12);
        } else {
            cur_s = raw_s;
            cur_t = raw_t;
        }
        break;
    }
    case 0x23: cur_v[0] = (s16)p[0]; cur_v[1] = (s16)(p[0] >> 16); cur_v[2] = (s16)p[1]; vertex(); break;
    case 0x24: cur_v[0] = sext10(p[0]) * 64; cur_v[1] = sext10(p[0] >> 10) * 64; cur_v[2] = sext10(p[0] >> 20) * 64; vertex(); break;
    case 0x25: cur_v[0] = (s16)p[0]; cur_v[1] = (s16)(p[0] >> 16); vertex(); break;
    case 0x26: cur_v[0] = (s16)p[0]; cur_v[2] = (s16)(p[0] >> 16); vertex(); break;
    case 0x27: cur_v[1] = (s16)p[0]; cur_v[2] = (s16)(p[0] >> 16); vertex(); break;
    case 0x28: cur_v[0] += sext10(p[0]); cur_v[1] += sext10(p[0] >> 10); cur_v[2] += sext10(p[0] >> 20); vertex(); break;
    case 0x29: next_attr = p[0]; break;
    case 0x2A: cur_tex = p[0]; break;
    case 0x2B: cur_pal = p[0] & 0x1FFF; break;
    case 0x30:
        dif_amb = p[0];
        if (p[0] & 0x8000) cur_color = p[0] & 0x7FFF;
        break;
    case 0x31:
        spe_emi = p[0];
        use_shine = (p[0] >> 15) & 1;
        break;
    case 0x32: {
        int l = p[0] >> 30;
        s32 v[3] = {sext10(p[0]) * 8, sext10(p[0] >> 10) * 8, sext10(p[0] >> 20) * 8};
        for (int i = 0; i < 3; i++) light_vec[l][i] = (s32)(((s64)v[0] * vec.m[0 + i] + (s64)v[1] * vec.m[4 + i] + (s64)v[2] * vec.m[8 + i]) >> 12);
        break;
    }
    case 0x33: light_col[p[0] >> 30] = p[0] & 0x7FFF; break;
    case 0x34: for (int i = 0; i < 32; i++) memcpy(&shininess[i * 4], &p[i], 4); break;
    case 0x40:
        cur_attr = next_attr;
        prim = p[0] & 3;
        prim_count = 0;
        strip_flip = 0;
        break;
    case 0x41: prim = -1; break;
    case 0x50: swap_pending = 1; swap_flags = p[0]; break;
    case 0x60:
        vp_x1 = p[0] & 255; vp_y1 = (p[0] >> 8) & 255;
        vp_x2 = (p[0] >> 16) & 255; vp_y2 = p[0] >> 24;
        break;
    case 0x70: box_test(p); break;
    case 0x71: {
        /* POS_TEST */
        s32 x = (s16)p[0], y = (s16)(p[0] >> 16), z = (s16)p[1];
        cur_v[0] = x; cur_v[1] = y; cur_v[2] = z;
        for (int i = 0; i < 4; i++)
            DS_MMIO_W32(DS_REG_DISPCNT + 0x620 + i * 4, (u32)(s32)(((s64)x * clip.m[i] + (s64)y * clip.m[4 + i] + (s64)z * clip.m[8 + i] + (s64)4096 * clip.m[12 + i]) >> 12));
        break;
    }
    case 0x72: {
        s32 n[3] = {sext10(p[0]) * 8, sext10(p[0] >> 10) * 8, sext10(p[0] >> 20) * 8};
        for (int i = 0; i < 3; i++)
            DS_MMIO_W16(DS_REG_DISPCNT + 0x630 + i * 2, (u16)(((s64)n[0] * vec.m[0 + i] + (s64)n[1] * vec.m[4 + i] + (s64)n[2] * vec.m[8 + i]) >> 12));
        break;
    }
    }
    if (cmd >= 0x10 && cmd <= 0x1C) write_clip_readback();
}

/* commande isolee ecrite sur son port */
static u32 port_buf[32];
static int port_n;
static u32 port_cmd;

void ds_gx_write(u32 reg, u32 value) {
    u32 cmd = (reg - (DS_REG_DISPCNT + 0x400)) / 4;
    if (cmd >= 0x80) return;
    u32 need = param_count[cmd];
    if (!need) { execute_command(cmd, 0); return; }
    if (cmd != port_cmd) {
        port_cmd = cmd;
        port_n = 0;
    }
    port_buf[port_n++] = value;
    if ((u32)port_n >= need) { execute_command(cmd, port_buf); port_n = 0; }
}

/* FIFO empaquetee : un mot de 1 a 4 commandes, puis leurs parametres */
static u32 pack_cmds;
static int pack_left;
static u32 pack_params[32];
static int pack_have;

static void pack_next(void) {
    while (pack_left > 0) {
        u32 c = pack_cmds & 0xFF;
        u32 need = param_count[c];
        if ((u32)pack_have < need) return;
        execute_command(c, pack_params);
        pack_have = 0;
        pack_cmds >>= 8;
        pack_left--;
    }
}

void ds_gx_fifo_word(u32 value) {
    if (pack_left == 0) {
        pack_cmds = value;
        pack_left = 4;
        /* les zeros de fin ne sont pas des commandes */
        while (pack_left > 1 && ((pack_cmds >> ((pack_left - 1) * 8)) & 0xFF) == 0) pack_left--;
        pack_have = 0;
        pack_next();
        return;
    }
    pack_params[pack_have++] = value;
    pack_next();
}

void ds_gx_update_status(void) {
    u32 irq_mode = DS_MMIO_R32(DS_REG_GXSTAT) & 0xC0000000u;
    u32 status = 0x06000000u | box_result << 1
               | ((u32)pos_sp & 31u) << 8 | ((u32)proj_sp & 1u) << 13;
    if (DS_MMIO_R32(DS_REG_GXSTAT) != (irq_mode | status)) {
        DS_MMIO_W32(DS_REG_GXSTAT, irq_mode | status);
    }
}

void ds_gx_init(void) {
    m_id(&proj);
    m_id(&pos);
    m_id(&vec);
    m_id(&tex);
    update_clip();
    write_clip_readback();
    ds_gx_update_status();
}

/* ------------------------------------------------------------------ images des textures, figees avec la liste */
#define KB(n) ((n) * 1024u)

/* Une liste prete : polygones, textures et registres du moment de l'echange */
typedef struct {
    u8 tex[4][KB(128)], has_tex[4];
    u8 pal[6][KB(16)], has_pal[6];
    u32 disp3d, clear, cdepth, aref, flags;
    u16 toon[32], edge[8];
    int vx1, vy1, vx2, vy2;
} ListState;
static ListState render_state;
static int list_shown = 1;
static int list_fresh = 1;

/* ------------------------------------------------------------------ textures */
static const ListState *cur_state;

static inline s32 floor_coord(float v) { s32 i = (s32)v; return i - (v < (float)i); }

static inline const u8 *tex_ptr(u32 byte) {
    u32 slot = (byte >> 17) & 3;
    return cur_state->has_tex[slot] ? cur_state->tex[slot] + (byte & 0x1FFFF) : 0;
}
static inline const u8 *pal_ptr(u32 byte) {
    u32 slot = (byte >> 14) % 6;
    return cur_state->has_pal[slot] ? cur_state->pal[slot] + (byte & 0x3FFF) : 0;
}

static u16 palette_color(u32 byte) {
    const u8 *entry = pal_ptr(byte);
    return entry ? read_le16(entry) & 0x7fff : 0;
}

/* renvoie 0 si transparent ; sinon alpha sur 5 bits en haut, couleur 555 */
static inline u32 texel(u32 texparam, u32 palbase, s32 s, s32 t) {
    u32 fmt = (texparam >> 26) & 7;
    u32 w = 8u << ((texparam >> 20) & 7), h = 8u << ((texparam >> 23) & 7);
    if (texparam & (1u << 16)) {
        if ((texparam & (1u << 18)) && (s & w)) s = ~s;
        s &= w - 1;
    } else s = s < 0 ? 0 : s >= (s32)w ? (s32)w - 1 : s;
    if (texparam & (1u << 17)) {
        if ((texparam & (1u << 19)) && (t & h)) t = ~t;
        t &= h - 1;
    } else t = t < 0 ? 0 : t >= (s32)h ? (s32)h - 1 : t;
    u32 base = (texparam & 0xFFFF) << 3;
    u32 c0trans = (texparam >> 29) & 1;
    u32 pb = palbase << 4;
    switch (fmt) {
    case 1: {
        const u8 *p = tex_ptr(base + t * w + s);
        if (!p) return 0;
        u32 idx = *p & 31, a = *p >> 5;
        const u8 *q = pal_ptr(pb + idx * 2);
        if (!q || !a) return 0;
        return (read_le16(q) & 0x7FFF) | ((a * 4 + a / 2) << 16);
    }
    case 2: {
        const u8 *p = tex_ptr(base + (t * w + s) / 4);
        if (!p) return 0;
        u32 idx = (*p >> (((t * w + s) & 3) * 2)) & 3;
        if (c0trans && !idx) return 0;
        const u8 *q = pal_ptr((palbase << 3) + idx * 2);
        return q ? (read_le16(q) & 0x7FFF) | (31u << 16) : 0;
    }
    case 3: {
        const u8 *p = tex_ptr(base + (t * w + s) / 2);
        if (!p) return 0;
        u32 idx = (*p >> (((t * w + s) & 1) * 4)) & 15;
        if (c0trans && !idx) return 0;
        const u8 *q = pal_ptr(pb + idx * 2);
        return q ? (read_le16(q) & 0x7FFF) | (31u << 16) : 0;
    }
    case 4: {
        const u8 *p = tex_ptr(base + t * w + s);
        if (!p) return 0;
        if (c0trans && !*p) return 0;
        const u8 *q = pal_ptr(pb + *p * 2);
        return q ? (read_le16(q) & 0x7FFF) | (31u << 16) : 0;
    }
    case 5: {
        u32 bx = s >> 2, by = t >> 2;
        u32 off = base + (by * (w >> 2) + bx) * 4;
        const u8 *p = tex_ptr(off);
        if (!p) return 0;
        u32 code = (p[t & 3] >> ((s & 3) * 2)) & 3;
        u32 slotoff = off & 0x1FFFF;
        u32 idxbase = 0x20000 + ((off >> 17) == 2 ? 0x10000 : 0) + slotoff / 2;
        const u8 *ip = tex_ptr(idxbase & ~1u);
        if (!ip) return 0;
        u16 info = read_le16(ip);
        u32 pa = pb + (info & 0x3FFF) * 4;
        u32 mode = info >> 14;
        switch (code) {
        case 0: return palette_color(pa) | (31u << 16);
        case 1: return palette_color(pa + 2) | (31u << 16);
        case 2:
            if (mode == 0 || mode == 2) return palette_color(pa + 4) | (31u << 16);
            {
                u32 a = palette_color(pa), b = palette_color(pa + 2), r;
                if (mode == 1) r = ((a & 31) + (b & 31)) / 2 | ((((a >> 5) & 31) + ((b >> 5) & 31)) / 2) << 5 | ((((a >> 10) & 31) + ((b >> 10) & 31)) / 2) << 10;
                else r = ((a & 31) * 5 + (b & 31) * 3) / 8 | ((((a >> 5) & 31) * 5 + ((b >> 5) & 31) * 3) / 8) << 5 | ((((a >> 10) & 31) * 5 + ((b >> 10) & 31) * 3) / 8) << 10;
                return r | (31u << 16);
            }
        default:
            if (mode == 0 || mode == 1) return 0;
            if (mode == 2) return palette_color(pa + 6) | (31u << 16);
            {
                u32 a = palette_color(pa), b = palette_color(pa + 2);
                u32 r = ((a & 31) * 3 + (b & 31) * 5) / 8 | ((((a >> 5) & 31) * 3 + ((b >> 5) & 31) * 5) / 8) << 5 | ((((a >> 10) & 31) * 3 + ((b >> 10) & 31) * 5) / 8) << 10;
                return r | (31u << 16);
            }
        }
    }
    case 6: {
        const u8 *p = tex_ptr(base + t * w + s);
        if (!p) return 0;
        u32 idx = *p & 7, a = *p >> 3;
        const u8 *q = pal_ptr(pb + idx * 2);
        if (!q || !a) return 0;
        return (read_le16(q) & 0x7FFF) | (a << 16);
    }
    case 7: {
        const u8 *p = tex_ptr(base + (t * w + s) * 2);
        if (!p) return 0;
        u16 c = read_le16(p);
        if (!(c & 0x8000)) return 0;
        return (c & 0x7FFF) | (31u << 16);
    }
    }
    return 0;
}

/* ------------------------------------------------------------------ textures decodees, gardees tant que la VRAM ne change pas */
#define TEX_TABLE 4096
#define TEX_ARENA (40u * 1024 * 1024 / 4)
typedef struct {
    u32 key, pal, scale;
    const u32 *pixels;
} TexEntry;
static TexEntry tex_table[TEX_TABLE];
static u32 tex_arena[TEX_ARENA];
static u32 tex_used;
static u8 seen_tex[4][KB(128)], seen_pal[6][KB(16)], seen_has_tex[4], seen_has_pal[6];

void ds_gx_invalidate_textures(void) {
    memset(tex_table, 0, sizeof tex_table);
    tex_used = 0;
    list_fresh = 1;
}

static void tex_cache_check(void) {
    const ListState *st = cur_state;
    int same = 1;
    for (int i = 0; i < 4 && same; i++)
        same = seen_has_tex[i] == st->has_tex[i] && (!st->has_tex[i] || memcmp(seen_tex[i], st->tex[i], KB(128)) == 0);
    for (int i = 0; i < 6 && same; i++)
        same = seen_has_pal[i] == st->has_pal[i] && (!st->has_pal[i] || memcmp(seen_pal[i], st->pal[i], KB(16)) == 0);
    if (same) return;
    for (int i = 0; i < 4; i++) {
        seen_has_tex[i] = st->has_tex[i];
        if (st->has_tex[i]) memcpy(seen_tex[i], st->tex[i], KB(128));
    }
    for (int i = 0; i < 6; i++) {
        seen_has_pal[i] = st->has_pal[i];
        if (st->has_pal[i]) memcpy(seen_pal[i], st->pal[i], KB(16));
    }
    memset(tex_table, 0, sizeof tex_table);
    tex_used = 0;
}

/* Une texture en RGBA 8 bits ; 0 si elle ne tient plus dans le cache. Appele avant le dessin, par un seul fil. */
static const u32 *tex_decoded(u32 texparam, u32 pal, u32 *scale) {
    *scale = 1;
    u32 key = texparam & 0x3FF0FFFFu; /* sans repetition ni miroir, qui se font a la lecture */
    u32 at = ((key * 2654435761u) ^ (pal * 40503u)) >> 20;
    for (int probe = 0; probe < TEX_TABLE; probe++, at = (at + 1) & (TEX_TABLE - 1)) {
        TexEntry *e = &tex_table[at];
        if (e->pixels) {
            if (e->key == key && e->pal == pal) {
                *scale = e->scale;
                return e->pixels;
            }
            continue;
        }
        u32 w = 8u << ((key >> 20) & 7), h = 8u << ((key >> 23) & 7);
        if (tex_used + w * h > TEX_ARENA) return 0;
        u32 *out = tex_arena + tex_used;
        for (u32 t = 0; t < h; t++) {
            for (u32 s = 0; s < w; s++) {
                u32 c = texel(key, pal, s, t);
                u32 a = c >> 16;
                out[t * w + s] = a ? ((c & 31) * 255 / 31) | (((c >> 5) & 31) * 255 / 31) << 8 | (((c >> 10) & 31) * 255 / 31) << 16 | (a * 255 / 31) << 24 : 0;
            }
        }
        tex_used += w * h;
        e->key = key;
        e->pal = pal;
        const u32 *replacement = ds_texture_pack_active() ? ds_texture_replacement(out, w, h, scale) : NULL;
        e->scale = *scale;
        e->pixels = replacement ? replacement : out;
        return e->pixels;
    }
    return 0;
}

static inline s32 wrap_coord(s32 c, s32 size, int repeat, int flip) {
    if (repeat) {
        if (flip && (c & size)) c = ~c;
        return c & (size - 1);
    }
    return c < 0 ? 0 : c >= size ? size - 1 : c;
}

/* ------------------------------------------------------------------ rasterisation a la definition demandee */
static u32 native_color[DS_SCREEN_PIXELS];
static float native_depth[DS_SCREEN_PIXELS];
static u8 native_id[DS_SCREEN_PIXELS];
static u32 *color_buf = native_color;
static float *z_buf = native_depth;
static u8 *id_buf = native_id;
static int raster_scale = 1, raster_width = DS_SCREEN_WIDTH, raster_height = DS_SCREEN_HEIGHT;
static int raster_margin;
static bool rendered_wide;
static bool wide_ready[2];
static GxRasterBackend raster_backend;

bool ds_gx_set_render_mode(int scale, bool wide) {
    if (scale < 1 || scale > DS_MAX_RENDER_SCALE) return false;
    u32 *color = native_color;
    float *depth = native_depth;
    u8 *id = native_id;
    Poly (*wide_lists)[MAX_POLYS] = wide_polys;
    if (wide && !wide_lists) {
        wide_lists = malloc(2 * sizeof *wide_lists);
        if (!wide_lists) return false;
    }
    if (scale > 1 || wide) {
        size_t count = (size_t)(wide ? DS_WIDE_WIDTH : DS_SCREEN_WIDTH) * DS_SCREEN_HEIGHT * scale * scale;
        color = malloc(count * sizeof *color);
        depth = malloc(count * sizeof *depth);
        id = malloc(count * sizeof *id);
        if (!color || !depth || !id) {
            free(color);
            free(depth);
            free(id);
            if (wide_lists != wide_polys) free(wide_lists);
            return false;
        }
    }
    if (wide && !wide_polys) {
        memset(wide_ready, 0, sizeof wide_ready);
        memset(wide_count, 0, sizeof wide_count);
        memset(has_perspective, 0, sizeof has_perspective);
    }
    if (color_buf != native_color) {
        free(color_buf);
        free(z_buf);
        free(id_buf);
    }
    if (!wide) free(wide_polys);
    wide_polys = wide ? wide_lists : NULL;
    color_buf = color;
    z_buf = depth;
    id_buf = id;
    raster_scale = scale;
    raster_width = DS_SCREEN_WIDTH * scale;
    raster_height = DS_SCREEN_HEIGHT * scale;
    list_fresh = 1;
    return true;
}

bool ds_gx_set_scale(int scale) {
    return ds_gx_set_render_mode(scale, false);
}

bool ds_gx_wide_scene(void) {
    return wide_polys && wide_ready[list_shown] && has_perspective[list_shown];
}

int ds_gx_scale(void) {
    return raster_scale;
}

void ds_gx_set_backend(GxRasterBackend render) {
    raster_backend = render;
    list_fresh = 1;
}

typedef GxScreenVertex SV;
static GxRasterPoly prep[MAX_POLYS];
static u32 toon8[32], edge8[8];
typedef struct { const Poly *polys; int n; } Raster;

static void prepare_polys(const Raster *ra) {
    const ListState *st = cur_state;
    float vw = (float)(st->vx2 - st->vx1 + 1), vh = (float)(st->vy2 - st->vy1 + 1);
    for (int n = 0; n < ra->n; n++) {
        const Poly *p = &ra->polys[n];
        GxRasterPoly *q = &prep[n];
        q->n = p->n;
        q->attr = p->attr;
        q->translucent = p->translucent;
        float ymin = 1e9f, ymax = -1e9f;
        for (int i = 0; i < p->n; i++) {
            const Vtx *v = &p->v[i];
            SV *o = &q->sv[i];
            float iw = v->w > 1e-6f || v->w < -1e-6f ? 1.0f / v->w : 1e6f;
            o->sx = (raster_margin + st->vx1 + (v->x * iw + 1.0f) * 0.5f * vw) * raster_scale;
            o->sy = (DS_SCREEN_HEIGHT - st->vy1 - (v->y * iw + 1.0f) * 0.5f * vh) * raster_scale;
            o->iw = iw;
            o->zw = v->z * iw;
            o->rw = v->r * iw;
            o->gw = v->g * iw;
            o->bw = v->b * iw;
            o->sw = v->s * iw;
            o->tw = v->t * iw;
            if (o->sy < ymin) ymin = o->sy;
            if (o->sy > ymax) ymax = o->sy;
        }
        q->y0 = ymin < 0 ? 0 : ymin > raster_height ? raster_height : (int)ymin;
        q->y1 = ymax < 0 ? -1 : ymax >= raster_height ? raster_height - 1 : (int)ymax;
        u32 texp = p->tex, fmt = (texp >> 26) & 7;
        q->tex_scale = 1;
        q->texels = (st->disp3d & 1) && fmt ? tex_decoded(texp, p->pal, &q->tex_scale) : 0;
        q->tex_w = (s32)(q->tex_scale << (3 + ((texp >> 20) & 7)));
        q->tex_h = (s32)(q->tex_scale << (3 + ((texp >> 23) & 7)));
        q->rep_s = (texp >> 16) & 1;
        q->rep_t = (texp >> 17) & 1;
        q->flip_s = (texp >> 18) & 1;
        q->flip_t = (texp >> 19) & 1;
        q->alpha_tex = fmt == 1 || fmt == 6;
    }
}

static void draw_poly(const GxRasterPoly *q) {
    int y0 = q->y0, y1 = q->y1;
    const ListState *st = cur_state;
    const SV *sv = q->sv;
    int clip_x0 = rendered_wide ? 0 : st->vx1 * raster_scale;
    int clip_x1 = rendered_wide ? raster_width - 1 : (st->vx2 + 1) * raster_scale - 1;
    u32 attr = q->attr;
    u32 mode = (attr >> 4) & 3;
    if (mode == 3) return; /* ombres : non gerees */
    u32 raw_alpha = (attr >> 16) & 31;
    int wire = raw_alpha == 0;
    u32 palpha = wire ? 255 : raw_alpha * 255 / 31;
    u8 pid = (attr >> 24) & 63;
    u32 disp = st->disp3d;
    int blend_on = (disp >> 3) & 1;
    int alpha_test = (disp >> 2) & 1;
    int highlight = (disp >> 1) & 1;
    u32 aref = st->aref * 255 / 31;
    int update_depth = !q->translucent || ((attr >> 11) & 1);
    int depth_equal = (attr >> 14) & 1;
    int wmode = st->flags & 2;
    const u32 *texels = q->texels;
    s32 tw = q->tex_w, th = q->tex_h;
    for (int y = y0; y <= y1; y++) {
        float fy = y + 0.5f;
        float xl = 1e9f, xr = -1e9f;
        SV l, r;
        for (int i = 0; i < q->n; i++) {
            const SV *a = &sv[i], *b = &sv[(i + 1) % q->n];
            if ((a->sy <= fy) == (b->sy <= fy)) continue;
            float t = (fy - a->sy) / (b->sy - a->sy);
            float x = a->sx + (b->sx - a->sx) * t;
#define MIXV(o) o.iw = a->iw + (b->iw - a->iw) * t; o.zw = a->zw + (b->zw - a->zw) * t; o.rw = a->rw + (b->rw - a->rw) * t; o.gw = a->gw + (b->gw - a->gw) * t; o.bw = a->bw + (b->bw - a->bw) * t; o.sw = a->sw + (b->sw - a->sw) * t; o.tw = a->tw + (b->tw - a->tw) * t;
            if (x < xl) { xl = x; MIXV(l) }
            if (x > xr) { xr = x; MIXV(r) }
        }
        if (xl > xr) continue;
        int x0 = xl < clip_x0 ? clip_x0 : (int)(xl + 0.5f);
        int x1 = xr > clip_x1 + 1 ? clip_x1 : (int)(xr + 0.5f) - 1;
        if (x0 > x1) continue;
        float di = xr > xl ? 1.0f / (xr - xl) : 0;
        float diw = (r.iw - l.iw) * di, dzw = (r.zw - l.zw) * di, drw = (r.rw - l.rw) * di, dgw = (r.gw - l.gw) * di, dbw = (r.bw - l.bw) * di, dsw = (r.sw - l.sw) * di, dtw = (r.tw - l.tw) * di;
        float start = x0 + 0.5f - xl;
        float iw = l.iw + diw * start, zw = l.zw + dzw * start, rw = l.rw + drw * start, gw = l.gw + dgw * start, bw = l.bw + dbw * start, sw = l.sw + dsw * start, tcw = l.tw + dtw * start;
        u32 *colors = color_buf + y * raster_width;
        float *depths = z_buf + y * raster_width;
        u8 *ids = id_buf + y * raster_width;
        for (int x = x0; x <= x1; x++, iw += diw, zw += dzw, rw += drw, gw += dgw, bw += dbw, sw += dsw, tcw += dtw) {
            float w = 1.0f / iw;
            /* z/w varie lineairement a l'ecran ; mode W de l'echange : la profondeur est w */
            float z = wmode ? w : zw;
            if (depth_equal ? (z > depths[x] + 0.002f || z < depths[x] - 0.002f) : z >= depths[x]) continue;
            if (wire && x - x0 >= 1 && x1 - x >= 1 && y - y0 >= 1 && y1 - y >= 1) continue;
            s32 cr = (s32)(rw * w * 8.2258f), cg = (s32)(gw * w * 8.2258f), cb = (s32)(bw * w * 8.2258f);
            cr = cr < 0 ? 0 : cr > 255 ? 255 : cr;
            cg = cg < 0 ? 0 : cg > 255 ? 255 : cg;
            cb = cb < 0 ? 0 : cb > 255 ? 255 : cb;
            if (mode == 2) {
                /* ombrage par la table de toon, indexee par le rouge du sommet */
                u32 toon = toon8[cr >> 3];
                if (highlight) {
                    s32 base = cr;
                    cr = base + (s32)(toon & 255);
                    cg = base + (s32)((toon >> 8) & 255);
                    cb = base + (s32)((toon >> 16) & 255);
                    cr = cr > 255 ? 255 : cr;
                    cg = cg > 255 ? 255 : cg;
                    cb = cb > 255 ? 255 : cb;
                } else {
                    cr = toon & 255;
                    cg = (toon >> 8) & 255;
                    cb = (toon >> 16) & 255;
                }
            }
            u32 a = palpha;
            if (texels) {
                float s = sw * w * q->tex_scale, t = tcw * w * q->tex_scale;
                s32 u = wrap_coord(floor_coord(s), tw, q->rep_s, q->flip_s), v = wrap_coord(floor_coord(t), th, q->rep_t, q->flip_t);
                u32 c = texels[v * tw + u];
                if (!c) continue;
                u32 tr = c & 255;
                u32 tg = (c >> 8) & 255;
                u32 tb = (c >> 16) & 255;
                u32 ta = c >> 24;
                /* bord d'une texture a trous : net, sans halo */
                if (!q->alpha_tex) {
                    if (ta < 128) continue;
                    ta = 255;
                }
                if (mode == 1) {
                    cr = (tr * ta + cr * (255 - ta)) / 255;
                    cg = (tg * ta + cg * (255 - ta)) / 255;
                    cb = (tb * ta + cb * (255 - ta)) / 255;
                } else {
                    cr = (cr * tr + 127) / 255;
                    cg = (cg * tg + 127) / 255;
                    cb = (cb * tb + 127) / 255;
                    a = (a * ta + 127) / 255;
                }
            }
            if (alpha_test && a <= aref) continue;
            if (!a) continue;
            u32 d = colors[x];
            if (blend_on && a < 255 && (d >> 24)) {
                u32 inv = 255 - a;
                cr = (cr * a + (d & 255) * inv) / 255;
                cg = (cg * a + ((d >> 8) & 255) * inv) / 255;
                cb = (cb * a + ((d >> 16) & 255) * inv) / 255;
                if ((d >> 24) > a) a = d >> 24;
            }
            colors[x] = (u32)cr | ((u32)cg << 8) | ((u32)cb << 16) | (a << 24);
            if (update_depth) depths[x] = z;
            ids[x] = pid;
        }
    }
}

static GxRasterState raster_state(void) {
    const ListState *st = cur_state;
    u32 c = st->clear;
    u32 color = ((c & 31) * 255 / 31) | (((c >> 5) & 31) * 255 / 31) << 8 | (((c >> 10) & 31) * 255 / 31) << 16 | (((c >> 16) & 31) * 255 / 31) << 24;
    float zclear = st->cdepth / 16383.5f - 1.0f;
    if (st->cdepth == 0x7FFF) zclear = 1.0001f;
    if (st->flags & 2) zclear = 1e30f;
    GxRasterState state = {
        .disp = st->disp3d, .flags = st->flags, .aref = st->aref * 255 / 31,
        .clear_color = color, .clear_depth = zclear,
        .x0 = rendered_wide ? 0 : st->vx1 * raster_scale,
        .x1 = rendered_wide ? raster_width - 1 : (st->vx2 + 1) * raster_scale - 1,
        .width = raster_width, .height = raster_height
    };
    memcpy(state.toon, toon8, sizeof state.toon);
    return state;
}

static void clear_frame(const GxRasterState *state) {
    u8 clear_id = (cur_state->clear >> 24) & 63;
    for (int i = 0; i < raster_width * raster_height; i++) {
        color_buf[i] = state->clear_color;
        z_buf[i] = state->clear_depth;
        id_buf[i] = clear_id;
    }
}

static void raster_frame(const Raster *ra) {
    for (int pass = 0; pass < 2; pass++) {
        for (int i = 0; i < ra->n; i++) {
            if (prep[i].y0 <= prep[i].y1 && prep[i].translucent == pass) {
                draw_poly(&prep[i]);
            }
        }
    }
}

/* contours : un pixel dont le voisin plus lointain appartient a un autre polygone */
static void draw_edges(void) {
    const int step = 1;
    for (int y = step; y < raster_height - step; y++) {
        for (int x = step; x < raster_width - step; x++) {
            int at = y * raster_width + x;
            u8 id = id_buf[at];
            float z = z_buf[at];
            int n[4] = {at - step, at + step, at - step * raster_width, at + step * raster_width};
            for (int i = 0; i < 4; i++) {
                if (id_buf[n[i]] != id && z < z_buf[n[i]]) {
                    color_buf[at] = (color_buf[at] & 0xFF000000u) | edge8[id >> 3];
                    break;
                }
            }
        }
    }
}


const u32 *ds_gx_render_view(bool wide) {
    wide = wide && ds_gx_wide_scene();
    if (!list_fresh && wide == rendered_wide) return color_buf;
    list_fresh = 0;
    rendered_wide = wide;
    raster_width = (wide ? DS_WIDE_WIDTH : DS_SCREEN_WIDTH) * raster_scale;
    raster_margin = wide ? DS_WIDE_MARGIN : 0;
    cur_state = &render_state;
    Raster ra = wide ? (Raster){wide_polys[list_shown], wide_count[list_shown]}
                     : (Raster){polys[list_shown], poly_count[list_shown]};
    for (int i = 0; i < 32; i++) {
        u32 c = cur_state->toon[i];
        toon8[i] = ((c & 31) * 255 / 31) | (((c >> 5) & 31) * 255 / 31) << 8 | (((c >> 10) & 31) * 255 / 31) << 16;
    }
    for (int i = 0; i < 8; i++) {
        u32 c = cur_state->edge[i];
        edge8[i] = ((c & 31) * 255 / 31) | (((c >> 5) & 31) * 255 / 31) << 8 | (((c >> 10) & 31) * 255 / 31) << 16;
    }
    tex_cache_check();
    prepare_polys(&ra);
    GxRasterState state = raster_state();
    if (raster_backend && raster_backend(&state, prep, ra.n, color_buf)) return color_buf;
    clear_frame(&state);
    raster_frame(&ra);
    if (cur_state->disp3d & 0x20) draw_edges();
    return color_buf;
}

const u32 *ds_gx_render(void) {
    return ds_gx_render_view(false);
}

/* Latch the geometry list and texture banks at VBlank. */
void ds_gx_begin_frame(void) {
    if (!swap_pending) return;
    swap_pending = 0;
    ListState *st = &render_state;
    for (int i = 0; i < 4; i++) {
        const u8 *src = ds_ppu_tex_slot(i);
        st->has_tex[i] = src != NULL;
        if (src) memcpy(st->tex[i], src, KB(128));
    }
    for (int i = 0; i < 6; i++) {
        const u8 *src = ds_ppu_texpal_slot(i);
        st->has_pal[i] = src != NULL;
        if (src) memcpy(st->pal[i], src, KB(16));
    }
    st->disp3d = DS_MMIO_R16(DS_REG_DISPCNT + 0x60);
    st->clear = DS_MMIO_R32(DS_REG_DISPCNT + 0x350);
    st->cdepth = DS_MMIO_R16(DS_REG_DISPCNT + 0x354) & 0x7FFF;
    st->aref = DS_MMIO_R8(DS_REG_DISPCNT + 0x340) & 31;
    st->flags = swap_flags;
    for (int i = 0; i < 32; i++) st->toon[i] = DS_MMIO_R16(DS_REG_DISPCNT + 0x380 + 2 * i);
    for (int i = 0; i < 8; i++) st->edge[i] = DS_MMIO_R16(DS_REG_DISPCNT + 0x330 + 2 * i);
    st->vx1 = vp_x1;
    st->vy1 = vp_y1;
    st->vx2 = vp_x2;
    st->vy2 = vp_y2;
    DS_MMIO_W16(DS_REG_DISPCNT + 0x604, (u16)poly_count[build]);
    int old = list_shown;
    list_shown = build;
    build = old;
    list_fresh = 1;
    poly_count[build] = 0;
    wide_ready[list_shown] = wide_polys != NULL;
    wide_count[build] = 0;
    has_perspective[build] = false;
}
