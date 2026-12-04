/* Converted from lsw2-cpp (func_020b04f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    REC_LONG_SIZE   = 0x5C, /* payload size that selects the long record */
    SIZE_DEFAULT    = 0xFF, /* size value meaning "use default" */
    DEFAULT_PAYLOAD = 0x1C, /* payload size used for SIZE_DEFAULT */
    SHORT_LIMIT     = 0x20, /* capacity of a short record, bytes */
    LONG_LIMIT      = 0x60, /* capacity of a long record, bytes */
};

/* Appends a tagged record (kind id, payload src/size) to the obj's record
   buffer, padding it to a word multiple; len is stored in words. */
void func_020b04f0(ds_ptr obj_va, u8 id, ds_ptr src, u8 size) {
    ds_ptr short_rec_va;
    ds_ptr long_rec_va;
    u32 pad_room;
    u32 len;
    u8 pos;
    u8 counter;

    if (func_020b3280(obj_va, id) != 0 && DS_FIELD_R(u8, obj_va, 0x6Cu) == 0u) {
        return;
    }
    counter = (u8) (DS_FIELD_R(u8, obj_va, 0x68u) + 1u);
    DS_FIELD_W(u8, obj_va, 0x68u, counter);
    short_rec_va = 0u;
    long_rec_va  = 0u;
    pos          = DS_FIELD_R(u8, obj_va, 0x174Cu);
    if (size == REC_LONG_SIZE) {
        long_rec_va = obj_va + 0x70u + (u32) pos * 4u;
    } else {
        short_rec_va = obj_va + 0x70u + (u32) pos * 4u;
    }
    if (size == SIZE_DEFAULT) {
        size = DEFAULT_PAYLOAD;
    }
    if (long_rec_va != 0u) {
        pad_room = (u16) (LONG_LIMIT - size);
        DS_FIELD_W(u8, long_rec_va, 1u, id);
    } else {
        pad_room = (u16) (SHORT_LIMIT - size);
        DS_FIELD_W(u8, short_rec_va, 1u, id);
    }
    if (func_020b33b4(obj_va, id) != 0) {
        if (long_rec_va != 0u) {
            ds_memcpy(long_rec_va + 4u, src, size);
        } else {
            ds_memcpy(short_rec_va + 4u, src, size);
        }
    }
    size = (u8) (size + pad_room);
    if (size % 4 != 0) {
        size = (u8) (size + (4 - size % 4));
    }
    len = (u32) size >> 2;
    if (long_rec_va != 0u) {
        DS_FIELD_W(u8, long_rec_va, 0u, (u8) len);
        DS_FIELD_W(u8, obj_va, 0x174Cu, (u8) (DS_FIELD_R(u8, obj_va, 0x174Cu) + (u8) len));
        DS_FIELD_W(u16, long_rec_va, 2u, (u16) DS_FIELD_R(u8, obj_va, 0x68u));
    } else {
        DS_FIELD_W(u8, short_rec_va, 0u, (u8) len);
        DS_FIELD_W(u8, obj_va, 0x174Cu, (u8) (DS_FIELD_R(u8, obj_va, 0x174Cu) + (u8) len));
        DS_FIELD_W(u16, short_rec_va, 2u, (u16) DS_FIELD_R(u8, obj_va, 0x68u));
    }
}
