/* Converted from lsw2-cpp (func_0206f5b4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.

// Object reached through DS_GLOBAL(ds_ptr, data_021092f4); only slot 0x18 is observed here.
/* Lowered decl-only C++ vtable class Obj6F5B4 to DS_VCALL */

// Object reached through DS_GLOBAL(ds_ptr, data_0210b348); only slot 0x4c is observed here.
/* Lowered decl-only C++ vtable class Owner6F5B4 to DS_VCALL */

// Event payload: a 16-bit value plus a one byte tag.
typedef struct Ev6F5B4 {
    u8 head[4];
    s16 value;
    u8 tag;
    u8 reserved[21];} Ev6F5B4;

typedef struct Buf6F5B4 {
    u8 v[10];
    u8 reserved[18];} Buf6F5B4;

typedef struct Arg6F5B4 {
    u8 pad[0x8c];
    u32 state;
    u8 unk90;} Arg6F5B4;

void func_0206f5b4(ds_ptr arg0) {
    Arg6F5B4 *arg = (Arg6F5B4 *) arg0;
    switch (arg->state) {
        case 0:
            func_0206f848(arg0);
            break;
        case 1:
        case 2:
        case 3:
            break;
        case 5: {
            u8 tag = arg->unk90;
            if ((tag != 0) && (tag != 1) && (tag != 2)) {
            } else {
                if (tag == 2) {
                    Buf6F5B4 buf;
                    s32 i = 0;
                    u8 *p = buf.v;
                    do {
                        if (func_02086534(DS_ADDR(data_02104d90), DS_ADDR(data_020ffa00)[i]) != 0) {
                            *p = (u8) DS_ADDR(data_020ffa00)[i];
                        } else {
                            *p = 100;
                        }
                        i++;
                        p++;
                    } while (i < 10);
                    func_020b04f0(DS_ADDR(data_0210794c), 0x43, (u8 *) &buf, 0xff);
                }
                {
                    Ev6F5B4 ev;
                    ev.value = func_02062ae4(0x1388);
                    ev.tag   = arg->unk90;
                    func_020b04f0(DS_ADDR(data_0210794c), 0x0a, (u8 *) &ev, 0xff);
                }
                DS_GLOBAL(ds_ptr, data_021092f4)->unknown18(0);
                DS_GLOBAL(ds_ptr, data_0210b348)->unknown4c(0);
                arg->state = 6;
            }
            break;
        }
        case 4:
            func_0205ecc4(DS_ADDR(data_02102900), 0x20, 1, 0, 1, 0);
            break;
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            break;
        default:
            break;
    }
    func_02072f94();
}
