#include "ds_input.h"

static bool analog_active;
static u16 analog_angle;

void ds_input_set_analog(bool active, u16 angle) {
    analog_active = active;
    analog_angle = angle;
}

bool ds_input_analog(u16 *angle) {
    if (!analog_active) return false;
    *angle = analog_angle;
    return true;
}
