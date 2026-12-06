#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ds_host_file.h"
#include "ds_mem.h"
#include "ds_mmio.h"
#include "gx_raster.h"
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
