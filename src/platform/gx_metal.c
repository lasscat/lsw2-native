#include "gx_metal.h"

#include <SDL3/SDL.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "gx_metal_source.h"

enum {
    TILE_SIZE = 16, TILES_X = (DS_WIDE_WIDTH + TILE_SIZE - 1) / TILE_SIZE,
    TILES_Y = DS_SCREEN_HEIGHT / TILE_SIZE,
    TILES = TILES_X * TILES_Y, MAX_POLYS = 8192, MAX_INDICES = 1024 * 1024,
    MAX_TEXELS = 16 * 1024 * 1024, TEXTURE_SLOTS = 8192
};

typedef struct {
    GxScreenVertex vertices[10];
    u32 count, attr, texture, tex_width, tex_height, tex_scale, tex_flags;
    s32 y0, y1;
} MetalPoly;

typedef struct { u32 start, count; } Tile;
typedef struct { int x0, x1, y0, y1; } TileBounds;
typedef struct { const u32 *pixels; u32 offset, count; } Texture;
typedef struct { SDL_GPUBuffer *buffer; u32 capacity; } Buffer;
typedef struct { SDL_GPUTransferBuffer *buffer; u32 capacity; } Transfer;

_Static_assert(sizeof(MetalPoly) == 396 && sizeof(GxRasterState) == 164, "Metal buffer ABI");

static SDL_GPUDevice *device;
static SDL_GPUComputePipeline *pipeline;
static Buffer input[4], result;
static Transfer upload, download;
static MetalPoly staged_polys[MAX_POLYS];
static Texture textures[TEXTURE_SLOTS];
static Tile tiles[TILES];
static TileBounds bounds[MAX_POLYS];
static u32 indices[MAX_INDICES], index_count, texel_count;
static unsigned gpu_frames, edge_fallbacks, budget_fallbacks, failed_frames;
static bool broken;

bool gx_metal_init(const char *driver) {
    device = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_MSL, false, driver);
    if (!device) return false;
    SDL_GPUComputePipelineCreateInfo info = {
        .code = gx_metal_source, .code_size = sizeof gx_metal_source - 1,
        .entrypoint = "gx_raster", .format = SDL_GPU_SHADERFORMAT_MSL,
        .num_readonly_storage_buffers = 4, .num_readwrite_storage_buffers = 1,
        .num_uniform_buffers = 1, .threadcount_x = 8, .threadcount_y = 8, .threadcount_z = 1
    };
    pipeline = SDL_CreateGPUComputePipeline(device, &info);
    if (pipeline) return true;
    SDL_DestroyGPUDevice(device);
    device = NULL;
    return false;
}

void gx_metal_shutdown(bool log_stats) {
    if (!device) return;
    if (log_stats) {
        fprintf(stderr, "lsw2-native: Metal GX lists %u, edge fallback %u, budget fallback %u, failed %u\n",
                gpu_frames, edge_fallbacks, budget_fallbacks, failed_frames);
    }
    for (size_t i = 0; i < SDL_arraysize(input); i++) SDL_ReleaseGPUBuffer(device, input[i].buffer);
    SDL_ReleaseGPUBuffer(device, result.buffer);
    SDL_ReleaseGPUTransferBuffer(device, upload.buffer);
    SDL_ReleaseGPUTransferBuffer(device, download.buffer);
    SDL_ReleaseGPUComputePipeline(device, pipeline);
    SDL_DestroyGPUDevice(device);
    device = NULL;
    pipeline = NULL;
    memset(input, 0, sizeof input);
    result = (Buffer){0};
    upload = download = (Transfer){0};
    gpu_frames = edge_fallbacks = budget_fallbacks = failed_frames = 0;
    broken = false;
}

static u32 grow(u32 current, u32 wanted) {
    u32 capacity = current ? current : 4096;
    while (capacity < wanted) capacity *= 2;
    return capacity;
}

static bool size_buffer(Buffer *storage, SDL_GPUBufferUsageFlags usage, u32 size) {
    if (storage->capacity >= size) return true;
    u32 capacity = grow(storage->capacity, size);
    SDL_GPUBufferCreateInfo info = {.usage = usage, .size = capacity};
    SDL_GPUBuffer *buffer = SDL_CreateGPUBuffer(device, &info);
    if (!buffer) return false;
    SDL_ReleaseGPUBuffer(device, storage->buffer);
    *storage = (Buffer){buffer, capacity};
    return true;
}

static bool size_transfer(Transfer *storage, SDL_GPUTransferBufferUsage usage, u32 size) {
    if (storage->capacity >= size) return true;
    u32 capacity = grow(storage->capacity, size);
    SDL_GPUTransferBufferCreateInfo info = {.usage = usage, .size = capacity};
    SDL_GPUTransferBuffer *buffer = SDL_CreateGPUTransferBuffer(device, &info);
    if (!buffer) return false;
    SDL_ReleaseGPUTransferBuffer(device, storage->buffer);
    *storage = (Transfer){buffer, capacity};
    return true;
}

static bool stage_texture(const GxRasterPoly *poly, u32 *offset) {
    if (!poly->texels) {
        *offset = 0;
        return true;
    }
    size_t slot = ((uintptr_t)poly->texels >> 4) * UINT64_C(11400714819323198485) >> 51;
    slot &= TEXTURE_SLOTS - 1;
    for (size_t probe = 0; probe < TEXTURE_SLOTS; probe++, slot = (slot + 1) & (TEXTURE_SLOTS - 1)) {
        Texture *entry = &textures[slot];
        if (!entry->pixels) {
            u32 count = (u32)poly->tex_w * (u32)poly->tex_h;
            if (count > MAX_TEXELS - texel_count) return false;
            *entry = (Texture){poly->texels, texel_count, count};
            texel_count += count;
        }
        if (entry->pixels == poly->texels) {
            *offset = entry->offset;
            return true;
        }
    }
    return false;
}

static bool stage_scene(const GxRasterState *state, const GxRasterPoly *polys, int count) {
    memset(tiles, 0, sizeof tiles);
    memset(textures, 0, sizeof textures);
    texel_count = 1;  /* offset zero denotes an untextured polygon */
    int tile_size = state->height / TILES_Y;
    for (int i = 0; i < count; i++) {
        const GxRasterPoly *poly = &polys[i];
        bounds[i] = (TileBounds){0, -1, 0, -1};
        if (poly->y0 > poly->y1 || ((poly->attr >> 4) & 3) == 3) continue;
        float left = INFINITY, right = -INFINITY;
        for (int v = 0; v < poly->n; v++) {
            left = fminf(left, poly->sv[v].sx);
            right = fmaxf(right, poly->sv[v].sx);
        }
        /* Conservative bounds. Sample coverage and viewport clipping are in the shader. */
        int first_x = (int)fmaxf(left - 1, (float)state->x0);
        int last_x = (int)fminf(right + 1, (float)state->x1);
        if (first_x > last_x) continue;
        TileBounds box = {first_x / tile_size, last_x / tile_size,
                          poly->y0 / tile_size, poly->y1 / tile_size};
        bounds[i] = box;
        for (int ty = box.y0; ty <= box.y1; ty++) {
            for (int tx = box.x0; tx <= box.x1; tx++) tiles[ty * TILES_X + tx].count++;
        }
        MetalPoly *gpu = &staged_polys[i];
        memcpy(gpu->vertices, poly->sv, sizeof gpu->vertices);
        gpu->count = poly->n;
        gpu->attr = poly->attr;
        gpu->tex_width = poly->tex_w;
        gpu->tex_height = poly->tex_h;
        gpu->tex_scale = poly->tex_scale;
        gpu->tex_flags = poly->rep_s | poly->rep_t << 1 | poly->flip_s << 2 | poly->flip_t << 3 |
                         poly->alpha_tex << 4 | poly->translucent << 5;
        gpu->y0 = poly->y0;
        gpu->y1 = poly->y1;
        if (!stage_texture(poly, &gpu->texture)) return false;
    }
    index_count = 0;
    for (int i = 0; i < TILES; i++) {
        tiles[i].start = index_count;
        index_count += tiles[i].count;
        tiles[i].count = 0;
    }
    if (index_count > MAX_INDICES) return false;
    for (int pass = 0; pass < 2; pass++) {
        for (int i = 0; i < count; i++) {
            if (polys[i].translucent != pass) continue;
            TileBounds box = bounds[i];
            for (int ty = box.y0; ty <= box.y1; ty++) {
                for (int tx = box.x0; tx <= box.x1; tx++) {
                    Tile *tile = &tiles[ty * TILES_X + tx];
                    indices[tile->start + tile->count++] = (u32)i;
                }
            }
        }
    }
    return true;
}

static bool dispatch(const GxRasterState *state, int count, u32 *output) {
    u32 sizes[] = {(count ? count : 1) * sizeof *staged_polys, sizeof tiles,
                   (index_count ? index_count : 1) * sizeof *indices, texel_count * sizeof(u32)};
    u32 offsets[4], upload_bytes = 0;
    SDL_GPUBuffer *bindings[4];
    const u32 result_bytes = (u32)state->width * (u32)state->height * sizeof(u32);
    for (size_t i = 0; i < SDL_arraysize(input); i++) {
        offsets[i] = upload_bytes;
        upload_bytes += sizes[i];
        if (!size_buffer(&input[i], SDL_GPU_BUFFERUSAGE_COMPUTE_STORAGE_READ, sizes[i])) return false;
        bindings[i] = input[i].buffer;
    }
    if (!size_buffer(&result, SDL_GPU_BUFFERUSAGE_COMPUTE_STORAGE_WRITE, result_bytes) ||
        !size_transfer(&upload, SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, upload_bytes) ||
        !size_transfer(&download, SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, result_bytes)) return false;

    u8 *mapped = SDL_MapGPUTransferBuffer(device, upload.buffer, false);
    if (!mapped) return false;
    memcpy(mapped + offsets[0], staged_polys, sizes[0]);
    memcpy(mapped + offsets[1], tiles, sizes[1]);
    memcpy(mapped + offsets[2], indices, sizes[2]);
    for (size_t i = 0; i < SDL_arraysize(textures); i++) {
        const Texture *texture = &textures[i];
        if (texture->pixels) {
            memcpy(mapped + offsets[3] + texture->offset * sizeof(u32), texture->pixels,
                   texture->count * sizeof(u32));
        }
    }
    SDL_UnmapGPUTransferBuffer(device, upload.buffer);

    SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(device);
    if (!cmd) return false;
    SDL_GPUCopyPass *copy = SDL_BeginGPUCopyPass(cmd);
    for (size_t i = 0; i < SDL_arraysize(input); i++) {
        SDL_GPUTransferBufferLocation src = {.transfer_buffer = upload.buffer, .offset = offsets[i]};
        SDL_GPUBufferRegion dst = {.buffer = bindings[i], .size = sizes[i]};
        SDL_UploadToGPUBuffer(copy, &src, &dst, false);
    }
    SDL_EndGPUCopyPass(copy);

    SDL_GPUStorageBufferReadWriteBinding write = {.buffer = result.buffer};
    SDL_GPUComputePass *compute = SDL_BeginGPUComputePass(cmd, NULL, 0, &write, 1);
    SDL_BindGPUComputePipeline(compute, pipeline);
    SDL_PushGPUComputeUniformData(cmd, 0, state, sizeof *state);
    SDL_BindGPUComputeStorageBuffers(compute, 0, bindings, SDL_arraysize(bindings));
    SDL_DispatchGPUCompute(compute, (state->width + 7) / 8, state->height / 8, 1);
    SDL_EndGPUComputePass(compute);

    copy = SDL_BeginGPUCopyPass(cmd);
    SDL_GPUBufferRegion src = {.buffer = result.buffer, .size = result_bytes};
    SDL_GPUTransferBufferLocation dst = {.transfer_buffer = download.buffer};
    SDL_DownloadFromGPUBuffer(copy, &src, &dst);
    SDL_EndGPUCopyPass(copy);
    SDL_GPUFence *fence = SDL_SubmitGPUCommandBufferAndAcquireFence(cmd);
    if (!fence) return false;
    bool ready = SDL_WaitForGPUFences(device, true, &fence, 1);
    SDL_ReleaseGPUFence(device, fence);
    if (!ready) return false;

    mapped = SDL_MapGPUTransferBuffer(device, download.buffer, false);
    if (!mapped) return false;
    memcpy(output, mapped, result_bytes);
    SDL_UnmapGPUTransferBuffer(device, download.buffer);
    return true;
}

bool gx_metal_render(const GxRasterState *state, const GxRasterPoly *polys, int count, u32 *output) {
    if (!device || broken) return false;
    if (state->disp & 0x20) {
        edge_fallbacks++;
        return false;
    }
    if (count > MAX_POLYS || !stage_scene(state, polys, count)) {
        budget_fallbacks++;
        return false;
    }
    if (!dispatch(state, count, output)) {
        failed_frames++;
        broken = true;
        fprintf(stderr, "lsw2-native: Metal GX failed, using software: %s\n", SDL_GetError());
        return false;
    }
    gpu_frames++;
    return true;
}
