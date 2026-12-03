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
 * RELINK replaces the link that points back at the anchor with the anchor's
 * second word. */
#define RELINK(h)                                         \
    do {                                                  \
        char *link = DS_FIELD_R(ds_ptr, (h), 0);          \
        if (link != NULL) {                               \
            char *nxt = *(char **) link;                  \
            if (nxt != (char *) (h)) {                    \
                do {                                      \
                    link = (char *) ((char *) nxt + 4);   \
                    nxt  = *(char **) ((char *) nxt + 4); \
                } while (nxt != (char *) (h));            \
            }                                             \
            *(char **) link = DS_FIELD_R(ds_ptr, (h), 4); \
        }                                                 \
    } while (0)

void func_0202d620(ds_ptr arg0, s32 arg1, s32 arg2, ds_ptr arg3) {
    Link sp8;
    Link sp0;
    char *v;

    DS_FIELD_R(s16, arg0, 4) += arg2;

    v = DS_FIELD_R(ds_ptr, arg0, 0xc);
    if (v != 0) {
        v -= 4;
    }
    if (v == 0) {
        func_0202d790(&sp8, arg3);
        func_0202d754(&sp0, &sp8.f0);

        {
            char *w = sp0.f0;
            if (w != 0) {
                w -= 4;
            }
            if (w != 0) {
                w += 4;
            }
            RELINK((char *) arg0 + 0xc);
            if (w != 0) {
                DS_FIELD_W(ds_ptr, arg0, 0xc, w);
                DS_FIELD_W(ds_ptr, arg0, 0x10, *(char **) w);
                *(char **) w                   = (char *) arg0 + 0xc;
            } else {
                DS_FIELD_W(ds_ptr, arg0, 0xc, NULL);
                DS_FIELD_W(ds_ptr, arg0, 0x10, NULL);
            }
        }
        RELINK(&sp0);
        RELINK(&sp8);
    }
    func_0202d560(arg0, arg1);
}
