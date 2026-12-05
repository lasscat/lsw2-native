/* Converted from lsw2-cpp (func_020187d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class C187D0Object to DS_VCALL */

typedef struct {
    u16 v;} Angle;

// Three 16-bit angles built on the stack; only the third one is passed on.
typedef struct {
    Angle a, b, c;} Rot;

// Per-type records in .rodata: a u16 data_020eb7b8 index at +0 and a flag byte at +0xA
// (DS_ADDR(data_020f4d16)). const matters: the base call's stack argument may then be stored after the
// record load, as in the original prologue.

enum {
    RECORD_SIZE = 12, // stride of the per-type records at DS_ADDR(data_020f4d0c)
};

/* Constructor-shaped initializer for the class whose vtable is DS_GLOBAL(s32, data_020fd060). recordIndex selects
 * the per-type record at DS_ADDR(data_020f4d0c) (kept at +0x1C3, where func_02018ad8 reads the same
 * records). The shared base initializer func_0200fe94 gets the record's data_020eb7b8 index
 * (applied unless it is 0x276) and forwards initialConfig to func_02017908, which copies it into
 * the transform at +0x8C. Then this class's defaults are set, three of the base's no-op hooks are
 * replaced, func_02001990(self, 1) hands the object once to slot 0x08 of the manager selected by
 * data_027e02a4, and two record flag bits are copied into the +8 flags. Some records acquire
 * entries from the DS_ADDR(data_02101ae4) pool: func_02018420 reuses an existing entry of that kind
 * (raising its u16 use count) unless byte 0 of the kind's data_020e5d08 record is set, else it
 * creates one. Finally the base slot-0x24 routine func_020107c8 runs with key 0x2C for record 8,
 * else 0. Returns self.
 */
ds_ptr func_020187d0(ds_ptr self, s32 recordIndex, s32 arg2, s32 flag, s32 a4, s32 initialConfig, s32 a6) {
    func_0200fe94(self, 0x10, DS_FIELD_R(u16, DS_ADDR(data_020f4d0c), (u32) recordIndex * RECORD_SIZE), a4, initialConfig);
    DS_FIELD_W(ds_ptr, self, 0, DS_ADDR(data_020fd060));
    // The DS_GLOBAL(s32, func_02019498) hook ignores other objects whose byte at +0x5DA equals this value.
    DS_FIELD_W(s32, self, 0x1bc, 4);
    DS_FIELD_W(u8, self, 0x1c0, 0);
    DS_FIELD_W(u8, self, 0x1c1, 0); // all three hooks below return early while this is set
    DS_FIELD_W(u8, self, 0x1c2, flag != 0); // the DS_GLOBAL(s32, func_02019450) hook branches on it
    DS_FIELD_W(u8, self, 0x1c3, recordIndex);
    DS_FIELD_W(u8, self, 0x1c4, arg2);
    // Declared here, not at the switch: the placement decides the register allocation.
    s32 lookupKey                 = 0;
    DS_FIELD_W(u16, self, 0x1c6, 0);
    // +0x1C8/+0x1CC receive pool entries in the switch; +0x1D0 receives a6 for record 8.
    DS_FIELD_W(s32, self, 0x1c8, 0);
    DS_FIELD_W(s32, self, 0x1cc, 0);
    DS_FIELD_W(s32, self, 0x1d0, 0);
    DS_FIELD_W(s32, self, 0x84, flag != 0 ? 5 : 6); // base default (func_02017908) is 0x1D
    DS_FIELD_W(u16, self, 0x1a8, DS_FIELD_R(u16, self, 0x1a8) | 0x1000);
    // func_02017908 put the empty func_020179b0 in all four hooks; the +0x14 one stays empty.
    DS_FIELD_W(ds_ptr, self, 0x10, DS_ADDR(func_02019418));
    DS_FIELD_W(ds_ptr, self, 0x18, DS_ADDR(func_02019450));
    DS_FIELD_W(ds_ptr, self, 0x1c, DS_ADDR(func_02019498));
    func_02001990(self, 1);
    if (DS_FIELD_R(u8, DS_ADDR(data_020f4d16), (u32) DS_FIELD_R(u8, self, 0x1c3) * RECORD_SIZE) & 4) {
        DS_FIELD_R(u32, self, 8) |= 0x100;
    }
    if (DS_FIELD_R(u8, DS_ADDR(data_020f4d16), (u32) recordIndex * RECORD_SIZE) & 2) {
        DS_FIELD_R(u32, self, 8) |= 0x20;
    }
    switch (recordIndex) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 10:
        case 12:
            DS_FIELD_W(ds_ptr, self, 0x1c8, func_02018420(DS_ADDR(data_02101ae4), 0));
            break;
        case 7:
            DS_FIELD_W(ds_ptr, self, 0x1c8, func_02018420(DS_ADDR(data_02101ae4), 1));
            DS_FIELD_W(ds_ptr, self, 0x1cc, func_02018420(DS_ADDR(data_02101ae4), 2));
            DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, u8), self, 0x8a, 1, 1, 0); // through the vtable, unlike the final call
            break;
        case 8:
            DS_FIELD_W(s32, self, 0x1d0, a6);
            lookupKey                     = 0x2c;
            break;
        case 9: {
            Rot rot;
        // Place the kind-3 entry at the transform position (+0xB0) with an angle of
        // rotation[1] (+0xCA) minus 0x4000; func_020186ec copies both into the entry's state,
        // flagging the ones that change.
            DS_FIELD_W(ds_ptr, self, 0x1c8, func_02018420(DS_ADDR(data_02101ae4), 3));
            rot.c.v                         = DS_FIELD_R(u16, self, 0xca) - 0x4000;
            rot.b.v                         = 0x4000;
            rot.a.v                         = 0x4000;
            func_020186ec(DS_FIELD_R(ds_ptr, self, 0x1c8), self + 0xb0, rot.c.v);
            break;
        }
    }
    func_020107c8(self, lookupKey, 1, 1, 0);
    return self;
}
