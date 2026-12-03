/* Converted from lsw2-cpp (func_0205e8d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Object list: pointer array plus count; each object has a vtable method at +4. */
typedef struct {
    ds_ptr arr;
    u16 count;
    u16 pad6;} S;

typedef void (*Method)(void *);

void func_0205e8d0(ds_ptr arg0_va) {
    S *arg0 = (arg0_va != 0u) ? DS_PTR(S, arg0_va) : NULL;
    u32 i;

    for (i = 0; i < arg0->count; i++) {
        void *obj = arg0->arr[i];
        if (obj != NULL) {
            Method *vtbl = *(Method **) obj;
            vtbl[1](obj);
        }
    }
    if (arg0->arr != NULL) {
        func_0205e860(arg0->arr);
        arg0->arr = NULL;
    }
    arg0->count = 0;
}
