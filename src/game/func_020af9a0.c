/* Converted from lsw2-cpp (func_020af9a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    CHILD_ENTRY_STRIDE = 30,
    CHILD_INFO_SIZE    = 0x16,
};

/* Per-child bit masks (bit index = aid) tracking each child's progress through
   the multiboot parent states; m_a is the set of children that connected. */
typedef struct {
    ds_ptr buf0;
    ds_ptr buf4;
    u16 pad8;
    u16 m_a;
    u16 m_c;
    u16 m_e;
    u16 m_10;
    u16 m_12;
    u16 m_14;} MbState;

/* Parent state callback (registered via MB_CommSetParentStateCallback):
   aid = child id, state = parent state code, arg = state-specific data. */
void func_020af9a0(u16 aid, s32 state, ds_ptr arg_va) {
    u8 *arg = (arg_va != 0u) ? DS_PTR(u8, arg_va) : NULL;
    s32 off;
    ds_ptr child;
    switch (state) {
        case 2:
            if (func_020b01bc() == 2) {
                s32 irq = OS_DisableInterrupts();
                DS_GLOBAL(MbState, data_0210da80).m_a |= 1 << aid;
                OS_RestoreInterrupts(irq);
                off                                      = (aid - 1) * CHILD_ENTRY_STRIDE;
                DS_PTR(u8, DS_ADDR(data_0210daac))[off]   = arg[0xa];
                DS_PTR(u8, DS_ADDR(data_0210daad))[off]   = arg[0xb];
                DS_PTR(u8, DS_ADDR(data_0210daae))[off]   = arg[0xc];
                DS_PTR(u8, DS_ADDR(data_0210daaf))[off]   = arg[0xd];
                DS_PTR(u8, DS_ADDR(data_0210dab0))[off]   = arg[0xe];
                DS_PTR(u8, DS_ADDR(data_0210dab1))[off]   = arg[0xf];
                DS_FIELD_W(u16, DS_ADDR(data_0210dab2), off, aid);
            }
            break;
        case 3: {
            u16 mask;
            s32 irq;
            if (func_020b01e0(aid) == 6) {
                return;
            }
            mask = ~(1 << aid);
            irq  = OS_DisableInterrupts();
            DS_GLOBAL(MbState, data_0210da80).m_a &= mask;
            DS_GLOBAL(MbState, data_0210da80).m_c &= mask;
            DS_GLOBAL(MbState, data_0210da80).m_e &= mask;
            DS_GLOBAL(MbState, data_0210da80).m_10 &= mask;
            DS_GLOBAL(MbState, data_0210da80).m_12 &= mask;
            DS_GLOBAL(MbState, data_0210da80).m_14 &= mask;
            OS_RestoreInterrupts(irq);
            break;
        }
        case 10:
            if (func_020b01bc() != 2) {
                func_020afe4c(aid);
                return;
            }
            DS_GLOBAL(MbState, data_0210da80).m_c |= 1 << aid;
            func_020afdc4(aid);
            child = (ds_ptr) MB_CommGetChildUser(aid);
            if (child != 0u) {
                ds_ptr dst = (ds_ptr)((u32)DS_ADDR(data_0210da94) + 2u + (u32)(aid - 1u) * (u32)CHILD_ENTRY_STRIDE);
                MI_CpuCopy8(child, dst, CHILD_INFO_SIZE);
            }
            break;
        case 14:
            DS_GLOBAL(MbState, data_0210da80).m_c &= ~(1 << aid);
            DS_GLOBAL(MbState, data_0210da80).m_e |= 1 << aid;
            func_020aff04(aid);
            break;
        case 7:
            DS_GLOBAL(MbState, data_0210da80).m_10 &= ~(1 << aid);
            DS_GLOBAL(MbState, data_0210da80).m_12 |= 1 << aid;
            break;
        case 9:
            DS_GLOBAL(MbState, data_0210da80).m_12 &= ~(1 << aid);
            DS_GLOBAL(MbState, data_0210da80).m_14 |= 1 << aid;
            if (DS_GLOBAL(MbState, data_0210da80).m_a == DS_GLOBAL(MbState, data_0210da80).m_14) {
                MB_EndToIdle();
            }
            break;
        case 12:
            if (func_020b01bc() == 4) {
                func_020afcac(5);
            } else {
                func_020afcac(0);
            }
            if (DS_GLOBAL(MbState, data_0210da80).buf0 != 0u) {
                func_0205e860((s32) DS_GLOBAL(MbState, data_0210da80).buf0);
                DS_GLOBAL(MbState, data_0210da80).buf0 = 0;
            }
            if (DS_GLOBAL(MbState, data_0210da80).buf4 != 0u) {
                func_0205e860((s32) DS_GLOBAL(MbState, data_0210da80).buf4);
                DS_GLOBAL(MbState, data_0210da80).buf4 = 0;
            }
            break;
        case 13:
            switch (*(u16 *) arg) {
                case 1:
                case 2:
                case 9:
                    func_020afcac(7);
                    break;
                case 8:
                    break;
            }
            break;
        case 1:
        case 4:
        case 5:
        case 6:
        case 8:
        case 11:
            break;
        default:
            OS_Terminate();
            break;
    }
}
