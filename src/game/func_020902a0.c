/* Converted from lsw2-cpp (func_020902a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

class Obj902A0;

// Partial interface of the polymorphic elements of the two ROM arrays.
// The elements are always reached through this base type, so the calls stay
// virtual (mwcc devirtualises calls on a complete object); only the slots
// that are dispatched here are named.  The vtables themselves stay in the ROM.
typedef struct ActorBase {
    ds_ptr vtable;
    u8 field04[52];} ActorBase;

// The concrete element type of the ROM arrays.
class Actor902A0 : public ActorBase {};

// The list element: an object pointer and the link to the next element.
class Obj902A0 {
public:
    u8 pad00[8];
    u32 f08;  // Bit 2 is tested.
    u16 f0c;  // Must be 4.
    u8 f0e;  // Index into the owner's bit mask; 0xff is skipped.
    u8 pad0f[0x199];
    u16 f1a8; // |= 0x200.
};

typedef struct Node902A0 {
    ds_ptr obj;
    ds_ptr next;} Node902A0;

// The owner object: an embedded actor at 0x390 and a bit mask at 0x3cc.
class Owner902A0 {
public:
    u8 pad000[0x390];
    ActorBase f390;
    u32 pad3c8;
    u32 f3cc;
};

void func_020902a0(ds_ptr sl, ds_ptr sb, s32 flag) {
    Node902A0 *node = DS_FIELD_R(ds_ptr, sb, 4);

    while (node != 0) {
        // The link is read before the body: func_0205d4c8() may drop the
        // current element from the list.  This order also keeps the two
        // member loads separate (no ldm) and gives the ROM's register use.
        Node902A0 *next = node->next;
        Obj902A0 *o     = node->obj;
        if (DS_FIELD_R(u16, o, 0xc) == 4) {
            u8 idx = DS_FIELD_R(u8, o, 0xe);
            if (idx != 0xff) {
                if (DS_FIELD_R(u32, sl, 0x3cc) & (1u << idx)) {
                    if (flag == 0) {
                        ((ds_ptr) DS_ADDR(data_021019f4))->unknown08(o);
                        if ((DS_FIELD_R(u32, o, 8) & 4) == 4) {
                            ((ds_ptr) DS_ADDR(data_02101a64))->unknown08(o);
                        }
                        DS_FIELD_R(u16, o, 0x1a8) |= 0x200;
                        func_0205d4c8(sb, node);
                    }
                } else {
                    if (flag != 0) {
                        sl->f390.unknown08(o);
                        if ((DS_FIELD_R(u32, o, 8) & 4) == 4) {
                            ((ds_ptr) DS_ADDR(data_02101a64))->unknown0c(o);
                        }
                        func_0205d4c8(sb, node);
                        func_02055210(DS_ADDR(data_021094ac), o);
                    }
                }
            }
        }
        node = next;
    }
}
