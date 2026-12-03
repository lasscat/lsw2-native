/* Converted from lsw2-cpp (func_020942c0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020942c0 (156 bytes).
 *
 * The prologue "push {r0, r1, r2, r3}" is MWCC's argument home area.  It is
 * created because the second argument is a 4 byte aggregate passed by value:
 * MWCC keeps such a parameter in its home slot ([sp+0x2c]) instead of a
 * register and reloads it from there ("ldr r4, [sp, #0x2c]").
 *
 * The function walks the object list of the global manager (DS_GLOBAL(ds_ptr, data_027e0308),
 * whose list head is the word at +4) and, for every object whose type field
 * (+0xc) is 2 and which is not the object passed as the fifth argument,
 * measures the distance to the reference object and reports the ones that are
 * closer than the limit held in the second argument.
 */
typedef struct {
    s32 v;} DistLimit;

typedef struct ListNode {
    ds_ptr item;
    ds_ptr next;} ListNode;

s32 func_020942c0(ds_ptr arg0, s32 arg1, ds_ptr arg2, ds_ptr arg3, ds_ptr arg4) {
    ListNode *node;
    s32 dist;
    s32 *pd;

    node = *(ListNode **) (DS_ADDR(data_027e0308) + 4);
    if (node != 0) {
        pd = &dist;
        do {
            void *item = node->item;
            void *v;
            node = node->next;
            if (*(u16 *) ((u8 *) item + 0xc) != 2) {
                continue;
            }
            if (item == arg4) {
                continue;
            }
            v = *(void **) ((u8 *) item + 0x604);
            if (v == 0) {
                continue;
            }
            func_0202d884(pd, (s32 *) (arg0 + 0xb0), (s32 *) ((u8 *) item + 0xb0));
            if (*pd < arg1.v) {
                func_0202d620(v, item, arg2, arg0);
            }
        } while (node != 0);
    }
    return 0;
}
