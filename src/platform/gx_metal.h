#ifndef LSW2_NATIVE_GX_METAL_H
#define LSW2_NATIVE_GX_METAL_H

#include "gx_raster.h"

bool gx_metal_init(const char *driver);
bool gx_metal_render(const GxRasterState *state, const GxRasterPoly *polys, int count, u32 *output);
void gx_metal_shutdown(bool log_stats);

#endif
