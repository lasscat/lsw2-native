/*
 * lsw2-native: Layered Native Function Dispatch Registration API (M4.1).
 *
 * Kept layered so lsw2runtime remains decoupled from lsw2game/lsw2ctors and
 * existing runtime unit tests do not pull in unresolved M4.3 SDK symbols.
 */
#ifndef LSW2_DS_FN_TABLE_H
#define LSW2_DS_FN_TABLE_H

#include "ds_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Register all implemented lsw2runtime HLE/CRT/FX/MI functions. */
void ds_fn_table_register_runtime(void);

/* Register all 40 __sinit_* static constructors, 5 ctor helpers (0x020c08xx/09xx),
 * func_020e4858, and the 7 in-game array-element constructors called during static init. */
void ds_fn_table_register_ctors(void);

/* Register all 3,668 compiled native game functions from src/game/ (generated). */
void ds_fn_table_register_game(void);

/* Register runtime + ctors + all 3,668 game functions. */
void ds_fn_table_init(void);

/* Number of game functions in the generated table (3,668). */
u32 ds_fn_table_game_count(void);

#ifdef __cplusplus
}
#endif

#endif /* LSW2_DS_FN_TABLE_H */
