/* Converted from lsw2-cpp (func_020386a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */
// action(): vtable slot 0x24, this + four s32 args (ARM: ldr ip,[ip,#0x24]; blx ip).
typedef void (*Entity_action_t)(ds_ptr this_ptr, s32 a1, s32 a2, s32 a3, s32 a4);

// Second object type reached through the container: only slot 0x38 is used.
/* Lowered decl-only C++ vtable class Actor386A0 to DS_VCALL */
// unknown38(): vtable slot 0x38, this + one ds_ptr arg (ARM: ldr r2,[r2,#0x38]; blx r2).
typedef void (*Actor386A0_unknown38_t)(ds_ptr this_ptr, ds_ptr arg);

void func_020386a0(ds_ptr obj) {
    func_02038a14(obj);

    switch (DS_FIELD_R(u8, obj, 0xd)) {
        case 0:
            if ((DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, obj, 4), 0x1b8) & 0x1400600) != 0 &&
                DS_FIELD_R(ds_ptr, obj, 0x10) != 0) {
                DS_FIELD_W(u8, DS_FIELD_R(ds_ptr, obj, 4), 0x6ba, 1);
                if (DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, obj, 0x10), 0x194) & 0x1400000) {
                    DS_VCALL(DS_FIELD_R(ds_ptr, obj, 4), 0x24, Entity_action_t,
                             DS_FIELD_R(ds_ptr, obj, 4), 0x14, 0, 1, 0);
                } else if (DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, obj, 4), 0x6c4) & 2) {
                    DS_VCALL(DS_FIELD_R(ds_ptr, obj, 4), 0x24, Entity_action_t,
                             DS_FIELD_R(ds_ptr, obj, 4), 0x11, 0, 1, 0);
                } else {
                    DS_VCALL(DS_FIELD_R(ds_ptr, obj, 4), 0x24, Entity_action_t,
                             DS_FIELD_R(ds_ptr, obj, 4), 0xe, 0, 1, 0);
                }
                DS_FIELD_W(u32, obj, 0x14, func_020b95bc(0x37, DS_FIELD_R(ds_ptr, obj, 4)));
                DS_FIELD_W(u8, obj, 0xd, 1);
            } else {
                DS_FIELD_R(u8, obj, 0xc) |= 1;
            }
            break;
        case 1:
            if (((u32) (DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, obj, 4), 0x14e) << 0x1e) >> 0x1f) != 1) {
                break;
            }
            if (DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, obj, 0x10), 0x194) & 0x1400000) {
                DS_VCALL(DS_FIELD_R(ds_ptr, obj, 4), 0x24, Entity_action_t,
                         DS_FIELD_R(ds_ptr, obj, 4), 0x15, 1, 1, 0);
                if (DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, obj, 4), 0x1b8) & 0x400000) {
                    ds_ptr actor                  = DS_FIELD_R(ds_ptr, obj, 0x10);
                    DS_FIELD_W(ds_ptr, actor, 0x6ac, DS_FIELD_R(ds_ptr, obj, 4));
                    func_02004b78(actor, 0x25);
                } else if (DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, obj, 4), 0x1b8) & 0x1000000) {
                    ds_ptr actor                  = DS_FIELD_R(ds_ptr, obj, 0x10);
                    DS_FIELD_W(ds_ptr, actor, 0x6ac, DS_FIELD_R(ds_ptr, obj, 4));
                    func_02004b78(actor, 0x26);
                }
                DS_FIELD_W(u8, obj, 0xd, 2);
            } else {
                if (DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, obj, 4), 0x6c4) & 2) {
                    DS_VCALL(DS_FIELD_R(ds_ptr, obj, 4), 0x24, Entity_action_t,
                             DS_FIELD_R(ds_ptr, obj, 4), 0x12, 1, 1, 0);
                } else {
                    DS_VCALL(DS_FIELD_R(ds_ptr, obj, 4), 0x24, Entity_action_t,
                             DS_FIELD_R(ds_ptr, obj, 4), 0xf, 1, 1, 0);
                }
                if (DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, obj, 0x10), 0xc) == 4) {
                    DS_VCALL(DS_FIELD_R(ds_ptr, obj, 0x10), 0x38, Actor386A0_unknown38_t,
                             DS_FIELD_R(ds_ptr, obj, 0x10), DS_FIELD_R(ds_ptr, obj, 4));
                }
                DS_FIELD_W(u8, obj, 0xd, 2);
            }
            break;
        case 4:
            if (DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, obj, 0x10), 0x194) & 0x1400000) {
                DS_VCALL(DS_FIELD_R(ds_ptr, obj, 4), 0x24, Entity_action_t,
                         DS_FIELD_R(ds_ptr, obj, 4), 0x16, 0, 1, 0);
            } else if (DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, obj, 4), 0x6c4) & 2) {
                DS_VCALL(DS_FIELD_R(ds_ptr, obj, 4), 0x24, Entity_action_t,
                         DS_FIELD_R(ds_ptr, obj, 4), 0x13, 0, 1, 0);
            } else {
                DS_VCALL(DS_FIELD_R(ds_ptr, obj, 4), 0x24, Entity_action_t,
                         DS_FIELD_R(ds_ptr, obj, 4), 0x10, 0, 1, 0);
            }
            DS_FIELD_W(u8, obj, 0xd, 3);
            break;
        case 3:
            if (((u32) (DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, obj, 4), 0x14e) << 0x1e) >> 0x1f) != 1) {
                break;
            }
            DS_FIELD_W(u8, DS_FIELD_R(ds_ptr, obj, 4), 0x6ba, 0);
            DS_FIELD_W(u8, DS_FIELD_R(ds_ptr, obj, 4), 0x1ad, 0);
            DS_FIELD_R(u8, obj, 0xc) |= 1;
            break;
        default:
            break;
    }
}
