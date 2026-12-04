/* Converted from lsw2-cpp (func_0200da24) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Marks referenced entries, unlinks both embedded list nodes, runs common
 * object cleanup, then releases the non-null object through the expansion-heap
 * free helper. */
ds_ptr func_0200da24(ds_ptr object) {
    ds_ptr link_slot_828;
    ds_ptr link_slot_820;
    ds_ptr sentinel_828;
    ds_ptr sentinel_820;
    ds_ptr entry_810;
    ds_ptr entry_814;
    ds_ptr entry_818;
    ds_ptr node_828;
    ds_ptr node_820;

    DS_FIELD_W(ds_ptr, object, 0u, DS_ADDR(data_020fcf28));
    func_0200ee24(object);
    entry_810 = DS_FIELD_R(ds_ptr, object, 0x810u);
    if (entry_810 != 0u) {
        DS_FIELD_W(u32, entry_810, 8u, DS_FIELD_R(u32, entry_810, 8u) | 2u);
    }
    entry_814 = DS_FIELD_R(ds_ptr, object, 0x814u);
    if (entry_814 != 0u) {
        DS_FIELD_W(u32, entry_814, 8u, DS_FIELD_R(u32, entry_814, 8u) | 2u);
    }
    entry_818 = DS_FIELD_R(ds_ptr, object, 0x818u);
    if (entry_818 != 0u) {
        DS_FIELD_W(u32, entry_818, 8u, DS_FIELD_R(u32, entry_818, 8u) | 2u);
    }
    link_slot_828 = DS_FIELD_R(ds_ptr, object, 0x828u);
    if (link_slot_828 != 0u) {
        node_828 = DS_FIELD_R(ds_ptr, link_slot_828, 0u);
        sentinel_828 = object + 0x828u;
        if (node_828 != sentinel_828) {
            do {
                link_slot_828 = node_828 + 4u;
                node_828 = DS_FIELD_R(ds_ptr, node_828, 4u);
            } while (node_828 != sentinel_828);
        }
        DS_FIELD_W(ds_ptr, link_slot_828, 0u, DS_FIELD_R(ds_ptr, object, 0x82Cu));
    }
    link_slot_820 = DS_FIELD_R(ds_ptr, object, 0x820u);
    if (link_slot_820 != 0u) {
        node_820 = DS_FIELD_R(ds_ptr, link_slot_820, 0u);
        sentinel_820 = object + 0x820u;
        if (node_820 != sentinel_820) {
            do {
                link_slot_820 = node_820 + 4u;
                node_820 = DS_FIELD_R(ds_ptr, node_820, 4u);
            } while (node_820 != sentinel_820);
        }
        DS_FIELD_W(ds_ptr, link_slot_820, 0u, DS_FIELD_R(ds_ptr, object, 0x824u));
    }
    func_02003728(object);
    func_0205e84c((s32)object);
    return object;
}
