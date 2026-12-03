/* Converted from lsw2-cpp (func_02091688) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
// Slot 0x0c receives "slot + 0xb0", as in src/auto/func_020914d0.cpp.
typedef struct Entity91688 {
    ds_ptr vtable;
    u8 pad04[0x1C - 0x4];
    u8 type;
    u8 pad1d[0x24 - 0x1D];
    s32 id;
    u8 pad28[0x38 - 0x28];
    u8 state;} Entity91688;

typedef struct {
    u8 pad00[0x8];
    u32 flags; // 0x8} Slot91688;

typedef struct Node91688 {
    ds_ptr ent;
    ds_ptr next;} Node91688;

typedef struct {
    u8 pad00[0x4];
    ds_ptr list; // 0x4
    u8 pad08[0x4C - 0x8];
    ds_ptr slots[4]; // 0x4c} Owner91688;

void func_02091688(ds_ptr arg0) {
    s32 msg[7];
    s32 hit;
    u8 i;
    Node91688 *node;
    Node91688 *next;
    ds_ptr ent;
    ds_ptr queue;

    node = arg0->list;
    if (node == NULL) {
        return;
    }
    queue = DS_ADDR(data_0210794c);
    do {
        next = node->next;
        ent  = node->ent;
        if ((u8) (ent->type + 0xFB) <= 5) {
            hit = 0;
            for (i = 0; i < 4; i++) {
                if (arg0->slots[i] != NULL && (arg0->slots[i]->flags & 0x802) == 0 &&
                    func_0204a880(arg0->slots[i] + 0x5CE) != 0 && DS_VCALL(ent, 0x0cu, s32 (*)(ds_ptr, ds_ptr), ent, arg0->slots[i] + 0xB0) != 0) {
                    hit = 1;
                    if (func_020976e0(ent, arg0->slots[i]) != 0) {
                        if ((DS_GLOBAL(u32, data_027e02a8) & 0x40) == 0) {
                            func_0209678c(arg0, ent);
                        } else {
                            msg[0] = ent->id;
                            func_020b04f0(queue, 0x1B, msg, 0xFF);
                        }
                    }
                }
            }
            if (hit == 0) {
                ent->state = 0;
            }
        }
        node = next;
    } while (node != NULL);
}
