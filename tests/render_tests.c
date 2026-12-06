#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ds_host_file.h"
#include "ds_mem.h"
#include "ds_mmio.h"
#include "gx_raster.h"
#include "hardware.h"
#include "texture_pack.h"
#ifdef LSW2_TEST_METAL
#include <SDL3/SDL.h>
#include "gx_metal.h"
#endif

#define CHECK(cond) do { \
    if (!(cond)) { \
        fprintf(stderr, "%s:%d: %s failed\n", __FILE__, __LINE__, #cond); \
        return false; \
    } \
} while (0)

static const char pack_dir[] = "m7-texture-fixtures";

static void fixture_path(char *path, size_t size, const u32 *pixels) {
    snprintf(path, size, "%s/%016" PRIx64 ".rgba", pack_dir, ds_texture_key(pixels, 8, 8));
}

static bool pack_test(void) {
    u32 original[64], missing[64] = {0}, invalid[64] = {1};
    u8 fixture[16 + 16 * 16 * 4] = {'L', 'S', 'W', '2', 'R', 'G', 'B', 'A', 16, 0, 0, 0, 16};
    for (size_t i = 0; i < 64; i++) original[i] = UINT32_C(0xff00ff00);
    for (size_t i = 16; i < sizeof fixture; i += 4) {
        fixture[i] = 255;
        fixture[i + 2] = 255;
        fixture[i + 3] = ((i - 16) / 4) % 16 < 4 ? 0 : 255;
    }
    char match_path[128], invalid_path[128];
    fixture_path(match_path, sizeof match_path, original);
    fixture_path(invalid_path, sizeof invalid_path, invalid);
    CHECK(ds_host_write_atomic(match_path, fixture, sizeof fixture));
    CHECK(ds_host_write_atomic(invalid_path, fixture, sizeof fixture - 1));

    u32 scale;
    CHECK(!ds_texture_pack_active());
    CHECK(!ds_texture_replacement(original, 8, 8, &scale) && scale == 1);
    ds_texture_pack_open(pack_dir, false);
    CHECK(ds_texture_pack_active());
    const u32 *match = ds_texture_replacement(original, 8, 8, &scale);
    CHECK(match && scale == 2 && match[255] == UINT32_C(0xffff00ff));
    CHECK(ds_texture_replacement(original, 8, 8, &scale) == match);
    CHECK(!ds_texture_replacement(missing, 8, 8, &scale) && scale == 1);
    CHECK(!ds_texture_replacement(invalid, 8, 8, &scale) && scale == 1);
    CHECK(remove(invalid_path) == 0);
    return true;
}

static void command(u32 opcode, u32 value) {
    ds_gx_write(DS_REG_DISPCNT + 0x400 + opcode * 4, value);
}

static void vertex(int x, int y, int z, int s, int t) {
    command(0x22, (u16)s | (u32)(u16)t << 16);
    command(0x23, (u16)x | (u32)(u16)y << 16);
    command(0x23, (u16)z);
}

static void quad(int left, int right, int z, u32 color, u32 alpha, u32 tex) {
    command(0x20, color);
    command(0x29, 0xc0 | alpha << 16);
    command(0x2a, tex);
    command(0x40, 1);
    vertex(left, 3072, z, 0, 0);
    vertex(left, -3072, z, 0, 128);
    vertex(right, -3072, z, 128, 128);
    vertex(right, 3072, z, 128, 0);
    command(0x41, 0);
}

static void synthetic_scene(bool edges) {
    DS_MMIO_W8(DS_REG_VRAMCNT_A, 0x80);
    ds_ppu_remap_vram();
    u8 *texture = DS_PTR(u8, 0x06800000u);
    for (int i = 0; i < 64; i++) {
        texture[i * 2] = 0xe0;
        texture[i * 2 + 1] = 0x83;  /* opaque green in direct color format */
    }
    DS_MMIO_W8(DS_REG_VRAMCNT_A, 0x83);
    ds_ppu_remap_vram();

    DS_MMIO_W32(DS_REG_DISPCNT, 0x10108);  /* Engine A 3D on BG0 */
    DS_MMIO_W32(DS_REG_DISPCNT_SUB, 0x10000);
    *DS_PTR(u16, DS_PAL_BASE + 0x400) = 0x03ff;  /* gold backdrop on engine B */
    DS_MMIO_W16(DS_REG_DISPCNT + 0x60, edges ? 0x29 : 9);
    DS_MMIO_W32(DS_REG_DISPCNT + 0x350, 31u << 16);
    DS_MMIO_W16(DS_REG_DISPCNT + 0x354, 0x7fff);

    quad(-3072, 3072, 1024, 0x001f, 31, 0);
    quad(-2048, 1024, -1024, 0x7fff, 31, 7u << 26);
    quad(-1024, 512, 0, 0x03ff, 31, 0);  /* obscured by the nearer texture */
    quad(0, 2048, -2048, 0x7c00, 15, 0);
    command(0x20, 0x7fff);
    command(0x29, 0x1f00c0);
    command(0x40, 0);
    vertex(1024, -3184, 0, 0, 0);
    vertex(3008, -3184, 0, 0, 0);
    vertex(3008, -3872, 0, 0, 0);
    command(0x41, 0);
    command(0x50, 1);
    ds_gx_begin_frame();
}

static bool compare_screens(int scale, bool metal) {
#ifndef LSW2_TEST_METAL
    (void)metal;
#endif
    const size_t count = (size_t)DS_SCREEN_PIXELS * scale * scale;
    const int width = DS_SCREEN_WIDTH * scale;
    u32 *reference = malloc(count * 4 * sizeof *reference);
    CHECK(reference);
    u32 *reference_bottom = reference + count, *top = reference + count * 2, *bottom = top + count;
    CHECK(ds_gx_set_scale(scale));
    DS_MMIO_W16(DS_REG_POWCNT1, 0x8000);
    ds_gx_set_backend(NULL);
    ds_ppu_render_scaled(reference, reference_bottom, scale, false);
    CHECK(reference[96 * scale * width + 16 * scale] == 0xff000000);
    CHECK(reference[96 * scale * width + 48 * scale] == 0xff0000fe);
    CHECK(reference[96 * scale * width + 80 * scale] == 0xff0000fe);
    CHECK(reference[96 * scale * width + 96 * scale] == 0xfffe00fe);
    CHECK(reference[96 * scale * width + 160 * scale] == 0xff7a0083);
    CHECK(reference_bottom[0] == 0xff00ffff);
    if (scale > 1) {
        unsigned mixed = 0;
        for (int y = 168; y < 192; y++) {
            for (int x = 160; x < 224; x++) {
                size_t at = (size_t)y * scale * width + x * scale;
                mixed += reference[at] != reference[at + (scale - 1) * (width + 1)];
            }
        }
        CHECK(mixed > 0);
    }

#ifdef LSW2_TEST_METAL
    if (metal) ds_gx_set_backend(gx_metal_render);
#endif
    ds_ppu_render_scaled(top, bottom, scale, false);
    CHECK(memcmp(reference, top, count * sizeof *reference) == 0);
    CHECK(memcmp(reference_bottom, bottom, count * sizeof *reference_bottom) == 0);

    DS_MMIO_W16(DS_REG_POWCNT1, 0);
    ds_ppu_render_scaled(top, bottom, scale, false);
    CHECK(memcmp(reference, bottom, count * sizeof *reference) == 0);
    CHECK(memcmp(reference_bottom, top, count * sizeof *reference_bottom) == 0);
    free(reference);
    return true;
}

static bool wide_scene_test(GxRasterBackend backend) {
    CHECK(ds_gx_set_render_mode(1, true));
    ds_gx_set_backend(backend);
    DS_MMIO_W16(DS_REG_DISPCNT + 0x60, 0);
    command(0x10, 0);
    for (int i = 0; i < 16; i++) {
        command(0x16, i == 11 ? 2048 : i % 5 == 0 ? 4096 : 0);
    }
    quad(-1024, 1024, 0, 0x7c00, 31, 0);
    quad(4300, 5024, 0, 0x03e0, 31, 0);
    command(0x50, 1);
    ds_gx_begin_frame();

    CHECK(DS_MMIO_R16(DS_REG_DISPCNT + 0x604) == 1);
    CHECK(ds_gx_wide_scene());
    static u32 top[DS_WIDE_WIDTH * DS_SCREEN_HEIGHT], bottom[DS_SCREEN_PIXELS];
    DS_MMIO_W16(DS_REG_POWCNT1, 0x8000);
    ds_ppu_render_scaled(top, bottom, 1, true);
    const u32 *center = top + 96 * DS_WIDE_WIDTH + DS_WIDE_MARGIN;
    CHECK(center[95] == 0xff000000 && center[96] == 0xfffe0000);
    CHECK(center[159] == 0xfffe0000 && center[160] == 0xff000000);
    CHECK(center[270] == 0xff00fe00 && center[296] == 0xff000000);
    CHECK(bottom[0] == 0xff00ffff);

    DS_MMIO_W16(DS_REG_POWCNT1, 0);
    ds_ppu_render_scaled(top, bottom, 1, true);
    CHECK(top[0] == 0xff000000 && top[DS_WIDE_MARGIN] == 0xff00ffff);
    CHECK(bottom[96 * DS_SCREEN_WIDTH + 96] == 0xfffe0000);
    command(0x15, 0);
    return true;
}

#ifdef LSW2_TEST_METAL
static unsigned rendered, fallback;

static bool checked_metal(const GxRasterState *state, const GxRasterPoly *polys, int count, u32 *output) {
    bool ok = gx_metal_render(state, polys, count, output);
    if (ok) rendered++;
    else fallback++;
    return ok;
}

static bool metal_test(void) {
    CHECK(!gx_metal_init("test-driver-does-not-exist"));
    CHECK(compare_screens(1, true));  /* registered path safely falls back after device init fails */
    CHECK(gx_metal_init("metal"));
    CHECK(compare_screens(1, true) && compare_screens(2, true) && compare_screens(4, true));

    ds_gx_set_backend(checked_metal);
    (void)ds_gx_render();
    CHECK(rendered == 1 && fallback == 0);
    synthetic_scene(true);
    (void)ds_gx_render();
    CHECK(rendered == 1 && fallback == 1);
    CHECK(wide_scene_test(checked_metal));
    CHECK(rendered == 3 && fallback == 1);
    gx_metal_shutdown(true);
    return true;
}
#endif

static bool vram_overlap_remap_test(void) {
    static const u32 vram_regs[9] = {0, 1, 2, 3, 4, 5, 6, 8, 9};
    for (int i = 0; i < 9; i++) DS_MMIO_W8(DS_REG_VRAMCNT_A + vram_regs[i], 0);
    ds_ppu_remap_vram();

    DS_MMIO_W8(DS_REG_VRAMCNT_A + 5, 0x81); /* F -> 0x06000000 (16 KB) */
    DS_MMIO_W8(DS_REG_VRAMCNT_A + 6, 0x89); /* G -> 0x06004000 (16 KB) */
    DS_MMIO_W8(DS_REG_VRAMCNT_A + 2, 0x84); /* C -> 0x06200000 (128 KB) */
    ds_ppu_remap_vram();

    u32 *bank_f = DS_PTR(u32, 0x06000000u);
    u32 *bank_g = DS_PTR(u32, 0x06004000u);
    u32 *bank_c = DS_PTR(u32, 0x06200000u);
    for (u32 i = 0; i < 0x1000u; i++) {
        bank_f[i] = 0xF0000000u | i;
        bank_g[i] = 0x60000000u | i;
    }
    for (u32 i = 0; i < 0x8000u; i++) {
        bank_c[i] = 0xC0000000u | i;
    }

    /* Simulate func_0206dd60: C -> LCDC, C -> Main BG (overlapping F/G), F/G -> LCDC. */
    DS_MMIO_W8(DS_REG_VRAMCNT_A + 2, 0x80);
    ds_ppu_remap_vram();
    DS_MMIO_W8(DS_REG_VRAMCNT_A + 2, 0x81);
    ds_ppu_remap_vram();
    DS_MMIO_W8(DS_REG_VRAMCNT_A + 5, 0x80);
    ds_ppu_remap_vram();
    DS_MMIO_W8(DS_REG_VRAMCNT_A + 6, 0x80);
    ds_ppu_remap_vram();

    const u32 *c_main = DS_PTR(const u32, 0x06000000u);
    const u32 *f_lcdc = DS_PTR(const u32, 0x06890000u);
    const u32 *g_lcdc = DS_PTR(const u32, 0x06894000u);
    for (u32 i = 0; i < 0x1000u; i++) {
        CHECK(f_lcdc[i] == (0xF0000000u | i));
        CHECK(g_lcdc[i] == (0x60000000u | i));
    }
    for (u32 i = 0; i < 0x8000u; i++) {
        CHECK(c_main[i] == (0xC0000000u | i));
    }

    /* Simulate func_0206ded4: G -> Main BG, F -> Main BG, C -> LCDC, C -> Sub BG. */
    DS_MMIO_W8(DS_REG_VRAMCNT_A + 6, 0x89);
    ds_ppu_remap_vram();
    DS_MMIO_W8(DS_REG_VRAMCNT_A + 5, 0x81);
    ds_ppu_remap_vram();
    DS_MMIO_W8(DS_REG_VRAMCNT_A + 2, 0x80);
    ds_ppu_remap_vram();
    DS_MMIO_W8(DS_REG_VRAMCNT_A + 2, 0x84);
    ds_ppu_remap_vram();

    for (u32 i = 0; i < 0x1000u; i++) {
        CHECK(bank_f[i] == (0xF0000000u | i));
        CHECK(bank_g[i] == (0x60000000u | i));
    }
    for (u32 i = 0; i < 0x8000u; i++) {
        CHECK(bank_c[i] == (0xC0000000u | i));
    }

    for (int i = 0; i < 9; i++) DS_MMIO_W8(DS_REG_VRAMCNT_A + vram_regs[i], 0);
    ds_ppu_remap_vram();
    return true;
}

static bool capture_case(int scale, bool pre_wide) {
    CHECK(ds_gx_set_render_mode(scale, pre_wide));
    ds_gx_set_backend(NULL);
    synthetic_scene(false);
    DS_MMIO_W16(DS_REG_POWCNT1, 0x8000);
    if (pre_wide) {
        static u32 wide_top[DS_WIDE_WIDTH * DS_SCREEN_HEIGHT], wide_bot[DS_SCREEN_PIXELS];
        command(0x10, 0);
        for (int i = 0; i < 16; i++) {
            command(0x16, i == 11 ? 2048 : i % 5 == 0 ? 4096 : 0);
        }
        quad(-2048, 2048, 0, 0x001f, 31, 0);
        command(0x50, 1);
        ds_gx_begin_frame();
        ds_ppu_render_scaled(wide_top, wide_bot, 1, true);
        command(0x10, 0);
        command(0x15, 0);
        synthetic_scene(false);
    }

    /* Darken Master Brightness to confirm capture runs pre-brightness. */
    DS_MMIO_W16(DS_REG_DISPCNT + 0x6Cu, 0x8010u);
    DS_MMIO_W8(DS_REG_VRAMCNT_A + 2, 0x80); /* Bank C -> LCDC */
    ds_ppu_remap_vram();
    DS_MMIO_W32(DS_REG_DISPCAPCNT, 0x80360808u); /* 256x192, Bank C, ofs 0x8000 */
    ds_ppu_capture();
    CHECK((DS_MMIO_R32(DS_REG_DISPCAPCNT) & 0x80000000u) == 0u);

    const u16 *cap = DS_PTR(const u16, 0x06848000u);
    u16 px_bg = cap[96 * 256 + 16];
    u16 px_red = cap[96 * 256 + 48];
    u16 px_mag = cap[96 * 256 + 96];
    u16 px_blend = cap[96 * 256 + 160];
    CHECK(px_bg == 0x8000u);
    CHECK(px_red == 0x801Fu);
    CHECK(px_mag == 0xFC1Fu);
    CHECK((px_blend & 0x8000u) != 0u && (px_blend & 31u) > 0u && ((px_blend >> 10) & 31u) > 0u);

    /* Remap Bank C -> Main BG and wipe BG2 (captured) against BG0 (3D) via WIN0. */
    DS_MMIO_W8(DS_REG_VRAMCNT_A + 2, 0x81);
    ds_ppu_remap_vram();
    DS_MMIO_W16(DS_REG_DISPCNT + 0x6Cu, 0u);
    DS_MMIO_W32(DS_REG_DISPCNT, 0x1250Du);       /* Mode 5, BG0+BG2+WIN0, 3D on */
    DS_MMIO_W16(DS_REG_DISPCNT + 0x0Cu, 0x6286u); /* BG2 direct-color bitmap at 0x8000 */
    DS_MMIO_W16(DS_REG_DISPCNT + 0x20u, 0x0100u);
    DS_MMIO_W16(DS_REG_DISPCNT + 0x22u, 0u);
    DS_MMIO_W16(DS_REG_DISPCNT + 0x24u, 0u);
    DS_MMIO_W16(DS_REG_DISPCNT + 0x26u, 0x0100u);
    DS_MMIO_W32(DS_REG_DISPCNT + 0x28u, 0u);
    DS_MMIO_W32(DS_REG_DISPCNT + 0x2Cu, 0u);
    DS_MMIO_W16(DS_REG_DISPCNT + 0x40u, 128u);    /* WIN0H: x = 0..128 */
    DS_MMIO_W16(DS_REG_DISPCNT + 0x44u, 192u);    /* WIN0V: y = 0..192 */
    DS_MMIO_W16(DS_REG_DISPCNT + 0x48u, 0x0001u); /* WININ: BG0 */
    DS_MMIO_W16(DS_REG_DISPCNT + 0x4Au, 0x0004u); /* WINOUT: BG2 */

    const size_t count = (size_t)DS_SCREEN_PIXELS * (size_t)scale * (size_t)scale;
    const int width = DS_SCREEN_WIDTH * scale;
    u32 *top = malloc(count * 2u * sizeof *top);
    CHECK(top);
    u32 *bottom = top + count;
    ds_ppu_render_scaled(top, bottom, scale, false);
    CHECK(top[96 * scale * width + 48 * scale] == 0xff0000fe);
    CHECK(top[96 * scale * width + 160 * scale] == 0xff7b0083);
    CHECK(top[96 * scale * width + 200 * scale] == 0xff0000ff);
    free(top);

    DS_MMIO_W16(DS_REG_DISPCNT + 0x0Cu, 0u);
    DS_MMIO_W16(DS_REG_DISPCNT + 0x40u, 0u);
    DS_MMIO_W16(DS_REG_DISPCNT + 0x44u, 0u);
    DS_MMIO_W16(DS_REG_DISPCNT + 0x48u, 0u);
    DS_MMIO_W16(DS_REG_DISPCNT + 0x4Au, 0u);
    DS_MMIO_W8(DS_REG_VRAMCNT_A + 2, 0u);
    DS_MMIO_W8(DS_REG_VRAMCNT_A, 0u);
    ds_ppu_remap_vram();
    return true;
}

static bool display_capture_wipe_test(void) {
    return capture_case(1, false) && capture_case(3, false) && capture_case(1, true) &&
           ds_gx_set_scale(1);
}

static bool bitmap_obj_2d_test(void) {
    /* Verify 2D Bitmap OBJ Y-tile stride (* 8 scanlines) for both 256px and 128px widths. */
    DS_MMIO_W8(DS_REG_VRAMCNT_A + 3, 0x84u); /* Bank D -> Sub OBJ (0x06600000) */
    ds_ppu_remap_vram();
    u8 *vram = DS_PTR(u8, 0x06600000u);
    memset(vram, 0, 128u * 1024u);
    /* Paint 3 horizontal 64px bands in a 256px-wide bitmap: red, green, blue. */
    static const u16 band_col[3] = {0x801Fu, 0x83E0u, 0xFC00u};
    for (u32 y = 0; y < 192u; y++) {
        u16 c = band_col[y / 64u];
        for (u32 x = 0; x < 256u; x++) {
            u32 off = (y * 256u + x) * 2u;
            vram[off] = (u8)c;
            vram[off + 1u] = (u8)(c >> 8);
        }
    }
    u8 *oam_sub = DS_PTR(u8, DS_OAM_BASE + 0x400u);
    memset(oam_sub, 0, 0x400u);
    for (u32 i = 0; i < 3u; i++) {
        for (u32 j = 0; j < 4u; j++) {
            u8 *e = oam_sub + (i * 4u + j) * 8u;
            u32 a01 = (i * 64u) | ((j * 64u) << 16) | 0xC0000C00u;
            u16 a2 = (u16)((i * 0x100u + j * 8u) | 0xF000u);
            e[0] = (u8)a01; e[1] = (u8)(a01 >> 8);
            e[2] = (u8)(a01 >> 16); e[3] = (u8)(a01 >> 24);
            e[4] = (u8)a2; e[5] = (u8)(a2 >> 8);
        }
    }
    DS_MMIO_W16(DS_REG_POWCNT1, 0x820Fu); /* Engine A top, Engine B bottom */
    DS_MMIO_W32(DS_REG_DISPCNT, 0x10000u);
    DS_MMIO_W32(DS_REG_DISPCNT_SUB, 0x11025u); /* Mode 5, OBJ on, 2D bitmap 256px wide */
    u32 *top = malloc((size_t)DS_SCREEN_PIXELS * 2u * sizeof *top);
    CHECK(top);
    u32 *bottom = top + DS_SCREEN_PIXELS;
    ds_ppu_render(top, bottom);
    CHECK(bottom[32 * DS_SCREEN_WIDTH + 32] == 0xFF0000FFu);
    CHECK(bottom[96 * DS_SCREEN_WIDTH + 160] == 0xFF00FF00u);
    CHECK(bottom[160 * DS_SCREEN_WIDTH + 224] == 0xFFFF0000u);

    /* Also verify 128px-wide 2D bitmap OBJ with Y tile >= 32 (exercises 6-bit Y-tile field). */
    memset(vram, 0, 128u * 1024u);
    for (u32 y = 256u; y < 272u; y++) {
        for (u32 x = 16u; x < 32u; x++) {
            u32 off = (y * 128u + x) * 2u;
            vram[off] = 0x1Fu;
            vram[off + 1u] = 0xFCu; /* magenta (R=31, B=31, alpha=1) */
        }
    }
    memset(oam_sub, 0, 0x400u);
    for (u32 k = 1u; k < 128u; k++) oam_sub[k * 8u + 1u] = 0x02u; /* hide unused OBJs */
    /* 16x16 bitmap OBJ at (0, 0), tile = (256/8)<<4 | (16/8) = 0x202, alpha=15 */
    oam_sub[0] = 0x00u; oam_sub[1] = 0x0Cu;
    oam_sub[2] = 0x00u; oam_sub[3] = 0x40u;
    oam_sub[4] = 0x02u; oam_sub[5] = 0xF2u;
    DS_MMIO_W32(DS_REG_DISPCNT_SUB, 0x11005u); /* 2D bitmap 128px wide */
    ds_ppu_render(top, bottom);
    CHECK(bottom[8 * DS_SCREEN_WIDTH + 8] == 0xFFFF00FFu);

    free(top);
    memset(oam_sub, 0, 0x400u);
    DS_MMIO_W32(DS_REG_DISPCNT_SUB, 0x10000u);
    DS_MMIO_W8(DS_REG_VRAMCNT_A + 3, 0u);
    ds_ppu_remap_vram();
    return true;
}

static void load_test_perspective(void) {
    /* Clip space: xc = x, yc = y, zc = -z - 1, wc = -z (near plane at z = -0.5). */
    static const s32 proj[16] = {
        4096, 0, 0, 0,
        0, 4096, 0, 0,
        0, 0, -4096, -4096,
        0, 0, -4096, 0,
    };
    command(0x10, 0);
    for (int i = 0; i < 16; i++) command(0x16, (u32)proj[i]);
    command(0x10, 1);
    command(0x15, 0);
}

static bool submit_cull_tri(u32 attr, const s16 v[3][3], int *out_polys, u32 *out_px) {
    DS_MMIO_W16(DS_REG_DISPCNT + 0x60, 0);
    DS_MMIO_W32(DS_REG_DISPCNT + 0x350, 31u << 16);
    DS_MMIO_W16(DS_REG_DISPCNT + 0x354, 0x7fff);
    load_test_perspective();
    command(0x20, 0x001f);
    command(0x29, attr);
    command(0x2a, 0);
    command(0x40, 0);
    for (int i = 0; i < 3; i++) vertex(v[i][0], v[i][1], v[i][2], 0, 0);
    command(0x41, 0);
    command(0x50, 1);
    ds_gx_begin_frame();
    *out_polys = DS_MMIO_R16(DS_REG_DISPCNT + 0x604);
    const u32 *fb = ds_gx_render();
    *out_px = fb[170 * DS_SCREEN_WIDTH + 128];
    return true;
}

static bool near_plane_cull_test(void) {
    CHECK(ds_gx_set_scale(1));
    ds_gx_set_backend(NULL);

    /* Case 1: front-facing floor triangle with 1 vertex behind camera (w1 < 0). */
    const s16 one_behind[3][3] = {
        {0, -4096, -8192},
        {-8192, -4096, 4096},
        {8192, -4096, -8192},
    };
    /* Case 2: front-facing floor triangle with 2 vertices behind camera (w0, w1 < 0). */
    const s16 two_behind[3][3] = {
        {-8192, -4096, 4096},
        {8192, -4096, 4096},
        {0, -4096, -8192},
    };
    /* Case 3: front-facing floor triangle with v0 on the camera plane (w0 == 0). */
    const s16 zero_w0[3][3] = {
        {-8192, -4096, 0},
        {8192, -4096, -8192},
        {0, -4096, -8192},
    };
    const s16 (*cases[3])[3] = {one_behind, two_behind, zero_w0};

    for (int i = 0; i < 3; i++) {
        int polys = 0;
        u32 px = 0;
        CHECK(submit_cull_tri(0x1f0080u, cases[i], &polys, &px)); /* front-only: keep */
        CHECK(polys == 1 && px == 0xff0000fe);
        CHECK(submit_cull_tri(0x1f0040u, cases[i], &polys, &px)); /* back-only: cull */
        CHECK(polys == 0 && px == 0xff000000);
    }

    command(0x10, 0);
    command(0x15, 0);
    return true;
}

int main(int argc, char **argv) {
    (void)argv;
    if (!pack_test()) return 1;
    ds_arena_init();
    ds_gx_init();
    synthetic_scene(false);
    bool ok = compare_screens(1, false) && compare_screens(2, false) && compare_screens(4, false);
#ifdef LSW2_TEST_METAL
    if (ok && argc > 1) {
        /* Cocoa video requires access to the logged-in desktop. */
        const char *gui = SDL_getenv("LSW2_TEST_METAL_GUI");
        if (!gui || strcmp(gui, "1") != 0) return 77;
        ok = SDL_Init(SDL_INIT_VIDEO) && metal_test();
        SDL_Quit();
    }
#else
    (void)argc;
#endif
    if (ok) ok = wide_scene_test(NULL);
    if (ok) ok = near_plane_cull_test();
    if (ok) ok = vram_overlap_remap_test() && display_capture_wipe_test() && bitmap_obj_2d_test();
    ds_gx_set_backend(NULL);
    ds_gx_set_scale(1);
    ds_arena_shutdown();
    ds_texture_pack_close();
    u32 original[64];
    for (size_t i = 0; i < 64; i++) original[i] = UINT32_C(0xff00ff00);
    char path[128];
    fixture_path(path, sizeof path, original);
    return ok && remove(path) == 0 ? 0 : 1;
}
