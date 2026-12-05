/* Converted from lsw2-cpp (func_0202d620) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0202d620 (308 bytes).
 * Names and types are inferred from the binary.
 */

/* Two word list anchor: the first link and the link in front of it. */
typedef struct {
    ds_ptr f0;
    ds_ptr f4;} Link;

/* The list of a structure is anchored at the two words that hold its links.
 * h is the DS address of that anchor.  RELINK replaces the link that points
 * back at the anchor with the anchor's second word. */
#define RELINK(h)                                       \
    do {                                                \
        ds_ptr link = DS_FIELD_R(ds_ptr, (h), 0);       \
        if (link != 0) {                                \
            ds_ptr nxt = DS_FIELD_R(ds_ptr, link, 0);   \
            if (nxt != (ds_ptr)(h)) {                   \
                do {                                    \
                    link = nxt + 4;                     \
                    nxt  = DS_FIELD_R(ds_ptr, link, 0); \
                } while (nxt != (ds_ptr)(h));           \
            }                                           \
            DS_FIELD_W(ds_ptr, link, 0, DS_FIELD_R(ds_ptr, (h), 4)); \
        }                                               \
    } while (0)

void func_0202d620(ds_ptr arg0, s32 arg1, s32 arg2, ds_ptr arg3) {
    ds_ptr mark;
    ds_ptr sp8;
    ds_ptr sp0;
    ds_ptr v;

    DS_FIELD_R(s16, arg0, 4) += arg2;

    v = DS_FIELD_R(ds_ptr, arg0, 0xc);
    if (v != 0) {
        v -= 4;
    }
    if (v == 0) {
        ds_ptr w;
        ds_ptr stack_va;

        /* sp0/sp8 live on the DS stack (ARM passes sp+0 and sp+8). */
        mark = ds_stack_mark();
        stack_va = ds_stack_alloc(0x10);
        sp0 = stack_va;
        sp8 = stack_va + 8;

        func_0202d790(sp8, arg3);
        func_0202d754(sp0, sp8);

        w = DS_FIELD_R(ds_ptr, sp0, 0);
        if (w != 0) {
            w -= 4;
        }
        if (w != 0) {
            w += 4;
        }
        RELINK(arg0 + 0xc);
        if (w != 0) {
            DS_FIELD_W(ds_ptr, arg0, 0xc, w);
            DS_FIELD_W(ds_ptr, arg0, 0x10, DS_FIELD_R(ds_ptr, w, 0));
            DS_FIELD_W(ds_ptr, w, 0, arg0 + 0xc);
        } else {
            DS_FIELD_W(ds_ptr, arg0, 0xc, 0);
            DS_FIELD_W(ds_ptr, arg0, 0x10, 0);
        }
        RELINK(sp0);
        RELINK(sp8);
        ds_stack_restore(mark);
    }
    func_0202d560(arg0, arg1);
}
