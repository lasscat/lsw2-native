/* Converted from lsw2-cpp (func_0205cd20) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct HuffNode {
    u16 child[2];} HuffNode;

typedef struct HuffState {
    ds_ptr offsets;
    ds_ptr data;
    ds_ptr tree;} HuffState;

s32 game_text_decompress_huffman(s32 idx, ds_ptr out_va, s32 size) {
    u8 *out = (out_va != 0u) ? DS_PTR(u8, out_va) : NULL;
    u8 *buf;
    u8 *src;
    u32 n;
    u32 bit;
    s32 bits;
    u16 val;
    u32 pending;
    u32 node;
    u8 b;

    val     = 0;
    pending = 0;
    ds_ptr buf_va = DS_GLOBAL(HuffState, data_020fe5c8).data;
    if (buf_va == 0u) {
        return 1;
    }
    buf     = DS_PTR(u8, buf_va);
    n    = 0;
    bit  = 0;
    src  = buf + DS_PTR(u32, DS_GLOBAL(HuffState, data_020fe5c8).offsets)[(u32)idx];
    bits = *src;
    src++;
    do {
        node = 0x100;
        do {
            if ((bits >> bit) & 1) {
                node = DS_PTR(HuffNode, DS_GLOBAL(HuffState, data_020fe5c8).tree)[node - 0x100].child[1];
            } else {
                node = DS_PTR(HuffNode, DS_GLOBAL(HuffState, data_020fe5c8).tree)[node - 0x100].child[0];
            }
            bit++;
            if (bit == 8) {
                bits = *src++;
                bit  = 0;
            }
        } while (node >= 0x100);
        b        = (u8) node;
        out[n++] = b;
        if (b >= 0xf0 && pending == 0) {
            val     = (u16) (b << 8);
            pending = 1;
        } else if (pending != 0) {
            val |= (u8) node;
            pending = 0;
        } else if (pending == 0) { // FAKE: redundant re-test, reproduces predicated eq block
            val = 0;
            val |= (u8) node; // FAKE: zero then OR of the low byte reproduces the orr #0 in the original
        }
        if (out[n - 1] != 0 && n == size) {
            return 2;
        }
    } while (val != 0);
    return 0;
}
