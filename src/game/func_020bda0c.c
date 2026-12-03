/* Converted from lsw2-cpp (func_020bda0c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Build three signed vector components from per-axis settings. When an axis
 * flag is set, its component is scale * byte - stored offset; otherwise it
 * is a bounded random value in [-stored offset, stored offset). The source
 * fields provide no evidence for a physical unit, so these remain raw values.
 */
void func_020bda0c(ds_ptr outVector, ds_ptr axisSettings) {
    s32 zRange;
    s32 xRange;
    s32 yRange;
    s32 xComponent;
    s32 yComponent;

    DS_FIELD_W(s32, outVector, 0, 0);
    DS_FIELD_W(s32, outVector, 4, 0);
    DS_FIELD_W(s32, outVector, 8, 0);
    if (DS_FIELD_R(u8, axisSettings, 0x4C) != 0) {
        xComponent = (DS_FIELD_R(u8, axisSettings, 0x4D) * DS_FIELD_R(s32, axisSettings, 0x48)) -
                     DS_FIELD_R(s32, axisSettings, 0x68);
    } else {
        xRange     = DS_FIELD_R(s32, axisSettings, 0x68);
        xComponent = func_020bba5c(xRange * 2) - xRange;
    }
    DS_FIELD_W(s32, outVector, 0, xComponent);
    if (DS_FIELD_R(u8, axisSettings, 0x54) != 0) {
        yComponent = (DS_FIELD_R(u8, axisSettings, 0x55) * DS_FIELD_R(s32, axisSettings, 0x50)) -
                     DS_FIELD_R(s32, axisSettings, 0x6C);
    } else {
        yRange     = DS_FIELD_R(s32, axisSettings, 0x6C);
        yComponent = func_020bba5c(yRange * 2) - yRange;
    }
    DS_FIELD_W(s32, outVector, 4, yComponent);
    if (DS_FIELD_R(u8, axisSettings, 0x5C) != 0) {
        DS_FIELD_W(s32, outVector, 8, (s32) ((DS_FIELD_R(u8, axisSettings, 0x5D) * DS_FIELD_R(s32, axisSettings, 0x58)) -
                                                DS_FIELD_R(s32, axisSettings, 0x70)));
        return;
    }
    zRange                         = DS_FIELD_R(s32, axisSettings, 0x70);
    DS_FIELD_W(s32, outVector, 8, (s32) (func_020bba5c(zRange * 2) - zRange));
}
