/* Converted from lsw2-cpp (func_02039ff8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Initialize an actor-owned behavior object and link its embedded node to the
 * supplied target. */
void func_02039ff8(ds_ptr behavior, ds_ptr actor, ds_ptr target) {
    s8 *linkSlot;
    ds_ptr targetLink;
    ds_ptr listSentinel;
    s8 *listEntry;

    targetLink                         = target;
    DS_FIELD_W(ds_ptr, behavior, 0, DS_ADDR(data_020fdbc4));
    DS_FIELD_W(ds_ptr, behavior, 4, actor);
    DS_FIELD_W(s8, behavior, 0xC, 0);
    DS_FIELD_W(s8, behavior, 0xD, 0);
    DS_FIELD_W(ds_ptr, behavior, 0, DS_ADDR(data_020fe0d8));
    DS_FIELD_W(ds_ptr, behavior, 0x10, NULL);
    DS_FIELD_W(ds_ptr, behavior, 0x14, NULL);
    DS_FIELD_W(s32, behavior, 0x20, 0);
    DS_FIELD_W(s8, behavior, 0x24, 0);
    linkSlot                           = DS_FIELD_R(ds_ptr, behavior, 0x10);
    if (targetLink != NULL) {
        targetLink += 4;
    }
    if (linkSlot != NULL) {
        listEntry    = DS_FIELD_R(ds_ptr, linkSlot, 0);
        listSentinel = behavior + 0x10;
        if (listEntry != listSentinel) {
            do {
                linkSlot  = listEntry + 4;
                listEntry = DS_FIELD_R(ds_ptr, listEntry, 4);
            } while (listEntry != listSentinel);
        }
        DS_FIELD_W(ds_ptr, linkSlot, 0, DS_FIELD_R(ds_ptr, behavior, 0x14));
    }
    if (targetLink != NULL) {
        DS_FIELD_W(ds_ptr, behavior, 0x10, targetLink);
        DS_FIELD_W(ds_ptr, behavior, 0x14, DS_FIELD_R(ds_ptr, targetLink, 0));
        DS_FIELD_W(ds_ptr, targetLink, 0, behavior + 0x10);
    } else {
        DS_FIELD_W(ds_ptr, behavior, 0x10, NULL);
        DS_FIELD_W(ds_ptr, behavior, 0x14, NULL);
    }
    DS_FIELD_W(s16, behavior, 0x1C, (s16) DS_FIELD_R(s16, actor, 0x6B6));
}
