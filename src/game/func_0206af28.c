/* Converted from lsw2-cpp (func_0206af28) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Update the 3D viewport from the transition state: offsets 0xA/0xE supply
 * X1/X2, while 191 minus offsets 0x10/0xC supply Y1/Y2. Store those limits in
 * the shared graphics state and pack X1,Y1,X2,Y2 into the global viewport word
 * returned. */
s32 func_0206af28(ds_ptr transition_state) {
    s32 viewport_y1;
    s16 viewport_x1;
    s32 viewport_y2;
    s16 viewport_x2;
    ds_ptr shared_graphics_state;

    viewport_y2                                    = 0xBF - DS_FIELD_R(s16, transition_state, 0xC);
    viewport_y1                                    = 0xBF - DS_FIELD_R(s16, transition_state, 0x10);
    viewport_x2                                    = DS_FIELD_R(s16, transition_state, 0xE);
    viewport_x1                                    = DS_FIELD_R(s16, transition_state, 0xA);
    shared_graphics_state                          = game_camera_get();
    DS_FIELD_W(s32, shared_graphics_state, 0x1B4, viewport_y1);
    DS_FIELD_W(s32, shared_graphics_state, 0x1B8, (s32) viewport_x1);
    DS_FIELD_W(s32, shared_graphics_state, 0x1BC, viewport_y2);
    DS_FIELD_W(s32, shared_graphics_state, 0x1C0, (s32) viewport_x2);
    DS_FIELD_W(s32, shared_graphics_state, 0x1AC, DS_FIELD_R(s32, shared_graphics_state, 0x1AC) | 4);
    DS_FIELD_W(s32, shared_graphics_state, 0x1AC, DS_FIELD_R(s32, shared_graphics_state, 0x1AC) & ~1);
    DS_FIELD_W(s32, shared_graphics_state, 0x1AC, DS_FIELD_R(s32, shared_graphics_state, 0x1AC) | 1);
    return DS_FIELD_R(s32, DS_ADDR(NNS_G3dGlb), 0xA0) =
               (s32) (DS_FIELD_R(s16, transition_state, 0xA) | ((0xBF - DS_FIELD_R(s16, transition_state, 0x10)) << 8) |
                      (DS_FIELD_R(s16, transition_state, 0xE) << 0x10) |
                      ((0xBF - DS_FIELD_R(s16, transition_state, 0xC)) << 0x18));
}
