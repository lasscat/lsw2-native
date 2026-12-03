/* Converted from lsw2-cpp (func_020be37c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

struct Node;

// Partial interface: the vtables live in ROM data; only slot 0x0c is called.
/* Lowered decl-only C++ vtable class NodeIface to DS_VCALL */

typedef struct NodeVtbl {
    ds_ptr slot[4];} NodeVtbl;

typedef struct Node {
    ds_ptr vt;
    s32 type;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;} Node;

// the matching object (size per type, func_0205e80c(size, 3, 4)), runs the
// shared base initialiser func_020bdfa8, installs that type's vtable (types 8
// and 9 install a base vtable first, then the derived one) and clears its
// fields. Then it stores the tag at +0x04 and passes the record to virtual
// slot 0x0c. The result is not null-checked before that call.
ds_ptr func_020be37c(ds_ptr src_va) {
    u16 *src = (src_va != 0u) ? DS_PTR(u16, src_va) : NULL;
    u16 type = *src;
    Node *node;

    switch (type) {
        case 0:
            node = func_0205e80c(0x18, 3, 4);
            if (node != (Node *) 0) {
                func_020bdfa8(node);
                node->vt    = DS_ADDR(data_021011a4);
                node->unk14 = 0;
            }
            break;
        case 1:
            node = func_0205e80c(0x18, 3, 4);
            if (node != (Node *) 0) {
                func_020bdfa8(node);
                node->vt    = DS_ADDR(data_021012ac);
                node->unk14 = 0;
            }
            break;
        case 2:
            node = func_0205e80c(0x18, 3, 4);
            if (node != (Node *) 0) {
                func_020bdfa8(node);
                node->vt    = DS_ADDR(data_02101264);
                node->unk14 = 0;
            }
            break;
        case 3:
            node = func_0205e80c(0x24, 3, 4);
            if (node != (Node *) 0) {
                func_020bdfa8(node);
                node->vt    = DS_ADDR(data_02101204);
                node->unk14 = 0;
                node->unk18 = 0;
                node->unk1C = 0;
                node->unk20 = 0;
            }
            break;
        case 4:
            node = func_0205e80c(0x18, 3, 4);
            if (node != (Node *) 0) {
                func_020bdfa8(node);
                node->vt    = DS_ADDR(data_021011ec);
                node->unk14 = 0;
            }
            break;
        case 5:
            node = func_0205e80c(0x24, 3, 4);
            if (node != (Node *) 0) {
                func_020bdfa8(node);
                node->vt    = DS_ADDR(data_021011bc);
                node->unk14 = 0;
                node->unk18 = 0;
                node->unk1C = 0;
                node->unk20 = 0;
            }
            break;
        case 6:
            node = func_0205e80c(0x2c, 3, 4);
            if (node != (Node *) 0) {
                func_020bdfa8(node);
                node->vt    = DS_ADDR(data_0210121c);
                node->unk20 = 0;
                node->unk24 = 0;
                node->unk28 = 0;
            }
            break;
        case 7:
            node = func_0205e80c(0x28, 3, 4);
            if (node != (Node *) 0) {
                func_020bdfa8(node);
                node->vt    = DS_ADDR(data_02101234);
                node->unk14 = 0;
                node->unk18 = 0;
                node->unk1C = 0;
                node->unk20 = 0;
            }
            break;
        case 8:
            node = func_0205e80c(0x2c, 3, 4);
            if (node != (Node *) 0) {
                func_020bdfa8(node);
                node->vt    = DS_ADDR(data_02101234);
                node->unk14 = 0;
                node->unk18 = 0;
                node->unk1C = 0;
                node->unk20 = 0;
                node->vt    = DS_ADDR(data_0210124c);
            }
            break;
        case 9:
            node = func_0205e80c(0x1c, 3, 4);
            if (node != (Node *) 0) {
                func_020bdfa8(node);
                node->vt    = DS_ADDR(data_021012ac);
                node->unk14 = 0;
                node->vt    = DS_ADDR(data_02101294);
                node->unk18 = 0;
            }
            break;
        case 10:
            node = func_0205e80c(0x18, 3, 4);
            if (node != (Node *) 0) {
                func_020bdfa8(node);
                node->vt    = DS_ADDR(data_0210127c);
                node->unk14 = 0;
            }
            break;
    }
    node->type = type;
    ((ds_ptr) node)->load(src);
    return node;
}
