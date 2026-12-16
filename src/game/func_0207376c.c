/* Converted from lsw2-cpp (func_0207376c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v[5];} Rec;

typedef struct {
    Rec recs[3];
    u8 tail[3];
    u8 pad[0x5C - 0x21];} Buf;

typedef struct {
    u16 offset;
    u16 size;
    u8 data[0x58];} Packet;

typedef struct {
    u8 a, b, c, d, e, f;} Ent;

typedef struct {
    u8 pad[0x52];
    Ent ents[3];} Tbl;

/* Handles one message of kind arg1 for the object arg0, with payload arg2,
 * bracketed by func_02001688(1) / func_020016c0().
 * 6: if the slot-0x1C virtual on DS_GLOBAL(ds_ptr, data_021092f4) is nonzero, keeps the 32-bit
 *    payload word at +0xA4 and stores func_0205e818(word, 3, 4) at +0xA0.
 * 2: same guard; copies a 0x5C-byte packet {offset, size, data} and writes
 *    `size` data bytes to the +0xA0 buffer at `offset`, adding size to the
 *    u16 at +0xE0AC.
 * 3: hands the +0xA0 buffer to func_020cf544 and func_0205e860 (which skips
 *    NULL), clears +0xA0, sets the byte at DS_GLOBAL(u8, data_02106d90)+0xC28, zeroes the
 *    two counters, packs the three 6-byte DS_GLOBAL(Tbl, data_02104d90) entries into a
 *    0x5C-byte record (tag 0x3D) for func_020b04f0, then sends the
 *    func_0205ecc4 pair (kind 0x11 instead of 0xE when the +0x9C byte at
 *    0x286C was 0xD, which is then set to 0xE). */
void func_0207376c(ds_ptr arg0, s32 arg1, ds_ptr arg2) {
    ds_ptr mark;
    ds_ptr pkt_va;
    ds_ptr buf_va;
    ds_ptr base9c;
    Packet *pkt;
    Buf *buf;
    u8 i;
    s32 type;
    s32 value;

    mark   = ds_stack_mark();
    pkt_va = ds_stack_alloc(0x5C);
    buf_va = ds_stack_alloc(0x5C);
    pkt    = DS_PTR(Packet, pkt_va);
    buf    = DS_PTR(Buf, buf_va);

    game_state_push_slot(1);
    switch (arg1) {
        case 6:
            if (DS_VCALL(DS_GLOBAL(ds_ptr, data_021092f4), 0x1C, s32 (*)(ds_ptr), DS_GLOBAL(ds_ptr, data_021092f4)) != 0) {
                value                        = DS_FIELD_R(s32, arg2, 0);
                DS_FIELD_W(s32, arg0, 0xA4, value);
                DS_FIELD_W(s32, arg0, 0xA0, func_0205e818(value, 3, 4));
            }
            break;
        case 2:
            if (DS_VCALL(DS_GLOBAL(ds_ptr, data_021092f4), 0x1C, s32 (*)(ds_ptr), DS_GLOBAL(ds_ptr, data_021092f4)) != 0) {
                ds_memcpy(pkt_va, arg2, 0x5c);
                ds_memcpy((u32)DS_FIELD_R(ds_ptr, arg0, 0xA0) + (u32)pkt->offset, (u32)pkt_va + 4u, (u32)pkt->size);
                DS_FIELD_R(u16, arg0, 0xE0AC) += pkt->size;
            }
            break;
        case 3:
            func_020cf544(DS_FIELD_R(ds_ptr, arg0, 0xA0), DS_FIELD_R(ds_ptr, arg0, 0x9C));
            func_0205e860(DS_FIELD_R(s32, arg0, 0xA0));
            DS_FIELD_W(s32, arg0, 0xA0, 0);
            DS_FIELD_W(u8, DS_ADDR(data_02106d90), 0xC28, 1);
        /* frame counters polled by the wait loop in func_020013a4 */
            DS_GLOBAL(u32, data_02102838)                    = 0;
            DS_GLOBAL(u32, data_02102840)                    = 0; // FAKE: volatile frame-counter store keeps literal loads in target slots
            for (i = 0; i < 3; i++) {
                buf->recs[i].v[4] = DS_GLOBAL(Tbl, data_02104d90).ents[i].e;
                buf->recs[i].v[0] = DS_GLOBAL(Tbl, data_02104d90).ents[i].a;
                buf->recs[i].v[3] = DS_GLOBAL(Tbl, data_02104d90).ents[i].d;
                buf->recs[i].v[1] = DS_GLOBAL(Tbl, data_02104d90).ents[i].c;
                buf->recs[i].v[2] = DS_GLOBAL(Tbl, data_02104d90).ents[i].b;
                buf->tail[i]      = DS_GLOBAL(Tbl, data_02104d90).ents[i].f;
            }
            func_020b04f0(DS_ADDR(data_0210794c), 0x3D, buf_va, 0x5C);
            if (DS_GLOBAL(s32, data_027e02a8) & 3) {
                func_02093c6c(DS_ADDR(data_0210930c), 0);
                func_02087044(DS_ADDR(data_02104d90));
            }
            type   = 0xE;
            base9c = DS_FIELD_R(ds_ptr, arg0, 0x9C);
            if (DS_FIELD_R(u8, base9c, 0x286C) == 0xD) {
                DS_FIELD_W(u8, base9c, 0x286C, 0xE);
                type                                 = 0x11;
            }
            if (DS_VCALL(DS_GLOBAL(ds_ptr, data_021092f4), 0x1C, s32 (*)(ds_ptr), DS_GLOBAL(ds_ptr, data_021092f4)) != 0) {
                game_state_request_transition(DS_ADDR(data_02102900), 4, 0, type, DS_FIELD_R(u8, base9c, 0x286C), 0);
                game_state_request_transition(DS_ADDR(data_02102900), 0x30, 1, 0, 0, 0);
                DS_FIELD_W(u16, arg0, 0xE0B2, DS_FIELD_R(u16, arg2, 4));
            } else {
                game_state_request_transition(DS_ADDR(data_02102900), 4, 0, type, DS_FIELD_R(u8, base9c, 0x286C), 0);
                game_state_request_transition(DS_ADDR(data_02102900), 0x30, 1, 0, 0, 0);
            }
            break;
    }
    game_state_pop_slot();
    ds_stack_restore(mark);
}
