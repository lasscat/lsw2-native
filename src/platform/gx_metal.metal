#include <metal_stdlib>
using namespace metal;

struct Vertex {
    float sx, sy, iw, zw, rw, gw, bw, sw, tw;
};

struct Poly {
    Vertex vertices[10];
    uint count, attr, texture, tex_width, tex_height, tex_scale, tex_flags;
    int y0, y1;
};

struct State {
    uint disp, flags, aref, clear_color;
    float clear_depth;
    int x0, x1, width, height;
    uint toon[32];
};

struct Tile { uint start, count; };

static Vertex interpolate(Vertex a, Vertex b, float t) {
    return Vertex{
        a.sx + (b.sx - a.sx) * t, a.sy + (b.sy - a.sy) * t,
        a.iw + (b.iw - a.iw) * t, a.zw + (b.zw - a.zw) * t,
        a.rw + (b.rw - a.rw) * t, a.gw + (b.gw - a.gw) * t,
        a.bw + (b.bw - a.bw) * t, a.sw + (b.sw - a.sw) * t,
        a.tw + (b.tw - a.tw) * t
    };
}

static int tex_coord(float v, int size, bool repeat, bool flip) {
    int coord = int(floor(v));
    if (!repeat) return clamp(coord, 0, size - 1);
    if (flip && (coord & size)) coord = ~coord;
    return coord & (size - 1);
}

static uint3 rgb(uint rgba) {
    return (uint3(rgba) >> uint3(0, 8, 16)) & 255u;
}

kernel void gx_raster(constant State &state [[buffer(0)]],
                      const device Poly *polys [[buffer(1)]],
                      const device Tile *tiles [[buffer(2)]],
                      const device uint *indices [[buffer(3)]],
                      const device uint *texels [[buffer(4)]],
                      device uint *result [[buffer(5)]],
                      uint2 pixel [[thread_position_in_grid]]) {
    int x = int(pixel.x), y = int(pixel.y);
    if (x >= state.width) return;
    uint color = state.clear_color;
    float depth = state.clear_depth;
    int tile_size = state.height / 12;
    Tile tile = tiles[y / tile_size * 22 + x / tile_size];

    for (uint i = tile.start; i < tile.start + tile.count; i++) {
        const device Poly &p = polys[indices[i]];
        if (y < p.y0 || y > p.y1 || x < state.x0 || x > state.x1) continue;
        float fy = float(y) + 0.5f;
        float xl = 1e9f, xr = -1e9f;
        Vertex l = {}, r = {};
        for (uint j = 0; j < p.count; j++) {
            Vertex a = p.vertices[j], b = p.vertices[(j + 1 == p.count) ? 0 : j + 1];
            if ((a.sy <= fy) == (b.sy <= fy)) continue;
            float t = (fy - a.sy) / (b.sy - a.sy);
            Vertex edge = interpolate(a, b, t);
            if (edge.sx < xl) { xl = edge.sx; l = edge; }
            if (edge.sx > xr) { xr = edge.sx; r = edge; }
        }
        if (xl > xr) continue;
        int x0 = xl < state.x0 ? state.x0 : int(xl + 0.5f);
        int x1 = xr > state.x1 + 1 ? state.x1 : int(xr + 0.5f) - 1;
        if (x < x0 || x > x1) continue;
        uint raw_alpha = (p.attr >> 16) & 31;
        if (!raw_alpha && x > x0 && x < x1 && y > p.y0 && y < p.y1) continue;

        float t = (float(x) + 0.5f - xl) * (xr > xl ? 1.0f / (xr - xl) : 0.0f);
        Vertex v = interpolate(l, r, t);
        float w = 1.0f / v.iw;
        float z = (state.flags & 2) ? w : v.zw;
        if ((p.attr & (1u << 14)) ? (z > depth + 0.002f || z < depth - 0.002f) : z >= depth) continue;

        uint3 c = uint3(clamp(int3(float3(v.rw, v.gw, v.bw) * w * 8.2258f), 0, 255));
        uint mode = (p.attr >> 4) & 3;
        if (mode == 2) {
            uint3 toon = rgb(state.toon[c.r >> 3]);
            c = (state.disp & 2) ? min(c.rrr + toon, 255u) : toon;
        }
        uint a = raw_alpha ? raw_alpha * 255 / 31 : 255;
        if (p.texture) {
            uint f = p.tex_flags;
            int u = tex_coord(v.sw * w * p.tex_scale, p.tex_width, f & 1, f & 4);
            int t = tex_coord(v.tw * w * p.tex_scale, p.tex_height, f & 2, f & 8);
            uint sampled = texels[p.texture + t * p.tex_width + u];
            if (!sampled) continue;
            uint ta = sampled >> 24;
            if (!(f & 16)) {
                if (ta < 128) continue;
                ta = 255;
            }
            if (mode == 1) c = (rgb(sampled) * ta + c * (255 - ta)) / 255;
            else {
                c = (c * rgb(sampled) + 127u) / 255;
                a = (a * ta + 127u) / 255;
            }
        }
        if (!a || ((state.disp & 4) && a <= state.aref)) continue;
        uint da = color >> 24;
        if ((state.disp & 8) && a < 255 && da) {
            c = (c * a + rgb(color) * (255 - a)) / 255;
            a = max(a, da);
        }
        color = c.r | (c.g << 8) | (c.b << 16) | (a << 24);
        if (!(p.tex_flags & 32) || (p.attr & (1u << 11))) depth = z;
    }
    result[y * state.width + x] = color;
}
