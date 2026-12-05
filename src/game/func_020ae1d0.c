/* Converted from lsw2-cpp (func_020ae1d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct WmCb {
    u16 apiid;
    u16 err;
    u16 pad4;
    u16 pad6;
    u16 state;
    u16 pad_a[3];
    u16 aid;} WmCb;

typedef struct WmState {
    u8 pad0[0xE];
    u16 bitmap;
    s32 (*cb)(WmCb *);
    u8 pad14[0x48 - 0x14];
    s32 flag;} WmState;

enum {
    STATE_CHILD_CONNECTED    = 0x7,
    STATE_CHILD_DISCONNECTED = 0x9
};

/* WM_StartParent callback (registered by func_020ae170). The trace strings
 * "StartParent - child (aid %x) disconnected" and "unknown indicate, state = %d"
 * name the aid and state fields; bit is the child's bit in the connect bitmap. */
void func_020ae1d0(ds_ptr arg) {
    WmCb *cb      = DS_PTR(WmCb, arg);
    const u16 bit = (u16) (1 << cb->aid);

    if (cb->err != 0) {
        func_020ad8b4(cb->err);
        func_020ad7a4(9);
        return;
    }
    switch (cb->state) {
        case STATE_CHILD_CONNECTED:
            if (DS_GLOBAL(WmState, data_0210b320).cb != 0) {
                if (DS_GLOBAL(WmState, data_0210b320).cb(cb) == 0) {
                    s32 r = WM_Disconnect(0, cb->aid);
                    if (r != 2) {
                        func_020ad8b4(r);
                        func_020ad7a4(9);
                    }
                    break;
                }
            }
            DS_GLOBAL(WmState, data_0210b320).bitmap |= bit;
            break;
        case STATE_CHILD_DISCONNECTED:
            func_020ad528(DS_ADDR(data_02100120), cb->aid);
            DS_GLOBAL(WmState, data_0210b320).bitmap &= ~bit;
            break;
        case 0:
            if (func_020ae2f8() == 0) {
                func_020ad7a4(9);
            }
            break;
        default:
            func_020ad528(DS_ADDR(data_0210014c), cb->state);
            break;
        case 2:
            break;
    }
    DS_GLOBAL(WmState, data_0210b320).flag = 0x29;
}
