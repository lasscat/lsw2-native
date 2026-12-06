/*
 * lsw2-native: Pure C11 NitroSystem Expandable Heap (NNS_Fnd*) HLE (M4.3a).
 *
 * Bit-compatible with USA ARM9 NNSFndHeapHead (0x24 B), NNSiFndExpHeapHead
 * (0x14 B), and NNSiFndExpHeapMBlockHead (0x10 B at payload - 0x10) so game
 * helpers like func_020c293c (blockSize at -0xC) and func_020c2944 (groupID at
 * -0xE) inspect heap allocations identically to native DS code.
 */
#include "ds_compat.h"
#include "ds_crash.h"
#include "ds_os.h"
#include "game_protos.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#if defined(__APPLE__)
#include <execinfo.h>
#include <unistd.h>
#endif

enum {
    EXPHEAP_SIG_HEAP  = 0x45585048u, /* 'EXPH' in memory bytes */
    EXPHEAP_SIG_FREE  = 0x4652u,     /* 'FR' */
    EXPHEAP_SIG_USED  = 0x5544u,     /* 'UD' */
    EXPHEAP_HEAD_SIZE = 0x38u,
    EXPHEAP_MBLK_SIZE = 0x10u,
    EXPHEAP_MIN_FREE  = 0x10u,       /* 0x10 header + 0-byte minimum payload */

    EXPHEAP_OFF_ATTR      = 0x20u,
    EXPHEAP_OFF_FREELIST  = 0x24u,
    EXPHEAP_OFF_USEDLIST  = 0x2Cu,
    EXPHEAP_OFF_GROUPID   = 0x34u,
    EXPHEAP_OFF_FEATURE   = 0x36u
};

/* MBlock field offsets relative to block header VA (payload - 0x10) */
enum {
    MBLK_SIG  = 0x00u, /* u16 */
    MBLK_ATTR = 0x02u, /* u16: [0..7]=groupID, [8..14]=alignPad, [15]=dir */
    MBLK_SIZE = 0x04u, /* u32 payload size */
    MBLK_PREV = 0x08u, /* ds_ptr */
    MBLK_NEXT = 0x0Cu  /* ds_ptr */
};

static int heap_check_enabled(void) {
    static int cached = -1;
    if (cached < 0) {
        const char *env = getenv("LSW2_HEAP_CHECK");
        cached = (env != NULL && env[0] != '\0' && env[0] != '0') ? 1 : 0;
    }
    return cached;
}

static void heap_dump_bytes(ds_ptr start_va, u32 len) {
    if (start_va < 0x02000000u || start_va + len > 0x02400000u) {
        return;
    }
    const u8 *p = DS_PTR(const u8, start_va);
    for (u32 i = 0u; i < len; i++) {
        if ((i & 15u) == 0u) {
            fprintf(stderr, "  0x%08x:", start_va + i);
        }
        fprintf(stderr, " %02x", p[i]);
        if ((i & 15u) == 15u || i + 1u == len) {
            fprintf(stderr, "\n");
        }
    }
}

static void heap_verify(const char *tag, ds_ptr heap, ds_ptr arg) {
    if (!heap_check_enabled() || heap == 0u) {
        return;
    }
    ds_ptr start = DS_FIELD_R(ds_ptr, heap, 0x18u);
    ds_ptr end   = DS_FIELD_R(ds_ptr, heap, 0x1Cu);

    for (int is_used = 0; is_used < 2; is_used++) {
        const char *lname   = is_used ? "used" : "free";
        u16         exp_sig = is_used ? (u16)EXPHEAP_SIG_USED : (u16)EXPHEAP_SIG_FREE;
        ds_ptr      list    = heap + (is_used ? EXPHEAP_OFF_USEDLIST : EXPHEAP_OFF_FREELIST);
        ds_ptr      head    = DS_FIELD_R(ds_ptr, list, 0u);
        ds_ptr      tail    = DS_FIELD_R(ds_ptr, list, 4u);
        ds_ptr      cur     = head;
        ds_ptr      prev    = 0u;
        u32         cnt     = 0u;

        while (cur != 0u && cnt < 200000u) {
            int oob = (cur < start || cur + EXPHEAP_MBLK_SIZE > end);
            int bad = oob;
            u16 sig = 0u, attr = 0u;
            u32 bsize = 0u;
            ds_ptr bprev = 0u, bnext = 0u;
            if (!oob) {
                sig   = DS_FIELD_R(u16, cur, MBLK_SIG);
                attr  = DS_FIELD_R(u16, cur, MBLK_ATTR);
                bsize = DS_FIELD_R(u32, cur, MBLK_SIZE);
                bprev = DS_FIELD_R(ds_ptr, cur, MBLK_PREV);
                bnext = DS_FIELD_R(ds_ptr, cur, MBLK_NEXT);
                if (sig != exp_sig || bprev != prev ||
                    (bnext != 0u && (bnext < start || bnext + EXPHEAP_MBLK_SIZE > end)) ||
                    bsize > (end - (cur + EXPHEAP_MBLK_SIZE))) {
                    bad = 1;
                }
            }
            if (bad) {
                char fatal_msg[256];
                snprintf(fatal_msg, sizeof(fatal_msg),
                         "[heap_verify] CORRUPT (%s) heap=0x%08x arg=0x%08x list=%s[%u] cur=0x%08x "
                         "prev=0x%08x head=0x%08x tail=0x%08x bounds=[0x%08x..0x%08x)",
                         tag, heap, arg, lname, cnt, cur, prev, head, tail, start, end);
                fprintf(stderr, "%s\n", fatal_msg);
                ds_runtime_record_fatal(fatal_msg);
                if (!oob) {
                    fprintf(stderr,
                            "  cur hdr: sig=0x%04x attr=0x%04x size=0x%x prev=0x%08x next=0x%08x\n",
                            sig, attr, bsize, bprev, bnext);
                    fprintf(stderr, "  bytes [cur-32 .. cur+16):\n");
                    heap_dump_bytes(cur - 32u, 48u);
                }
                if (prev >= start && prev + EXPHEAP_MBLK_SIZE <= end) {
                    fprintf(stderr,
                            "  prev hdr (0x%08x): sig=0x%04x attr=0x%04x size=0x%x prev=0x%08x next=0x%08x\n",
                            prev, DS_FIELD_R(u16, prev, MBLK_SIG), DS_FIELD_R(u16, prev, MBLK_ATTR),
                            DS_FIELD_R(u32, prev, MBLK_SIZE), DS_FIELD_R(ds_ptr, prev, MBLK_PREV),
                            DS_FIELD_R(ds_ptr, prev, MBLK_NEXT));
                }
                ds_ptr target = bad ? cur : 0u;
                ds_ptr ucur   = DS_FIELD_R(ds_ptr, heap + EXPHEAP_OFF_USEDLIST, 0u);
                u32    ucnt   = 0u;
                while (ucur >= start && ucur + EXPHEAP_MBLK_SIZE <= end && ucnt < 200000u) {
                    u32    usize = DS_FIELD_R(u32, ucur, MBLK_SIZE);
                    u16    uattr = DS_FIELD_R(u16, ucur, MBLK_ATTR);
                    ds_ptr uend  = ucur + EXPHEAP_MBLK_SIZE + usize;
                    if (uend == target || (ucur < target && target < uend)) {
                        fprintf(stderr,
                                "  preceding/containing used blk=0x%08x payload=0x%08x size=0x%x end=0x%08x group=%u\n",
                                ucur, ucur + EXPHEAP_MBLK_SIZE, usize, uend, (u32)(uattr & 0xFFu));
                    }
                    ds_ptr unext = DS_FIELD_R(ds_ptr, ucur, MBLK_NEXT);
                    if (unext == 0u || unext < start || unext + EXPHEAP_MBLK_SIZE > end) {
                        break;
                    }
                    ucur = unext;
                    ucnt++;
                }
#if defined(__APPLE__)
                void *frames[32];
                int   nf = backtrace(frames, 32);
                backtrace_symbols_fd(frames, nf, STDERR_FILENO);
#endif
                abort();
            }
            prev = cur;
            cur  = bnext;
            cnt++;
        }
        if (cnt >= 200000u || (cur == 0u && prev != tail)) {
            char fatal_msg[256];
            snprintf(fatal_msg, sizeof(fatal_msg),
                     "[heap_verify] TAIL/CYCLE (%s) heap=0x%08x arg=0x%08x list=%s cnt=%u prev=0x%08x tail=0x%08x",
                     tag, heap, arg, lname, cnt, prev, tail);
            fprintf(stderr, "%s\n", fatal_msg);
            ds_runtime_record_fatal(fatal_msg);
#if defined(__APPLE__)
            void *frames[32];
            int   nf = backtrace(frames, 32);
            backtrace_symbols_fd(frames, nf, STDERR_FILENO);
#endif
            abort();
        }
    }
}

static void mblk_list_remove(ds_ptr list_va, ds_ptr blk_va) {
    ds_ptr head = DS_FIELD_R(ds_ptr, list_va, 0u);
    ds_ptr tail = DS_FIELD_R(ds_ptr, list_va, 4u);
    ds_ptr prev = DS_FIELD_R(ds_ptr, blk_va, MBLK_PREV);
    ds_ptr next = DS_FIELD_R(ds_ptr, blk_va, MBLK_NEXT);

    if (prev != 0u) {
        DS_FIELD_W(ds_ptr, prev, MBLK_NEXT, next);
    } else if (head == blk_va) {
        DS_FIELD_W(ds_ptr, list_va, 0u, next);
    }

    if (next != 0u) {
        DS_FIELD_W(ds_ptr, next, MBLK_PREV, prev);
    } else if (tail == blk_va) {
        DS_FIELD_W(ds_ptr, list_va, 4u, prev);
    }
}

static void mblk_list_insert(ds_ptr list_va, ds_ptr blk_va, ds_ptr prev_va) {
    ds_ptr head = DS_FIELD_R(ds_ptr, list_va, 0u);
    ds_ptr tail = DS_FIELD_R(ds_ptr, list_va, 4u);
    ds_ptr next_va;

    if (prev_va == 0u) {
        next_va = head;
        DS_FIELD_W(ds_ptr, list_va, 0u, blk_va);
    } else {
        next_va = DS_FIELD_R(ds_ptr, prev_va, MBLK_NEXT);
        DS_FIELD_W(ds_ptr, prev_va, MBLK_NEXT, blk_va);
    }

    if (next_va != 0u) {
        DS_FIELD_W(ds_ptr, next_va, MBLK_PREV, blk_va);
    } else {
        DS_FIELD_W(ds_ptr, list_va, 4u, blk_va);
    }

    if (head == 0u && tail == 0u) {
        DS_FIELD_W(ds_ptr, list_va, 0u, blk_va);
        DS_FIELD_W(ds_ptr, list_va, 4u, blk_va);
    }

    DS_FIELD_W(ds_ptr, blk_va, MBLK_PREV, prev_va);
    DS_FIELD_W(ds_ptr, blk_va, MBLK_NEXT, next_va);
}

static void init_mblock(ds_ptr blk_va, u16 sig, u16 attr, u32 payload_size) {
    DS_FIELD_W(u16, blk_va, MBLK_SIG, sig);
    DS_FIELD_W(u16, blk_va, MBLK_ATTR, attr);
    DS_FIELD_W(u32, blk_va, MBLK_SIZE, payload_size);
    DS_FIELD_W(ds_ptr, blk_va, MBLK_PREV, 0u);
    DS_FIELD_W(ds_ptr, blk_va, MBLK_NEXT, 0u);
}

static int recycle_region(ds_ptr heap_va, ds_ptr start_va, ds_ptr end_va) {
    if (end_va <= start_va) {
        return 0;
    }

    ds_ptr free_list = heap_va + EXPHEAP_OFF_FREELIST;
    ds_ptr prev_free = 0u;
    ds_ptr next_free = DS_FIELD_R(ds_ptr, free_list, 0u);

    while (next_free != 0u && next_free < start_va) {
        prev_free = next_free;
        next_free = DS_FIELD_R(ds_ptr, next_free, MBLK_NEXT);
    }

    int merge_left = 0;
    if (prev_free != 0u) {
        ds_ptr prev_end = prev_free + EXPHEAP_MBLK_SIZE + DS_FIELD_R(u32, prev_free, MBLK_SIZE);
        if (prev_end == start_va) {
            merge_left = 1;
        }
    }

    int merge_right = (next_free != 0u && next_free == end_va);

    if (merge_left && merge_right) {
        ds_ptr right_end = next_free + EXPHEAP_MBLK_SIZE + DS_FIELD_R(u32, next_free, MBLK_SIZE);
        mblk_list_remove(free_list, next_free);
        DS_FIELD_W(u32, prev_free, MBLK_SIZE, right_end - (prev_free + EXPHEAP_MBLK_SIZE));
        return 1;
    }
    if (merge_left) {
        DS_FIELD_W(u32, prev_free, MBLK_SIZE, end_va - (prev_free + EXPHEAP_MBLK_SIZE));
        return 1;
    }
    if (merge_right) {
        ds_ptr right_end = next_free + EXPHEAP_MBLK_SIZE + DS_FIELD_R(u32, next_free, MBLK_SIZE);
        ds_ptr rp        = DS_FIELD_R(ds_ptr, next_free, MBLK_PREV);
        ds_ptr rn        = DS_FIELD_R(ds_ptr, next_free, MBLK_NEXT);

        init_mblock(start_va, EXPHEAP_SIG_FREE, 0u, right_end - (start_va + EXPHEAP_MBLK_SIZE));
        DS_FIELD_W(ds_ptr, start_va, MBLK_PREV, rp);
        DS_FIELD_W(ds_ptr, start_va, MBLK_NEXT, rn);

        if (rp != 0u) {
            DS_FIELD_W(ds_ptr, rp, MBLK_NEXT, start_va);
        } else {
            DS_FIELD_W(ds_ptr, free_list, 0u, start_va);
        }
        if (rn != 0u) {
            DS_FIELD_W(ds_ptr, rn, MBLK_PREV, start_va);
        } else {
            DS_FIELD_W(ds_ptr, free_list, 4u, start_va);
        }
        return 1;
    }

    if ((end_va - start_va) < EXPHEAP_MIN_FREE) {
        return 0;
    }
    init_mblock(start_va, EXPHEAP_SIG_FREE, 0u, end_va - (start_va + EXPHEAP_MBLK_SIZE));
    mblk_list_insert(free_list, start_va, prev_free);
    return 1;
}

static u32 align_up_u32(u32 val, u32 align) {
    return ((val + align - 1u) / align) * align;
}

static u32 align_down_u32(u32 val, u32 align) {
    return (val / align) * align;
}

static void register_heap(ds_ptr heap) {
    enum { LINK_PREV = 0x04, LINK_NEXT = 0x08, CHILDREN = 0x0C };
    ds_ptr list = DS_ADDR(sRootList);
    if (!DS_GLOBAL(u32, sRootListInitialized)) {
        DS_FIELD_W(u16, list, 0x0Au, LINK_PREV);
        DS_GLOBAL(u32, sRootListInitialized) = 1u;
    }
    DS_FIELD_W(u16, heap + CHILDREN, 0x0Au, LINK_PREV);

    /* NNSi_FndInitHeapHead appends to the innermost containing heap's list. */
    ds_ptr sibling = DS_FIELD_R(ds_ptr, list, 0u);
    while (sibling != 0u) {
        if (heap >= DS_FIELD_R(ds_ptr, sibling, 0x18u) &&
            heap < DS_FIELD_R(ds_ptr, sibling, 0x1Cu)) {
            list = sibling + CHILDREN;
            sibling = DS_FIELD_R(ds_ptr, list, 0u);
        } else {
            sibling = DS_FIELD_R(ds_ptr, sibling, LINK_NEXT);
        }
    }
    ds_ptr tail = DS_FIELD_R(ds_ptr, list, 4u);
    if (tail == 0u) {
        DS_FIELD_W(ds_ptr, list, 0u, heap);
    } else {
        DS_FIELD_W(ds_ptr, tail, LINK_NEXT, heap);
        DS_FIELD_W(ds_ptr, heap, LINK_PREV, tail);
    }
    DS_FIELD_W(ds_ptr, list, 4u, heap);
    DS_FIELD_W(u16, list, 8u, (u16)(DS_FIELD_R(u16, list, 8u) + 1u));
}

ds_ptr NNS_FndCreateExpHeapEx(ds_ptr start, u32 size, u16 option) {
    ds_ptr end   = (start + size) & ~3u;
    ds_ptr base  = (start + 3u) & ~3u;

    if (base > end || (end - base) < (EXPHEAP_HEAD_SIZE + EXPHEAP_MIN_FREE)) {
        return 0u;
    }

    memset(DS_PTR(u8, base), 0, EXPHEAP_HEAD_SIZE);

    DS_FIELD_W(u32, base, 0x00u, EXPHEAP_SIG_HEAP);
    DS_FIELD_W(ds_ptr, base, 0x18u, base + EXPHEAP_HEAD_SIZE);
    DS_FIELD_W(ds_ptr, base, 0x1Cu, end);
    DS_FIELD_W(u32, base, EXPHEAP_OFF_ATTR, (u8)option);
    register_heap(base);

    ds_ptr first_free = base + EXPHEAP_HEAD_SIZE;
    init_mblock(first_free, EXPHEAP_SIG_FREE, 0u, end - (first_free + EXPHEAP_MBLK_SIZE));
    DS_FIELD_W(ds_ptr, base, EXPHEAP_OFF_FREELIST + 0u, first_free);
    DS_FIELD_W(ds_ptr, base, EXPHEAP_OFF_FREELIST + 4u, first_free);

    return base;
}

ds_ptr NNS_FndAllocFromExpHeapEx(ds_ptr heap, u32 size, s32 alignment) {
    if (heap == 0u) {
        return 0u;
    }
    heap_verify("alloc_pre", heap, size);
    if (size == 0u) {
        size = 1u;
    }
    size = (size + 3u) & ~3u;

    u32 dir = (alignment < 0) ? 1u : 0u;
    u32 align;
    if (alignment == 0) {
        align = 4u;
    } else if (alignment < 0) {
        align = (u32)(-(s64)alignment);
    } else {
        align = (u32)alignment;
    }
    if (align < 4u) {
        align = 4u;
    }

    u16    feature   = DS_FIELD_R(u16, heap, EXPHEAP_OFF_FEATURE);
    int    best_fit  = ((feature & 1u) != 0u);
    ds_ptr free_list = heap + EXPHEAP_OFF_FREELIST;
    ds_ptr used_list = heap + EXPHEAP_OFF_USEDLIST;

    ds_ptr chosen_blk     = 0u;
    ds_ptr chosen_payload = 0u;
    u32    chosen_bsize   = 0xFFFFFFFFu;

    ds_ptr cur = (dir == 0u) ? DS_FIELD_R(ds_ptr, free_list, 0u)
                             : DS_FIELD_R(ds_ptr, free_list, 4u);
    while (cur != 0u) {
        u32    bsize     = DS_FIELD_R(u32, cur, MBLK_SIZE);
        ds_ptr blk_start = cur;
        ds_ptr blk_end   = cur + EXPHEAP_MBLK_SIZE + bsize;
        ds_ptr payload   = 0u;
        int    fits      = 0;

        if (dir == 0u) {
            ds_ptr min_p = blk_start + EXPHEAP_MBLK_SIZE;
            payload      = align_up_u32(min_p, align);
            if (payload >= min_p && payload <= blk_end && size <= (blk_end - payload)) {
                fits = 1;
            }
        } else {
            if (bsize >= size) {
                ds_ptr max_p = blk_end - size;
                payload      = align_down_u32(max_p, align);
                if (payload >= blk_start + EXPHEAP_MBLK_SIZE) {
                    fits = 1;
                }
            }
        }

        if (fits) {
            if (!best_fit) {
                chosen_blk     = cur;
                chosen_payload = payload;
                break;
            }
            if (bsize < chosen_bsize) {
                chosen_bsize   = bsize;
                chosen_blk     = cur;
                chosen_payload = payload;
            }
        }

        cur = (dir == 0u) ? DS_FIELD_R(ds_ptr, cur, MBLK_NEXT)
                          : DS_FIELD_R(ds_ptr, cur, MBLK_PREV);
    }

    if (chosen_blk == 0u) {
        return 0u;
    }

    ds_ptr blk_start  = chosen_blk;
    ds_ptr blk_end    = chosen_blk + EXPHEAP_MBLK_SIZE + DS_FIELD_R(u32, chosen_blk, MBLK_SIZE);
    ds_ptr hdr        = chosen_payload - EXPHEAP_MBLK_SIZE;
    ds_ptr tail_start = chosen_payload + size;

    mblk_list_remove(free_list, chosen_blk);

    u32 align_pad = 0u;
    if (hdr > blk_start) {
        u32 front_gap = hdr - blk_start;
        if (front_gap >= EXPHEAP_MIN_FREE) {
            recycle_region(heap, blk_start, hdr);
        } else {
            align_pad = front_gap;
        }
    }

    u32 used_size = size;
    if (blk_end > tail_start) {
        u32 back_gap = blk_end - tail_start;
        if (back_gap >= EXPHEAP_MIN_FREE) {
            recycle_region(heap, tail_start, blk_end);
        } else {
            used_size = blk_end - chosen_payload;
        }
    }

    u16 group_id = (u16)(DS_FIELD_R(u16, heap, EXPHEAP_OFF_GROUPID) & 0xFFu);
    u16 attr     = (u16)(((dir & 1u) << 15) | ((align_pad & 0x7Fu) << 8) | group_id);
    init_mblock(hdr, EXPHEAP_SIG_USED, attr, used_size);
    mblk_list_insert(used_list, hdr, DS_FIELD_R(ds_ptr, used_list, 4u));

    if ((DS_FIELD_R(u32, heap, EXPHEAP_OFF_ATTR) & 1u) != 0u) {
        memset(DS_PTR(u8, chosen_payload), 0, (size_t)used_size);
    }

    heap_verify("alloc_post", heap, chosen_payload);
    if (*DS_PTR(u32, 0x027FFC3Cu) != 0u) {
        ds_os_advance_clock(1200u);
    }
    return chosen_payload;
}

void NNS_FndFreeToExpHeap(s32 heap_s, s32 mem_s) {
    if (heap_s == 0 || mem_s == 0) {
        return;
    }
    ds_ptr heap    = (ds_ptr)heap_s;
    ds_ptr mem     = (ds_ptr)mem_s;
    heap_verify("free_pre", heap, mem);
    ds_ptr blk     = mem - EXPHEAP_MBLK_SIZE;
    u16    attr    = DS_FIELD_R(u16, blk, MBLK_ATTR);
    u32    bsize   = DS_FIELD_R(u32, blk, MBLK_SIZE);
    u32    pad     = (u32)((attr >> 8) & 0x7Fu);
    ds_ptr r_start = blk - pad;
    ds_ptr r_end   = mem + bsize;

    mblk_list_remove(heap + EXPHEAP_OFF_USEDLIST, blk);
    recycle_region(heap, r_start, r_end);
    heap_verify("free_post", heap, mem);
}

s32 NNS_FndResizeForMBlockExpHeap(ds_ptr heap, ds_ptr mem, u32 new_size) {
    if (heap == 0u || mem == 0u) {
        return 0;
    }
    heap_verify("resize_pre", heap, mem);
    new_size = (new_size + 3u) & ~3u;

    ds_ptr blk      = mem - EXPHEAP_MBLK_SIZE;
    u32    old_size = DS_FIELD_R(u32, blk, MBLK_SIZE);

    if (new_size == old_size) {
        return (s32)old_size;
    }

    if (new_size < old_size) {
        if (recycle_region(heap, mem + new_size, mem + old_size)) {
            DS_FIELD_W(u32, blk, MBLK_SIZE, new_size);
        }
        heap_verify("resize_post", heap, mem);
        return (s32)DS_FIELD_R(u32, blk, MBLK_SIZE);
    }

    /* Grow into an immediately adjacent free block if one exists and fits. */
    ds_ptr free_list = heap + EXPHEAP_OFF_FREELIST;
    ds_ptr adj_start = mem + old_size;
    ds_ptr cur       = DS_FIELD_R(ds_ptr, free_list, 0u);
    while (cur != 0u && cur < adj_start) {
        cur = DS_FIELD_R(ds_ptr, cur, MBLK_NEXT);
    }
    if (cur != adj_start) {
        return 0;
    }

    ds_ptr free_end = cur + EXPHEAP_MBLK_SIZE + DS_FIELD_R(u32, cur, MBLK_SIZE);
    ds_ptr need_end = mem + new_size;
    if (free_end < need_end) {
        return 0;
    }

    mblk_list_remove(free_list, cur);
    u32 rem = free_end - need_end;
    if (rem >= EXPHEAP_MIN_FREE) {
        recycle_region(heap, need_end, free_end);
        DS_FIELD_W(u32, blk, MBLK_SIZE, new_size);
    } else {
        DS_FIELD_W(u32, blk, MBLK_SIZE, free_end - mem);
    }

    u32 grown_size = DS_FIELD_R(u32, blk, MBLK_SIZE);
    if ((DS_FIELD_R(u32, heap, EXPHEAP_OFF_ATTR) & 1u) != 0u && grown_size > old_size) {
        memset(DS_PTR(u8, mem + old_size), 0, (size_t)(grown_size - old_size));
    }
    heap_verify("resize_post", heap, mem);
    return (s32)grown_size;
}

u16 NNS_FndSetAllocModeForExpHeap(ds_ptr heap, u32 mode) {
    u16 feature = DS_FIELD_R(u16, heap, EXPHEAP_OFF_FEATURE);
    u16 old     = (u16)(feature & 1u);
    feature     = (u16)((feature & (u16)~1u) | (u16)(mode & 1u));
    DS_FIELD_W(u16, heap, EXPHEAP_OFF_FEATURE, feature);
    return old;
}

u16 func_020c292c(ds_ptr heap, u16 group_id) {
    u16 old = DS_FIELD_R(u16, heap, EXPHEAP_OFF_GROUPID);
    DS_FIELD_W(u16, heap, EXPHEAP_OFF_GROUPID, (u16)(group_id & 0xFFu));
    return old;
}

ds_ptr ds_expheap_allocator_alloc(ds_ptr allocator, u32 size) {
    ds_ptr heap  = DS_FIELD_R(ds_ptr, allocator, 4u);
    s32    align = DS_FIELD_R(s32, allocator, 8u);
    return NNS_FndAllocFromExpHeapEx(heap, size, align);
}

void ds_expheap_allocator_free(ds_ptr allocator, ds_ptr mem) {
    s32 heap = DS_FIELD_R(s32, allocator, 4u);
    NNS_FndFreeToExpHeap(heap, (s32)mem);
}

void func_020c2b6c(ds_ptr allocator, s32 heap, s32 align) {
    ds_ptr vtbl_va = DS_ADDR(data_020f87b0);
    if (*DS_PTR(const u32, vtbl_va) == 0u) {
        DS_FIELD_W(ds_ptr, vtbl_va, 0u, 0x020C2AA0u);
        DS_FIELD_W(ds_ptr, vtbl_va, 4u, 0x020C2AB4u);
    }
    DS_FIELD_W(ds_ptr, allocator, 0x00u, vtbl_va);
    DS_FIELD_W(s32, allocator, 0x04u, heap);
    DS_FIELD_W(s32, allocator, 0x08u, align);
    DS_FIELD_W(s32, allocator, 0x0Cu, 0);
}
