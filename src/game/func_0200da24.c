/* Converted from lsw2-cpp (func_0200da24) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Marks referenced entries, unlinks both embedded list nodes, runs common
 * object cleanup, then releases the non-null object through the expansion-heap
 * free helper. */
ds_ptr func_0200da24(ds_ptr object) {
    void **link_slot_828;
    void **link_slot_820;
    ds_ptr sentinel_828;
    ds_ptr sentinel_820;
    void *entry_810;
    void *entry_814;
    void *entry_818;
    void *node_828;
    void *node_820;

    DS_FIELD_W(ds_ptr, object, 0, DS_ADDR(data_020fcf28));
    func_0200ee24();
    entry_810 = DS_FIELD_R(ds_ptr, object, 0x810);
    if (entry_810 != NULL) {
        DS_FIELD_W(s32, entry_810, 8, (s32) (DS_FIELD_R(s32, entry_810, 8) | 2));
    }
    entry_814 = DS_FIELD_R(ds_ptr, object, 0x814);
    if (entry_814 != NULL) {
        DS_FIELD_W(s32, entry_814, 8, (s32) (DS_FIELD_R(s32, entry_814, 8) | 2));
    }
    entry_818 = DS_FIELD_R(ds_ptr, object, 0x818);
    if (entry_818 != NULL) {
        DS_FIELD_W(s32, entry_818, 8, (s32) (DS_FIELD_R(s32, entry_818, 8) | 2));
    }
    link_slot_828 = DS_FIELD_R(ds_ptr, object, 0x828);
    if (link_slot_828 != NULL) {
        node_828     = *link_slot_828;
        sentinel_828 = object + 0x828;
        if (node_828 != sentinel_828) {
            do {
                link_slot_828 = node_828 + 4;
                node_828      = DS_FIELD_R(ds_ptr, node_828, 4);
            } while (node_828 != sentinel_828);
        }
        *link_slot_828 = DS_FIELD_R(ds_ptr, object, 0x82C);
    }
    link_slot_820 = DS_FIELD_R(ds_ptr, object, 0x820);
    if (link_slot_820 != NULL) {
        node_820     = *link_slot_820;
        sentinel_820 = object + 0x820;
        if (node_820 != sentinel_820) {
            do {
                link_slot_820 = node_820 + 4;
                node_820      = DS_FIELD_R(ds_ptr, node_820, 4);
            } while (node_820 != sentinel_820);
        }
        *link_slot_820 = DS_FIELD_R(ds_ptr, object, 0x824);
    }
    func_02003728(object);
    func_0205e84c(object);
    return object;
}
