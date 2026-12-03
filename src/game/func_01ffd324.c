/*
 * Pure native C11 rewrite of func_01ffd324 (0x01ffd324, 356 B ITCM hand-asm).
 *
 * NitroSDK ARM9 OS_IrqHandler_ThreadSwitch:
 *   1. Wake every thread queued in `OSi_IrqThreadQueue` (state = 1 READY,
 *      clear queue/prev/next links), clear queue head/tail, and set
 *      `OSi_ThreadInfo.isNeedRescheduling = 1`.
 *   2. If rescheduling is needed, select the highest-priority READY thread
 *      from `OSi_ThreadInfo.list`.
 *   3. If it differs from `OSi_ThreadInfo.current`, invoke any registered
 *      `switchCallback(cur, next)`, save coprocessor & CPU context of `cur`,
 *      and restore `next`.
 */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct DsThread {
    u8     context[0x48];
    u8     cp_context[0x1C]; /* +0x48: CP_SaveContext / CPi_RestoreContext */
    u32    state;            /* +0x64: 1 == OS_THREAD_STATE_READY */
    ds_ptr next;             /* +0x68: OSi_ThreadInfo.list link */
    u8     pad6c[0x0C];
    ds_ptr queue;            /* +0x78 */
    ds_ptr prev_link;        /* +0x7C */
    ds_ptr next_link;        /* +0x80 */
} DsThread;

typedef struct DsThreadQueue {
    ds_ptr head; /* +0x00 */
    ds_ptr tail; /* +0x04 */
} DsThreadQueue;

typedef struct DsThreadInfo {
    u16    isNeedRescheduling; /* +0x00 */
    u16    irqDepth;           /* +0x02 */
    ds_ptr current;            /* +0x04 */
    ds_ptr list;               /* +0x08 */
    ds_ptr switchCallback;     /* +0x0C */
} DsThreadInfo;

void func_01ffd324(void) {
    DsThreadQueue *irq_q = DS_PTR(DsThreadQueue, DS_ADDR(OSi_IrqThreadQueue));
    DsThreadInfo  *info  = DS_PTR(DsThreadInfo, DS_ADDR(OSi_ThreadInfo));

    ds_ptr t_va = irq_q->head;
    if (t_va != 0u) {
        while (t_va != 0u) {
            DsThread *t  = DS_PTR(DsThread, t_va);
            ds_ptr    nx = t->next_link;
            t->state     = 1u;
            t->queue     = 0u;
            t->prev_link = 0u;
            t->next_link = 0u;
            t_va         = nx;
        }
        irq_q->head              = 0u;
        irq_q->tail              = 0u;
        info->isNeedRescheduling = 1u;
    }

    if (info->isNeedRescheduling == 0u) {
        return;
    }
    info->isNeedRescheduling = 0u;

    ds_ptr next_va = info->list;
    while (next_va != 0u) {
        DsThread *cand = DS_PTR(DsThread, next_va);
        if ((u16)cand->state == 1u) {
            break;
        }
        next_va = cand->next;
    }
    if (next_va == 0u) {
        return;
    }

    ds_ptr cur_va = info->current;
    if (next_va == cur_va) {
        return;
    }

    if (info->switchCallback != 0u) {
        DS_ICALL(info->switchCallback, void (*)(ds_ptr, ds_ptr), cur_va, next_va);
    }

    info->current = next_va;
    CP_SaveContext(cur_va + 0x48u);
    if (OS_SaveContext(cur_va) == 0) {
        CPi_RestoreContext(next_va + 0x48u);
        OS_LoadContext(next_va);
    }
}
