/* Converted from lsw2-cpp (func_0205807c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Slot table of the spawned node class.  It stays in the ROM data area at
// 0x020ff2a0; only its address is taken here.
// original code performs before it copies the triple into the node.
class Vec35807C {
public:
    s32 x;
    s32 y;
    s32 z;
    Vec35807C &operator=(const Vec35807C &other) {
        if (this != &other) {
            x = other.x;
            y = other.y;
            z = other.z;
        }
        return *this;
    }
};

// Partial interface of the spawned node: the methods live in the slot table
// above.  Declarations only, so no vtable is emitted here.  The padding
// reproduces the observed layout of the 0x40 byte object.
typedef struct SpawnNode {
    ds_ptr vtable;
    u8 pad04[0x0c];
    u32 field10;
    u8 pad14[0x14];
    Vec35807C position;
    u32 field34;
    u32 field38;
    u32 field3c;} SpawnNode;

// Partial interface of the scene object; slot 0x24 is the only one used here.
/* Lowered decl-only C++ vtable class SceneObject to DS_VCALL */

void func_0205807c(ds_ptr obj, ds_ptr arg) {
    Vec35807C v;
    ds_ptr scene = func_02067080(obj, DS_FIELD_R(u8, arg, 6), DS_FIELD_R(u8, arg, 7));
    s32 vz             = DS_FIELD_R(s16, arg, 4) << 12;
    s32 vy             = DS_FIELD_R(s16, arg, 2) << 12;
    s32 vx             = DS_FIELD_R(s16, arg, 0) << 12;
    v.x                = vx;
    v.y                = vy;
    v.z                = vz;
    if (scene == 0) {
        return;
    }
    if (DS_FIELD_R(u16, scene, 0xc) & 3) {
        // The original code writes -4096 into a stack slot that it never
        // reads back; volatile keeps the store alive.
        volatile s32 unused = -4096;
        func_0202d934(scene, &v, DS_FIELD_R(u8, arg, 8), DS_FIELD_R(u8, arg, 9), -4096);
        return;
    }
    ds_ptr node = (ds_ptr)func_0205e80c(64, 3, 4);
    if (node) {
        // The node is built in place: the slot table pointer is stored into
        // the object instead of being emitted by a constructor.
        *(void **) node  = (void *) DS_ADDR(data_020ff2a0);
        node->field10    = 0;
        node->position.x = 0;
        node->position.y = 0;
        node->position.z = 0;
        node->field34    = 0;
        node->field38    = 0;
        node->field3c    = 0;
    }
    DS_VCALL(node, 0x04u, void (*)(ds_ptr), node);
    // Same as above: 4096 is written into a stack slot that is not read.
    volatile s32 unused2 = 4096;
    func_0207f6b8(node, scene, -1, 1, -1, 4096, 0, 0, 0, DS_FIELD_R(u8, arg, 9));
    node->position = v;
    func_0207f56c(*(void **) (DS_ADDR(data_02106d90) + 0xad8), node);
    if (DS_FIELD_R(u32, scene, 8) & 0x100000) {
        DS_VCALL(scene, 0x24u, void (*)(ds_ptr, u8, s32, s32, s32), scene, DS_FIELD_R(u8, arg, 8), 1, 1, 0);
    }
}
