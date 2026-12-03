/* Converted from lsw2-cpp (func_02075698) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02075698 (120 bytes).
 *
 * Appends idx zeroed 4-byte elements to the array of arg0.  When the array
 * still has room (arg0->size + idx <= arg0->capacity) the new elements are
 * cleared in place and the size is bumped; otherwise the growth helpers
 * func_02075784 and func_02075850 are used instead.
 */
typedef struct {
    ds_ptr data;
    u32 size;
    u32 capacity;} Vec;

void func_02075698(ds_ptr arg0_va, u32 arg1) {
    Vec *arg0 = (arg0_va != 0u) ? DS_PTR(Vec, arg0_va) : NULL;
    if (arg1 > arg0->capacity || arg0->size > arg0->capacity - arg1) {
        volatile s8 sp0;

        sp0 = 0;
        func_02075784(arg0, arg0->size + arg1 - arg0->capacity, 0);
    } else {
        ds_memset(arg0->data + arg0->size, 0, arg1 * 4);
        arg0->size += arg1;
        return;
    }
    func_02075850(arg0, arg1);
}
