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

void func_02075698(ds_ptr vec, u32 n, u32 alloc_tag) {
    Vec *arg0 = (vec != 0u) ? DS_PTR(Vec, vec) : NULL;
    DS_UNUSED(alloc_tag);
    if (n > arg0->capacity || arg0->size > arg0->capacity - n) {
        func_02075784(vec, arg0->size + n - arg0->capacity, 0u);
    } else {
        ds_memset(arg0->data + arg0->size * 4u, 0, n * 4u);
        arg0->size += n;
        return;
    }
    func_02075850(vec, n);
}
