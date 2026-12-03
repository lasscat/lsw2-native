/* Converted from lsw2-cpp (func_02075018) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02075018 (76 bytes).
 * Names and types are inferred from the binary.
 */

typedef struct {
    ds_ptr items;
    s32 count;} List;

void func_02075018(ds_ptr arg0) {
    List *l = (List *) arg0;
    volatile u8 tmp;
    s32 *p   = l->items;
    s32 size = l->count;
    s32 *end = p + size;

    while (p != end) {
        func_0205e84c(*p++);
        size = l->count;
        end  = l->items + size;
    }
    tmp                             = 0;
    DS_FIELD_W(s32, l, 4, DS_FIELD_R(s32, l, 4) - size);
}
