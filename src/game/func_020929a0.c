/* Converted from lsw2-cpp (func_020929a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* A halfword-sized argument that the callee reads back as a u16. */
typedef struct {
    u16 v;} HalfWordArg;

/* A word-sized argument (a radius) passed by value. */
typedef struct {
    s32 v;} WordArg;

/* One 0x38 byte entry of the table at 0x021019f4. */
typedef struct {
    ds_ptr f0;
    ds_ptr f4;
    u8 pad[0x30];} Ent;

/* Picks the object closest to the one selected by arg1.
 *
 * arg0 is the manager object, arg1 the index of the selected entry.  The
 * entry pointer of a slot lives at offset 0x4c of the four byte slot table,
 * so slot n is at DS_FIELD_R(ds_ptr, arg0, n * 4 + 0x4c).
 *
 * When the game state is 0x10 the linked list of candidates is searched, the
 * matching node is stored at +0x928 of the manager.  Otherwise the four slots
 * are compared with each other and the partner index is stored at +0x92c.
 */
s32 game_party_find_switch_target(ds_ptr arg0, u32 arg1) {
    if (func_02093fd0(game_world_get_level_id(arg0)) == 0x10) {
        ds_ptr entry;
        ds_ptr node;
        u32 flags;
        u32 kind;
        s32 id;
        HalfWordArg ha;
        WordArg wa;

        for (entry = DS_PTR(Ent, DS_ADDR(data_021019f4))[DS_GLOBAL(s32, data_027e02a4)].f4;
             entry != 0;
             entry = DS_FIELD_R(ds_ptr, entry, 4)) {
            node = DS_FIELD_R(ds_ptr, entry, 0);
            kind = DS_FIELD_R(u16, node, 0xc);
            if (kind - 1 > 1) {
                continue;
            }
            if (DS_FIELD_R(u8, node, 0x40) == 0) {
                continue;
            }
            flags = DS_FIELD_R(u32, node, 8);
            if ((flags & 0x2) == 0x2 || (flags & 0x800) == 0x800 || (flags & 0x2000000) == 0x2000000) {
                continue;
            }
            if ((flags & 0x1) != 0x1) {
                continue;
            }
            if (arg1 == DS_FIELD_R(u8, node, 0x5da)) {
                continue;
            }
            id = DS_FIELD_R(u8, node, 0x5da) & 0xff;
            if (DS_GLOBAL(s32, data_027e02a8) & 0x40) {
                if (id < func_02073034()) {
                    continue;
                }
            }
            ha.v = 0x2aaa;
            wa.v = 0x14000;
            if (func_02017fb8(DS_FIELD_R(ds_ptr, arg0, arg1 * 4 + 0x4c), node, wa.v, ha.v)) {
                DS_FIELD_W(ds_ptr, arg0, 0x928, node);
                DS_FIELD_W(u8, arg0, 0x92d, arg1);
                return 1;
            }
        }
    } else {
        u32 i;
        HalfWordArg ha;
        WordArg wa;

        for (i = 0; i < 4; i++) {
            if (i == arg1 || DS_FIELD_R(ds_ptr, arg0, i * 4 + 0x4c) == 0) {
                continue;
            }
            if (DS_GLOBAL(s32, data_027e02a8) & 0x40) {
                if (i < func_02073034()) {
                    continue;
                }
            }
            ha.v = 0x2aaa;
            wa.v = 0x14000;
            if (func_02017fb8(DS_FIELD_R(ds_ptr, arg0, arg1 * 4 + 0x4c),
                              DS_FIELD_R(ds_ptr, arg0, i * 4 + 0x4c), wa.v, ha.v)) {
                DS_FIELD_W(u8, arg0, 0x92d, arg1);
                DS_FIELD_W(u8, arg0, 0x92c, i);
                DS_FIELD_W(u8, arg0, 0x925, 1);
                return 1;
            }
        }
    }
    return 0;
}
