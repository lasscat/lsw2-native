/* Converted from lsw2-cpp (func_02034350) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} WordArg;

typedef struct Node {
    ds_ptr obj;
    ds_ptr next;} Node;

typedef struct {
    ds_ptr pad;
    ds_ptr head;} List;

enum {
    INFO_RELEASE_MASK = 0x802,
    PROBE_RADIUS      = 0x32000,
    KIND_TARGET       = 0x5E,
    ANIM_KIND_MATCH   = 3,
    NO_RESULT         = 5,
};

/* Per-frame update: releases linked state, probes nearby objects for a match, then dispatches on the mode byte. */
void func_02034350(ds_ptr arg0_va) {
    u8 *arg0 = (arg0_va != 0u) ? DS_PTR(u8, arg0_va) : NULL;
    u8 *info; /* name guessed from callers */
    u8 *link;
    s32 found;
    Node *node;
    u8 *other;
    u8 *anim;
    s32 res;
    WordArg radius;

    info = *(u8 **) (arg0 + 4);
    if ((*(u32 *) (info + 8) & INFO_RELEASE_MASK) != 0) {
        link = *(u8 **) (arg0 + 0x4C);
        if (link != NULL) {
            *(u32 *) (link + 8) |= 2;
            *(u8 **) (arg0 + 0x4C) = NULL;
        }
        if (*(void **) (arg0 + 0x50) != NULL) {
            func_020b973c(*(void **) (arg0 + 0x50));
            *(void **) (arg0 + 0x50) = NULL;
        }
    }
    func_0202fa64(arg0);
    if ((arg0[0xC] & 2) == 0) {
        return;
    }
    if (arg0[0x34] != 0 && arg0[0x30] != 4) {
        found    = 0;
        radius.v = PROBE_RADIUS;
        for (node = DS_GLOBAL(List, data_027e0308).head; node != NULL && found == 0; node = node->next) {
            other = node->obj;
            if (other[0x6BB] != KIND_TARGET) {
                continue;
            }
            if (func_0200aef8(*(u8 **) (arg0 + 4) + 0xB0, other + 0xB0, radius) != 0) {
                anim = *(u8 **) (other + 0x5F8);
                if (anim != NULL && anim[0xE] == ANIM_KIND_MATCH) {
                    res = func_020363b0(anim, *(void **) (arg0 + 4));
                    if (res != NO_RESULT) {
                        func_020351c0(arg0, other, res);
                        found = 1;
                    }
                }
            }
        }
    }
    switch (arg0[0x30]) {
        case 1:
            func_02034c68(arg0);
            break;
        case 2:
            func_02034e24(arg0);
            break;
        case 3:
            func_02035030(arg0);
            break;
        case 4:
            func_02035274(arg0);
            break;
        case 5:
            func_020357c8(arg0);
            break;
        case 6:
            func_02035cd0(arg0);
            break;
    }
}
