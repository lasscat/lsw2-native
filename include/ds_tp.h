/* Native input backend interface for the ARM7 touch panel. */
#ifndef LSW2_DS_TP_H
#define LSW2_DS_TP_H

#include "ds_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Coordinates are 12-bit ADC values. Validity is the two-bit SDK axis mask. */
void ds_tp_set_raw(u16 x, u16 y, int down, u16 validity);
/* Deliver an automatic sample if this scanline is scheduled (0..262). */
void ds_tp_scanline(u16 line);
void ds_tp_reset(void);

#ifdef __cplusplus
}
#endif

#endif
