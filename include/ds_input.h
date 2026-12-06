#ifndef LSW2_NATIVE_DS_INPUT_H
#define LSW2_NATIVE_DS_INPUT_H

#include "ds_types.h"

/* Optional host direction in the game's 16-bit turn units. */
void ds_input_set_analog(bool active, u16 angle);
bool ds_input_analog(u16 *angle);

#endif
