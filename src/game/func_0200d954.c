/* Converted from lsw2-cpp (func_0200d954) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Tears down the two embedded lists, marks three referenced entries with bit 1,
 * then runs the shared object cleanup. */
ds_ptr func_0200d954(ds_ptr object) {
    ds_ptr link_slot_828;
    ds_ptr link_slot_820;
    ds_ptr sentinel_828;
    ds_ptr sentinel_820;
    ds_ptr entry_810;
    ds_ptr entry_814;
    ds_ptr entry_818;
    ds_ptr node_828;
    ds_ptr node_820;

    DS_FIELD_W(ds_ptr, object, 0, DS_ADDR(data_020fcf28));
    func_0200ee24(object);
    entry_810 = DS_FIELD_R(ds_ptr, object, 0x810);
    if (entry_810 != 0u) {
        DS_FIELD_W(s32, entry_810, 8, (s32)(DS_FIELD_R(s32, entry_810, 8) | 2));
    }
    entry_814 = DS_FIELD_R(ds_ptr, object, 0x814);
    if (entry_814 != 0u) {
        DS_FIELD_W(s32, entry_814, 8, (s32)(DS_FIELD_R(s32, entry_814, 8) | 2));
    }
    entry_818 = DS_FIELD_R(ds_ptr, object, 0x818);
    if (entry_818 != 0u) {
        DS_FIELD_W(s32, entry_818, 8, (s32)(DS_FIELD_R(s32, entry_818, 8) | 2));
    }
    link_slot_828 = DS_FIELD_R(ds_ptr, object, 0x828);
    if (link_slot_828 != 0u) {
        node_828 = DS_FIELD_R(ds_ptr, link_slot_828, 0);
        sentinel_828 = object + 0x828u;
        if (node_828 != sentinel_828) {
            do {
                link_slot_828 = node_828 + 4u;
                node_828 = DS_FIELD_R(ds_ptr, node_828, 4);
            } while (node_828 != sentinel_828);
        }
        DS_FIELD_W(ds_ptr, link_slot_828, 0, DS_FIELD_R(ds_ptr, object, 0x82C));
    }
    link_slot_820 = DS_FIELD_R(ds_ptr, object, 0x820);
    if (link_slot_820 != 0u) {
        node_820 = DS_FIELD_R(ds_ptr, link_slot_820, 0);
        sentinel_820 = object + 0x820u;
        if (node_820 != sentinel_820) {
            do {
                link_slot_820 = node_820 + 4u;
                node_820 = DS_FIELD_R(ds_ptr, node_820, 4);
            } while (node_820 != sentinel_820);
        }
        DS_FIELD_W(ds_ptr, link_slot_820, 0, DS_FIELD_R(ds_ptr, object, 0x824));
    }
    func_02003728(object);
    return object;
}
