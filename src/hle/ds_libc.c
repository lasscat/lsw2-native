/*
 * lsw2-native: Pure C11 MSL/libc, ARM Soft-Math, C++ Array/Dtor & Core SDK Runtime Helpers (M4.1).
 *
 * All memory-operating functions take 32-bit NDS virtual addresses (ds_ptr) and
 * translate through DS_PTR / DS_FIELD_*.
 */
#include "ds_compat.h"
#include "ds_crash.h"
#include "ds_fn_table.h"
#include "game_protos.h"

#include <inttypes.h>
#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* --------------------------------------------------------------------------
 * 8 MSL / libc Colliding Helpers (ds_*)
 * -------------------------------------------------------------------------- */

void ds_abort(void) {
    const char msg[] = "[lsw2-native] ds_abort() called";
    fprintf(stderr, "%s\n", msg);
    ds_runtime_record_fatal(msg);
    abort();
}

ds_ptr ds_memcpy(ds_ptr dst, ds_ptr src, u32 n) {
    if (n > 0u) {
        memcpy(DS_PTR(u8, dst), DS_PTR(const u8, src), (size_t)n);
    }
    return dst;
}

ds_ptr ds_memset(ds_ptr dst, s32 c, u32 n) {
    if (n > 0u) {
        memset(DS_PTR(u8, dst), c, (size_t)n);
    }
    return dst;
}

s32 ds_memcmp(ds_ptr a, ds_ptr b, u32 n) {
    if (n == 0u) {
        return 0;
    }
    return (s32)memcmp(DS_PTR(const u8, a), DS_PTR(const u8, b), (size_t)n);
}

ds_ptr ds_strcpy(ds_ptr dst, ds_ptr src) {
    char       *d = DS_PTR(char, dst);
    const char *s = DS_PTR(const char, src);
    strcpy(d, s);
    return dst;
}

ds_ptr ds_strcat(ds_ptr dst, ds_ptr src) {
    char       *d = DS_PTR(char, dst);
    const char *s = DS_PTR(const char, src);
    strcat(d, s);
    return dst;
}

ds_ptr ds_strchr(ds_ptr s, s32 c) {
    const u8 *p      = DS_PTR(const u8, s);
    u8        target = (u8)c;
    for (u32 i = 0u;; i++) {
        if (p[i] == target) {
            return s + i;
        }
        if (p[i] == 0u) {
            return 0u;
        }
    }
}

/*
 * Format walker translating 32-bit NDS variadic arguments (notably `ds_ptr` for
 * `%s` / `%p` and 32-bit `%ld` / `%lu`) before calling host `snprintf`.
 */
static s32 ds_vformat(char *out, size_t cap, ds_ptr fmt, va_list ap) {
    const char *f   = DS_PTR(const char, fmt);
    size_t      pos = 0u;

    if (cap == 0u) {
        return 0;
    }

    while (*f != '\0') {
        if (*f != '%') {
            if (pos + 1u < cap) {
                out[pos++] = *f;
            } else {
                pos++;
            }
            f++;
            continue;
        }
        const char *spec_start = f++;
        if (*f == '%') {
            if (pos + 1u < cap) {
                out[pos] = '%';
            }
            pos++;
            f++;
            continue;
        }

        /* Flags */
        char   flags[16];
        size_t flen = 0u;
        while (*f == '-' || *f == '+' || *f == ' ' || *f == '#' || *f == '0') {
            if (flen + 1u < sizeof(flags)) {
                flags[flen++] = *f;
            }
            f++;
        }
        flags[flen] = '\0';

        /* Width */
        int has_width = 0;
        int width     = 0;
        if (*f == '*') {
            has_width = 1;
            width     = va_arg(ap, int);
            f++;
        } else if (*f >= '0' && *f <= '9') {
            has_width = 1;
            while (*f >= '0' && *f <= '9') {
                width = width * 10 + (*f - '0');
                f++;
            }
        }

        /* Precision */
        int has_prec = 0;
        int prec     = 0;
        if (*f == '.') {
            has_prec = 1;
            f++;
            if (*f == '*') {
                prec = va_arg(ap, int);
                f++;
            } else {
                while (*f >= '0' && *f <= '9') {
                    prec = prec * 10 + (*f - '0');
                    f++;
                }
            }
        }

        /* Length modifier (0=none, 1=hh, 2=h, 3=l, 4=ll) */
        int len_mod = 0;
        if (*f == 'h') {
            f++;
            if (*f == 'h') {
                len_mod = 1;
                f++;
            } else {
                len_mod = 2;
            }
        } else if (*f == 'l') {
            f++;
            if (*f == 'l') {
                len_mod = 4;
                f++;
            } else {
                len_mod = 3;
            }
        } else if (*f == 'z' || *f == 'j' || *f == 't') {
            f++;
        }

        char conv = *f;
        if (conv == '\0') {
            while (spec_start < f) {
                if (pos + 1u < cap) {
                    out[pos] = *spec_start;
                }
                pos++;
                spec_start++;
            }
            break;
        }
        f++;

        /* Build sanitized single-specifier format string. */
        char   subfmt[64];
        size_t sidx    = 0u;
        subfmt[sidx++] = '%';
        for (size_t i = 0u; i < flen && sidx + 2u < sizeof(subfmt); i++) {
            subfmt[sidx++] = flags[i];
        }
        if (has_width) {
            sidx += (size_t)snprintf(subfmt + sidx, sizeof(subfmt) - sidx, "%d", width);
        }
        if (has_prec) {
            sidx += (size_t)snprintf(subfmt + sidx, sizeof(subfmt) - sidx, ".%d", prec);
        }

        char piece[1024];
        int  written = 0;

        switch (conv) {
        case 's': {
            ds_ptr      str_va = va_arg(ap, ds_ptr);
            const char *str    = (str_va != 0u) ? DS_PTR(const char, str_va) : "(null)";
            subfmt[sidx++]     = 's';
            subfmt[sidx]       = '\0';
            if (!has_width && !has_prec && flen == 0u) {
                size_t slen  = strlen(str);
                size_t avail = (pos + 1u < cap) ? (cap - 1u - pos) : 0u;
                size_t cpy   = (slen < avail) ? slen : avail;
                if (cpy > 0u) {
                    memcpy(out + pos, str, cpy);
                }
                pos += slen;
                continue;
            }
            written = snprintf(piece, sizeof(piece), subfmt, str);
            break;
        }
        case 'p': {
            u32 p_va       = va_arg(ap, u32);
            subfmt[sidx++] = 'p';
            subfmt[sidx]   = '\0';
            written        = snprintf(piece, sizeof(piece), subfmt, (void *)(uintptr_t)p_va);
            break;
        }
        case 'd':
        case 'i': {
            if (len_mod == 4) {
                s64 v = va_arg(ap, s64);
                sidx += (size_t)snprintf(subfmt + sidx, sizeof(subfmt) - sidx, "%s", PRId64);
                written = snprintf(piece, sizeof(piece), subfmt, v);
            } else {
                s32 v          = (s32)va_arg(ap, int);
                subfmt[sidx++] = conv;
                subfmt[sidx]   = '\0';
                written        = snprintf(piece, sizeof(piece), subfmt, (int)v);
            }
            break;
        }
        case 'u':
        case 'o':
        case 'x':
        case 'X': {
            if (len_mod == 4) {
                u64         v   = va_arg(ap, u64);
                const char *pri = (conv == 'u') ? PRIu64
                                : (conv == 'o') ? PRIo64
                                : (conv == 'x') ? PRIx64
                                                : PRIX64;
                sidx += (size_t)snprintf(subfmt + sidx, sizeof(subfmt) - sidx, "%s", pri);
                written = snprintf(piece, sizeof(piece), subfmt, v);
            } else {
                u32 v          = va_arg(ap, unsigned int);
                subfmt[sidx++] = conv;
                subfmt[sidx]   = '\0';
                written        = snprintf(piece, sizeof(piece), subfmt, (unsigned int)v);
            }
            break;
        }
        case 'c': {
            int v          = va_arg(ap, int);
            subfmt[sidx++] = 'c';
            subfmt[sidx]   = '\0';
            written        = snprintf(piece, sizeof(piece), subfmt, v);
            break;
        }
        case 'f':
        case 'F':
        case 'e':
        case 'E':
        case 'g':
        case 'G':
        case 'a':
        case 'A': {
            double v       = va_arg(ap, double);
            subfmt[sidx++] = conv;
            subfmt[sidx]   = '\0';
            written        = snprintf(piece, sizeof(piece), subfmt, v);
            break;
        }
        case 'n': {
            ds_ptr p_va = va_arg(ap, ds_ptr);
            if (p_va != 0u) {
                *DS_PTR(s32, p_va) = (s32)pos;
            }
            continue;
        }
        default: {
            while (spec_start < f) {
                if (pos + 1u < cap) {
                    out[pos] = *spec_start;
                }
                pos++;
                spec_start++;
            }
            continue;
        }
        }

        if (written > 0) {
            size_t piece_len = ((size_t)written < sizeof(piece)) ? (size_t)written : (sizeof(piece) - 1u);
            size_t avail     = (pos + 1u < cap) ? (cap - 1u - pos) : 0u;
            size_t cpy       = (piece_len < avail) ? piece_len : avail;
            if (cpy > 0u) {
                memcpy(out + pos, piece, cpy);
            }
            pos += piece_len;
        }
    }

    size_t term = (pos + 1u < cap) ? pos : (cap - 1u);
    out[term]   = '\0';
    return (s32)pos;
}

s32 ds_sprintf(ds_ptr dst, ds_ptr fmt, ...) {
    char   *out = DS_PTR(char, dst);
    va_list ap;
    va_start(ap, fmt);
    s32 ret = ds_vformat(out, 65536u, fmt, ap);
    va_end(ap);
    return ret;
}

/* --------------------------------------------------------------------------
 * 4 ARM Soft-Math / Division Helpers
 * -------------------------------------------------------------------------- */

s32 _dflt(s32 x) {
    f64 d = (f64)x;
    u64 bits;
    memcpy(&bits, &d, sizeof(bits));
    return (s32)(u32)bits;
}

s32 _dmul(f64 a, f64 b) {
    f64 p = a * b;
    u64 bits;
    memcpy(&bits, &p, sizeof(bits));
    return (s32)(u32)bits;
}

u64 _ll_udiv(u64 num, u64 den) {
    if (den == 0ull) {
        return num;
    }
    return num / den;
}

s32 _s32_div_f(s32 num, s32 den) {
    if (den == 0) {
        return num;
    }
    if (num == INT32_MIN && den == -1) {
        return INT32_MIN;
    }
    return num / den;
}

/* --------------------------------------------------------------------------
 * 5 C++ Array & Global Destructor Chain Runtime Helpers (0x020e4600..020e48dc)
 * -------------------------------------------------------------------------- */

void __register_global_object(s32 obj, s32 dtor, ds_ptr node) {
    ds_ptr head = DS_GLOBAL(ds_ptr, __global_destructor_chain);
    DS_FIELD_W(ds_ptr, node, 0u, head);
    DS_FIELD_W(ds_ptr, node, 4u, (ds_ptr)dtor);
    DS_FIELD_W(ds_ptr, node, 8u, (ds_ptr)obj);
    DS_GLOBAL(ds_ptr, __global_destructor_chain) = node;
}

ds_ptr func_020e4600(ds_ptr ptr, u32 count, u32 elem_size, u32 cookie_size, ds_ptr ctor_va, ds_ptr dtor_va) {
    DS_UNUSED(dtor_va);
    ds_ptr base = ptr + cookie_size;
    if (cookie_size != 0u) {
        DS_FIELD_W(u32, base, (u32)-4, count);
        if (cookie_size >= 8u) {
            DS_FIELD_W(u32, base, (u32)-8, elem_size);
        }
    }
    if (ctor_va != 0u) {
        for (u32 i = 0u; i < count; i++) {
            DS_ICALL(ctor_va, void (*)(ds_ptr), base + i * elem_size);
        }
    }
    return base;
}

void func_020e46bc(ds_ptr ptr, u32 count, u32 elem_size, ds_ptr ctor_va, ds_ptr dtor_va) {
    DS_UNUSED(dtor_va);
    if (ctor_va != 0u) {
        for (u32 i = 0u; i < count; i++) {
            DS_ICALL(ctor_va, void (*)(ds_ptr), ptr + i * elem_size);
        }
    }
}

void func_020e476c(s32 ptr, s32 count, s32 elem_size, s32 dtor_va) {
    if (dtor_va == 0 || count == 0) {
        return;
    }
    ds_ptr cur = (ds_ptr)ptr + (u32)count * (u32)elem_size;
    for (u32 i = (u32)count; i > 0u; i--) {
        cur -= (u32)elem_size;
        DS_ICALL((ds_ptr)dtor_va, void (*)(ds_ptr), cur);
    }
}

void func_020e47fc(s32 ptr, s32 count, s32 elem_size, s32 dtor_va) {
    func_020e476c(ptr, count, elem_size, dtor_va);
}

/* --------------------------------------------------------------------------
 * 3 Tiny SDK Helpers Needed by Ctor Closure / Boot SDK Init
 * -------------------------------------------------------------------------- */

s32 func_020c293c(ds_ptr arg0) {
    return DS_FIELD_R(s32, arg0, -0xC);
}

u8 func_020c2944(ds_ptr arg0) {
    return (u8)DS_FIELD_R(u16, arg0, -0xE);
}

void func_020c96f8(void) {
}

/* --------------------------------------------------------------------------
 * 5 Additional MSL/CRT & Generic Sort Helpers (M4.3a)
 * -------------------------------------------------------------------------- */

s32 func_020de318(s32 x) {
    return (x < 0) ? (s32)(0u - (u32)x) : x;
}

ds_ptr func_020de878(ds_ptr dst, ds_ptr src, u32 n) {
    if (n > 0u) {
        memmove(DS_PTR(u8, dst), DS_PTR(const u8, src), (size_t)n);
    }
    return dst;
}

s32 func_020e0db0(ds_ptr s) {
    return (s32)strlen(DS_PTR(const char, s));
}

s32 func_020e0ad4(ds_ptr fmt, ...) {
    char    buf[1024];
    va_list ap;
    va_start(ap, fmt);
    s32 ret = ds_vformat(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    fputs(buf, stderr);
    return ret;
}

static void swap_ds_elems(ds_ptr a_va, ds_ptr b_va, u32 elem_size) {
    if (a_va == b_va) {
        return;
    }
    u8 *a = DS_PTR(u8, a_va);
    u8 *b = DS_PTR(u8, b_va);
    u8  tmp[64];
    u32 off = 0u;
    while (off < elem_size) {
        u32 chunk = elem_size - off;
        if (chunk > (u32)sizeof(tmp)) {
            chunk = (u32)sizeof(tmp);
        }
        memcpy(tmp, a + off, (size_t)chunk);
        memcpy(a + off, b + off, (size_t)chunk);
        memcpy(b + off, tmp, (size_t)chunk);
        off += chunk;
    }
}

void func_020dde64(ds_ptr base, u32 count, u32 elem_size, ds_ptr cmp_fn, ds_ptr work_buf) {
    if ((s32)count <= 1 || elem_size == 0u || cmp_fn == 0u) {
        return;
    }

    ds_ptr  local_stk[128];
    ds_ptr *stk_base = (work_buf != 0u) ? DS_PTR(ds_ptr, work_buf) : local_stk;
    ds_ptr *sp       = stk_base;

    *sp++ = base;
    *sp++ = base + (count - 1u) * elem_size;

    u32 shift = 32u - (u32)__builtin_clz(elem_size);

    while (sp > stk_base) {
        ds_ptr hi = *--sp;
        ds_ptr lo = *--sp;

        if (hi - lo == elem_size) {
            if (DS_ICALL(cmp_fn, s32 (*)(ds_ptr, ds_ptr), lo, hi) > 0) {
                swap_ds_elems(lo, hi, elem_size);
            }
            continue;
        }

        ds_ptr mid = lo + (((hi - lo) >> shift) * elem_size);
        swap_ds_elems(mid, lo, elem_size);

        ds_ptr i = lo + elem_size;
        ds_ptr j = hi;
        for (;;) {
            while (i < hi && DS_ICALL(cmp_fn, s32 (*)(ds_ptr, ds_ptr), i, lo) < 0) {
                i += elem_size;
            }
            while (DS_ICALL(cmp_fn, s32 (*)(ds_ptr, ds_ptr), j, lo) > 0) {
                j -= elem_size;
            }
            if (i >= j) {
                break;
            }
            swap_ds_elems(i, j, elem_size);
            i += elem_size;
            j -= elem_size;
            if (i > j) {
                break;
            }
        }
        swap_ds_elems(lo, j, elem_size);

        if ((j - lo) > (hi - j)) {
            if (j > lo + elem_size) {
                *sp++ = lo;
                *sp++ = j - elem_size;
            }
            if (j + elem_size < hi) {
                *sp++ = j + elem_size;
                *sp++ = hi;
            }
        } else {
            if (j + elem_size < hi) {
                *sp++ = j + elem_size;
                *sp++ = hi;
            }
            if (j > lo + elem_size) {
                *sp++ = lo;
                *sp++ = j - elem_size;
            }
        }
    }
}

extern ds_ptr ds_expheap_allocator_alloc(ds_ptr allocator, u32 size);
extern void   ds_expheap_allocator_free(ds_ptr allocator, ds_ptr mem);

extern s32  ds_gfd_default_err_alloc_tex(s32 sz, s32 is4x4, s32 opt);
extern s32  ds_gfd_default_err_free_tex(s32 key);
extern s32  ds_gfd_default_err_alloc_pltt(s32 sz, s32 is4pltt, s32 opt);
extern s32  ds_gfd_default_err_free_pltt(s32 key);
extern s32  ds_gfd_alloc_lnk_tex_vram(s32 sz, s32 is4x4, s32 opt);
extern s32  ds_gfd_free_lnk_tex_vram(s32 key);
extern s32  ds_gfd_alloc_lnk_pltt_vram(s32 sz, s32 is4pltt, s32 opt);
extern s32  ds_gfd_free_lnk_pltt_vram(s32 key);
extern s32  ds_g3d_blend_mat_default(ds_ptr p_res, ds_ptr p_anm_obj, u32 mat_id);
extern s32  ds_g3d_blend_vis_default(ds_ptr p_res, ds_ptr p_anm_obj, u32 node_id);
extern void ds_g3d_anm_init_bma(ds_ptr anm_obj, ds_ptr res_anm, ds_ptr res_mdl);
extern void ds_g3d_anm_calc_bma(ds_ptr result, ds_ptr anm_obj, u8 data_idx);
extern void ds_g3d_anm_init_btp(ds_ptr anm_obj, ds_ptr res_anm, ds_ptr res_mdl);
extern void ds_g3d_anm_calc_btp(ds_ptr result, ds_ptr anm_obj, u8 data_idx);
extern void ds_g3d_anm_init_bta(ds_ptr anm_obj, ds_ptr res_anm, ds_ptr res_mdl);
extern void ds_g3d_anm_calc_bta(ds_ptr result, ds_ptr anim, u8 index);
extern void ds_g3d_anm_init_bva(ds_ptr anm_obj, ds_ptr res_anm, ds_ptr res_mdl);
extern void ds_g3d_anm_calc_bva(ds_ptr result, ds_ptr anm_obj, u8 data_idx);
extern void ds_g3d_anm_init_bca(ds_ptr anm_obj, ds_ptr res_anm, ds_ptr res_mdl);

/* --------------------------------------------------------------------------
 * Runtime Dispatch Table Registration
 * -------------------------------------------------------------------------- */

void ds_fn_table_register_runtime(void) {
    ds_register_fn(DS_ADDR(abort), (void *)ds_abort);
    ds_register_fn(DS_ADDR(memcmp), (void *)ds_memcmp);
    ds_register_fn(DS_ADDR(memcpy), (void *)ds_memcpy);
    ds_register_fn(DS_ADDR(memset), (void *)ds_memset);
    ds_register_fn(DS_ADDR(sprintf), (void *)ds_sprintf);
    ds_register_fn(DS_ADDR(strcat), (void *)ds_strcat);
    ds_register_fn(DS_ADDR(strchr), (void *)ds_strchr);
    ds_register_fn(DS_ADDR(strcpy), (void *)ds_strcpy);
    ds_register_fn(DS_ADDR(func_020dde64), (void *)func_020dde64);
    ds_register_fn(DS_ADDR(func_020de318), (void *)func_020de318);
    ds_register_fn(DS_ADDR(func_020de878), (void *)func_020de878);
    ds_register_fn(DS_ADDR(func_020e0ad4), (void *)func_020e0ad4);
    ds_register_fn(DS_ADDR(func_020e0db0), (void *)func_020e0db0);

    ds_register_fn(DS_ADDR(_dflt), (void *)_dflt);
    ds_register_fn(DS_ADDR(_dmul), (void *)_dmul);
    ds_register_fn(DS_ADDR(_ll_udiv), (void *)_ll_udiv);
    ds_register_fn(DS_ADDR(_s32_div_f), (void *)_s32_div_f);

    ds_register_fn(DS_ADDR(__register_global_object), (void *)__register_global_object);
    ds_register_fn(DS_ADDR(func_020e4600), (void *)func_020e4600);
    ds_register_fn(DS_ADDR(func_020e46bc), (void *)func_020e46bc);
    ds_register_fn(DS_ADDR(func_020e476c), (void *)func_020e476c);
    ds_register_fn(DS_ADDR(func_020e47fc), (void *)func_020e47fc);

    ds_register_fn(DS_ADDR(func_020c293c), (void *)func_020c293c);
    ds_register_fn(DS_ADDR(func_020c2944), (void *)func_020c2944);
    ds_register_fn(DS_ADDR(func_020c96f8), (void *)func_020c96f8);

    /* Core OS, IRQ, Tick, Alarm, CP, Cache, RTC, PM (M4.3a) */
    ds_register_fn(DS_ADDR(OS_DisableInterrupts), (void *)OS_DisableInterrupts);
    ds_register_fn(DS_ADDR(OS_EnableInterrupts), (void *)OS_EnableInterrupts);
    ds_register_fn(DS_ADDR(OS_RestoreInterrupts), (void *)OS_RestoreInterrupts);
    ds_register_fn(DS_ADDR(OS_EnableIrqMask), (void *)OS_EnableIrqMask);
    ds_register_fn(DS_ADDR(OS_DisableIrqMask), (void *)OS_DisableIrqMask);
    ds_register_fn(DS_ADDR(OS_SetIrqFunction), (void *)OS_SetIrqFunction);
    ds_register_fn(DS_ADDR(OS_Init), (void *)OS_Init);
    ds_register_fn(DS_ADDR(OS_InitTick), (void *)OS_InitTick);
    ds_register_fn(DS_ADDR(OS_GetTick), (void *)OS_GetTick);
    ds_register_fn(DS_ADDR(OS_InitAlarm), (void *)OS_InitAlarm);
    ds_register_fn(DS_ADDR(OS_SpinWait), (void *)OS_SpinWait);
    ds_register_fn(DS_ADDR(OS_Halt), (void *)OS_Halt);
    ds_register_fn(DS_ADDR(OS_Terminate), (void *)OS_Terminate);
    ds_register_fn(DS_ADDR(OS_GetOwnerInfo), (void *)OS_GetOwnerInfo);
    ds_register_fn(DS_ADDR(OS_SaveContext), (void *)OS_SaveContext);
    ds_register_fn(DS_ADDR(OS_LoadContext), (void *)OS_LoadContext);
    ds_register_fn(DS_ADDR(CP_SaveContext), (void *)CP_SaveContext);
    ds_register_fn(DS_ADDR(CPi_RestoreContext), (void *)CPi_RestoreContext);
    ds_register_fn(DS_ADDR(DC_InvalidateRange), (void *)DC_InvalidateRange);
    ds_register_fn(DS_ADDR(DC_StoreRange), (void *)DC_StoreRange);
    ds_register_fn(DS_ADDR(DC_FlushRange), (void *)DC_FlushRange);
    ds_register_fn(DS_ADDR(RTC_Init), (void *)RTC_Init);
    ds_register_fn(DS_ADDR(RTC_GetTime), (void *)RTC_GetTime);
    ds_register_fn(DS_ADDR(RTC_GetDateTime), (void *)RTC_GetDateTime);
    ds_register_fn(DS_ADDR(RTC_GetDateTimeAsync), (void *)RTC_GetDateTimeAsync);
    ds_register_fn(DS_ADDR(PM_ForceToPowerOff), (void *)PM_ForceToPowerOff);
    ds_register_fn(DS_ADDR(func_020cdf48), (void *)func_020cdf48);
    ds_register_fn(DS_ADDR(func_020cdf5c), (void *)func_020cdf5c);
    ds_register_fn(DS_ADDR(func_020ce878), (void *)func_020ce878);
    ds_register_fn(DS_ADDR(func_020d403c), (void *)func_020d403c);
    ds_register_fn(DS_ADDR(func_020d4480), (void *)func_020d4480);

    /* MI / DMA / Huffman (M4.1 + M4.3a) */
    ds_register_fn(DS_ADDR(MIi_CpuSend32), (void *)MIi_CpuSend32);
    ds_register_fn(DS_ADDR(func_020cf27c), (void *)func_020cf27c);
    ds_register_fn(DS_ADDR(MI_CpuCopy8), (void *)MI_CpuCopy8);
    ds_register_fn(DS_ADDR(MIi_CpuClearFast), (void *)MIi_CpuClearFast);
    ds_register_fn(DS_ADDR(MIi_CpuClear16), (void *)MIi_CpuClear16);
    ds_register_fn(DS_ADDR(MIi_CpuClear32), (void *)MIi_CpuClear32);
    ds_register_fn(DS_ADDR(MIi_CpuCopy32), (void *)MIi_CpuCopy32);
    ds_register_fn(DS_ADDR(MI_Copy36B), (void *)MI_Copy36B);
    ds_register_fn(DS_ADDR(MI_Copy64B), (void *)MI_Copy64B);
    ds_register_fn(DS_ADDR(MI_DmaCopy16), (void *)MI_DmaCopy16);
    ds_register_fn(DS_ADDR(MI_DmaCopy32), (void *)MI_DmaCopy32);
    ds_register_fn(DS_ADDR(MI_DmaFill16), (void *)MI_DmaFill16);
    ds_register_fn(DS_ADDR(MI_DmaFill16Async), (void *)MI_DmaFill16Async);
    ds_register_fn(DS_ADDR(MI_HBlankDmaCopy16), (void *)MI_HBlankDmaCopy16);
    ds_register_fn(DS_ADDR(MI_StopDma), (void *)MI_StopDma);
    ds_register_fn(DS_ADDR(func_020cf518), (void *)func_020cf518);
    ds_register_fn(DS_ADDR(func_020cf528), (void *)func_020cf528);
    ds_register_fn(DS_ADDR(func_020cf544), (void *)func_020cf544);
    ds_register_fn(DS_ADDR(func_020cf708), (void *)func_020cf708);

    /* FX / VEC / MTX (M4.1 + M4.3a) */
    ds_register_fn(DS_ADDR(FX_Div), (void *)FX_Div);
    ds_register_fn(DS_ADDR(FX_DivAsync), (void *)FX_DivAsync);
    ds_register_fn(DS_ADDR(FX_Sqrt), (void *)FX_Sqrt);
    ds_register_fn(DS_ADDR(FX_AtanIdx), (void *)FX_AtanIdx);
    ds_register_fn(DS_ADDR(func_020c930c), (void *)func_020c930c);
    ds_register_fn(DS_ADDR(func_020c93c8), (void *)func_020c93c8);
    ds_register_fn(DS_ADDR(VEC_CrossProduct), (void *)VEC_CrossProduct);
    ds_register_fn(DS_ADDR(VEC_Normalize), (void *)VEC_Normalize);
    ds_register_fn(DS_ADDR(VEC_Mag), (void *)VEC_Mag);
    ds_register_fn(DS_ADDR(MTX_Identity33_), (void *)MTX_Identity33_);
    ds_register_fn(DS_ADDR(MTX_Identity44_), (void *)MTX_Identity44_);
    ds_register_fn(DS_ADDR(MTX_Copy43To44_), (void *)MTX_Copy43To44_);
    ds_register_fn(DS_ADDR(MTX_Copy44To43_), (void *)MTX_Copy44To43_);
    ds_register_fn(DS_ADDR(MTX_ScaleApply33), (void *)MTX_ScaleApply33);
    ds_register_fn(DS_ADDR(MTX_ScaleApply43), (void *)MTX_ScaleApply43);
    ds_register_fn(DS_ADDR(MTX_Concat43), (void *)MTX_Concat43);
    ds_register_fn(DS_ADDR(MTX_Concat44), (void *)MTX_Concat44);
    ds_register_fn(DS_ADDR(func_020c8228), (void *)func_020c8228);
    ds_register_fn(DS_ADDR(func_020c8244), (void *)func_020c8244);
    ds_register_fn(DS_ADDR(func_020c8260), (void *)func_020c8260);
    ds_register_fn(DS_ADDR(func_020c8bd0), (void *)func_020c8bd0);

    /* NitroSystem ExpHeap NNS_Fnd* (M4.3a) */
    ds_register_fn(DS_ADDR(NNS_FndCreateExpHeapEx), (void *)NNS_FndCreateExpHeapEx);
    ds_register_fn(DS_ADDR(NNS_FndAllocFromExpHeapEx), (void *)NNS_FndAllocFromExpHeapEx);
    ds_register_fn(DS_ADDR(NNS_FndFreeToExpHeap), (void *)NNS_FndFreeToExpHeap);
    ds_register_fn(DS_ADDR(NNS_FndResizeForMBlockExpHeap), (void *)NNS_FndResizeForMBlockExpHeap);
    ds_register_fn(DS_ADDR(NNS_FndSetAllocModeForExpHeap), (void *)NNS_FndSetAllocModeForExpHeap);
    ds_register_fn(DS_ADDR(func_020c292c), (void *)func_020c292c);
    ds_register_fn(DS_ADDR(func_020c2b6c), (void *)func_020c2b6c);
    ds_register_fn(0x020C2AA0u, (void *)ds_expheap_allocator_alloc);
    ds_register_fn(0x020C2AB4u, (void *)ds_expheap_allocator_free);

    /* NitroFS & Card/Backup (M4.2) */
    ds_register_fn(DS_ADDR(FS_Init), (void *)FS_Init);
    ds_register_fn(DS_ADDR(FS_OpenFile), (void *)FS_OpenFile);
    ds_register_fn(DS_ADDR(FS_SeekFile), (void *)FS_SeekFile);
    ds_register_fn(DS_ADDR(FS_TryLoadTable), (void *)FS_TryLoadTable);
    ds_register_fn(DS_ADDR(func_020d2898), (void *)func_020d2898);
    ds_register_fn(DS_ADDR(func_020d2bc0), (void *)func_020d2bc0);
    ds_register_fn(DS_ADDR(func_020d2cbc), (void *)func_020d2cbc);

    ds_register_fn(DS_ADDR(CARD_IdentifyBackup), (void *)CARD_IdentifyBackup);
    ds_register_fn(DS_ADDR(CARD_IsAvailable), (void *)CARD_IsAvailable);
    ds_register_fn(DS_ADDR(CARD_LockBackup), (void *)CARD_LockBackup);
    ds_register_fn(DS_ADDR(CARD_UnlockBackup), (void *)CARD_UnlockBackup);
    ds_register_fn(DS_ADDR(CARD_SetPulledOutCallback), (void *)CARD_SetPulledOutCallback);
    ds_register_fn(DS_ADDR(CARDi_ReadRomID), (void *)CARDi_ReadRomID);
    ds_register_fn(DS_ADDR(CARDi_RequestStreamCommand), (void *)CARDi_RequestStreamCommand);
    ds_register_fn(DS_ADDR(MIi_LockCard), (void *)MIi_LockCard);
    ds_register_fn(DS_ADDR(MIi_UnlockCard), (void *)MIi_UnlockCard);
    ds_register_fn(DS_ADDR(func_020ccec8), (void *)func_020ccec8);
    ds_register_fn(DS_ADDR(func_020ccf20), (void *)func_020ccf20);

    /* Graphics GX / GXS / G3 / G3X / G3i / GXx (M4.3b) */
    ds_register_fn(DS_ADDR(GX_SetBankForBG), (void *)GX_SetBankForBG);
    ds_register_fn(DS_ADDR(GX_SetBankForBGExtPltt), (void *)GX_SetBankForBGExtPltt);
    ds_register_fn(DS_ADDR(GX_SetBankForLCDC), (void *)GX_SetBankForLCDC);
    ds_register_fn(DS_ADDR(GX_SetBankForOBJ), (void *)GX_SetBankForOBJ);
    ds_register_fn(DS_ADDR(GX_SetBankForSubBG), (void *)GX_SetBankForSubBG);
    ds_register_fn(DS_ADDR(GX_SetBankForSubBGExtPltt), (void *)GX_SetBankForSubBGExtPltt);
    ds_register_fn(DS_ADDR(GX_SetBankForSubOBJ), (void *)GX_SetBankForSubOBJ);
    ds_register_fn(DS_ADDR(GX_GetBankForBG), (void *)GX_GetBankForBG);
    ds_register_fn(DS_ADDR(GX_GetBankForSubBG), (void *)GX_GetBankForSubBG);
    ds_register_fn(DS_ADDR(GX_GetSizeOfTex), (void *)GX_GetSizeOfTex);
    ds_register_fn(DS_ADDR(GX_GetSizeOfTexPltt), (void *)GX_GetSizeOfTexPltt);
    ds_register_fn(DS_ADDR(GX_SetDefaultDMA), (void *)GX_SetDefaultDMA);
    ds_register_fn(DS_ADDR(GX_BeginLoadBGExtPltt), (void *)GX_BeginLoadBGExtPltt);
    ds_register_fn(DS_ADDR(GX_LoadBGExtPltt), (void *)GX_LoadBGExtPltt);
    ds_register_fn(DS_ADDR(GX_EndLoadBGExtPltt), (void *)GX_EndLoadBGExtPltt);
    ds_register_fn(DS_ADDR(GX_BeginLoadOBJExtPltt), (void *)GX_BeginLoadOBJExtPltt);
    ds_register_fn(DS_ADDR(GX_LoadOBJExtPltt), (void *)GX_LoadOBJExtPltt);
    ds_register_fn(DS_ADDR(GX_EndLoadOBJExtPltt), (void *)GX_EndLoadOBJExtPltt);
    ds_register_fn(DS_ADDR(GXS_BeginLoadBGExtPltt), (void *)GXS_BeginLoadBGExtPltt);
    ds_register_fn(DS_ADDR(GXS_LoadBGExtPltt), (void *)GXS_LoadBGExtPltt);
    ds_register_fn(DS_ADDR(GXS_EndLoadBGExtPltt), (void *)GXS_EndLoadBGExtPltt);
    ds_register_fn(DS_ADDR(GXS_BeginLoadOBJExtPltt), (void *)GXS_BeginLoadOBJExtPltt);
    ds_register_fn(DS_ADDR(GXS_LoadOBJExtPltt), (void *)GXS_LoadOBJExtPltt);
    ds_register_fn(DS_ADDR(GXS_EndLoadOBJExtPltt), (void *)GXS_EndLoadOBJExtPltt);
    ds_register_fn(DS_ADDR(GX_BeginLoadTex), (void *)GX_BeginLoadTex);
    ds_register_fn(DS_ADDR(GX_LoadTex), (void *)GX_LoadTex);
    ds_register_fn(DS_ADDR(GX_EndLoadTex), (void *)GX_EndLoadTex);
    ds_register_fn(DS_ADDR(GX_BeginLoadTexPltt), (void *)GX_BeginLoadTexPltt);
    ds_register_fn(DS_ADDR(GX_LoadTexPltt), (void *)GX_LoadTexPltt);
    ds_register_fn(DS_ADDR(GX_EndLoadTexPltt), (void *)GX_EndLoadTexPltt);
    ds_register_fn(DS_ADDR(GX_DispOff), (void *)GX_DispOff);
    ds_register_fn(DS_ADDR(GX_HBlankIntr), (void *)GX_HBlankIntr);
    ds_register_fn(DS_ADDR(GXx_SetMasterBrightness_), (void *)GXx_SetMasterBrightness_);
    ds_register_fn(DS_ADDR(G3_LoadMtx43), (void *)G3_LoadMtx43);
    ds_register_fn(DS_ADDR(G3_MultMtx43), (void *)G3_MultMtx43);
    ds_register_fn(DS_ADDR(G3_MultMtx33), (void *)G3_MultMtx33);
    ds_register_fn(DS_ADDR(G3_Shininess), (void *)G3_Shininess);
    ds_register_fn(DS_ADDR(G3X_SetClearColor), (void *)G3X_SetClearColor);
    ds_register_fn(DS_ADDR(G3X_SetFog), (void *)G3X_SetFog);
    ds_register_fn(DS_ADDR(G3X_GetClipMtx), (void *)G3X_GetClipMtx);
    ds_register_fn(DS_ADDR(G3X_GetVectorMtx), (void *)G3X_GetVectorMtx);
    ds_register_fn(DS_ADDR(G3X_GetBoxTestResult), (void *)G3X_GetBoxTestResult);
    ds_register_fn(DS_ADDR(G3i_LookAt_), (void *)G3i_LookAt_);
    ds_register_fn(DS_ADDR(G3i_OrthoW_), (void *)G3i_OrthoW_);
    ds_register_fn(DS_ADDR(func_020c96fc), (void *)func_020c96fc);
    ds_register_fn(DS_ADDR(func_020c987c), (void *)func_020c987c);
    ds_register_fn(DS_ADDR(func_020c98ec), (void *)func_020c98ec);
    ds_register_fn(DS_ADDR(func_020ca040), (void *)func_020ca040);
    ds_register_fn(DS_ADDR(func_020ca218), (void *)func_020ca218);
    ds_register_fn(DS_ADDR(func_020ca724), (void *)func_020ca724);
    ds_register_fn(DS_ADDR(func_020ca738), (void *)func_020ca738);
    ds_register_fn(DS_ADDR(func_020ca87c), (void *)func_020ca87c);
    ds_register_fn(DS_ADDR(func_020cb098), (void *)func_020cb098);

    /* NitroSystem GFD / G3D & Joint Animation (M4.3b) */
    ds_register_fn(DS_ADDR(NNS_GfdInitVramTransferManager), (void *)NNS_GfdInitVramTransferManager);
    ds_register_fn(DS_ADDR(NNS_GfdRegisterNewVramTransferTask), (void *)NNS_GfdRegisterNewVramTransferTask);
    ds_register_fn(DS_ADDR(NNS_GfdDoVramTransfer), (void *)NNS_GfdDoVramTransfer);
    ds_register_fn(DS_ADDR(NNS_GfdInitLnkTexVramManager), (void *)NNS_GfdInitLnkTexVramManager);
    ds_register_fn(DS_ADDR(NNS_GfdInitLnkPlttVramManager), (void *)NNS_GfdInitLnkPlttVramManager);
    ds_register_fn(0x020C2B84u, (void *)ds_gfd_default_err_alloc_tex);
    ds_register_fn(0x020C2B8Cu, (void *)ds_gfd_default_err_free_tex);
    ds_register_fn(0x020C2B94u, (void *)ds_gfd_default_err_alloc_pltt);
    ds_register_fn(0x020C2B9Cu, (void *)ds_gfd_default_err_free_pltt);
    ds_register_fn(0x020C3400u, (void *)ds_gfd_alloc_lnk_tex_vram);
    ds_register_fn(0x020C3490u, (void *)ds_gfd_free_lnk_tex_vram);
    ds_register_fn(0x020C3740u, (void *)ds_gfd_alloc_lnk_pltt_vram);
    ds_register_fn(0x020C380Cu, (void *)ds_gfd_free_lnk_pltt_vram);

    ds_register_fn(DS_ADDR(NNS_G3dInit), (void *)NNS_G3dInit);
    ds_register_fn(DS_ADDR(NNS_G3dGeSetBuffer), (void *)NNS_G3dGeSetBuffer);
    ds_register_fn(DS_ADDR(NNS_G3dGeSendDL), (void *)NNS_G3dGeSendDL);
    ds_register_fn(DS_ADDR(NNS_G3dGlbGetInvV), (void *)NNS_G3dGlbGetInvV);
    ds_register_fn(DS_ADDR(NNS_G3dGlbGetWV), (void *)NNS_G3dGlbGetWV);
    ds_register_fn(DS_ADDR(NNS_G3dGlbGetInvWV), (void *)NNS_G3dGlbGetInvWV);
    ds_register_fn(DS_ADDR(NNS_G3dGetCurrentMtx), (void *)NNS_G3dGetCurrentMtx);
    ds_register_fn(DS_ADDR(NNS_G3dGlbMaterialColorDiffAmb), (void *)NNS_G3dGlbMaterialColorDiffAmb);
    ds_register_fn(DS_ADDR(NNS_G3dGlbMaterialColorSpecEmi), (void *)NNS_G3dGlbMaterialColorSpecEmi);
    ds_register_fn(DS_ADDR(NNS_G3dGlbPolygonAttr), (void *)NNS_G3dGlbPolygonAttr);
    ds_register_fn(DS_ADDR(NNS_G3dTexLoad), (void *)NNS_G3dTexLoad);
    ds_register_fn(DS_ADDR(NNS_G3dPlttLoad), (void *)NNS_G3dPlttLoad);
    ds_register_fn(DS_ADDR(NNS_G3dRenderObjInit), (void *)NNS_G3dRenderObjInit);
    ds_register_fn(DS_ADDR(NNS_G3dRenderObjRemoveAnmObj), (void *)NNS_G3dRenderObjRemoveAnmObj);
    ds_register_fn(DS_ADDR(NNS_G3dAllocAnmObj), (void *)NNS_G3dAllocAnmObj);
    ds_register_fn(DS_ADDR(NNS_G3dScrPosToWorldLine), (void *)NNS_G3dScrPosToWorldLine);
    ds_register_fn(DS_ADDR(getMdlRot_), (void *)getMdlRot_);
    ds_register_fn(DS_ADDR(getMdlScale_), (void *)getMdlScale_);
    ds_register_fn(DS_ADDR(getMdlTrans_), (void *)getMdlTrans_);
    ds_register_fn(DS_ADDR(getRotDataEx_), (void *)getRotDataEx_);
    ds_register_fn(DS_ADDR(getScaleDataEx_), (void *)getScaleDataEx_);
    ds_register_fn(DS_ADDR(getScaleData_), (void *)getScaleData_);
    ds_register_fn(DS_ADDR(getTransDataEx_), (void *)getTransDataEx_);
    ds_register_fn(DS_ADDR(func_020c38f0), (void *)func_020c38f0);
    ds_register_fn(DS_ADDR(func_020c3af4), (void *)func_020c3af4);
    ds_register_fn(DS_ADDR(func_020c3c34), (void *)func_020c3c34);
    ds_register_fn(DS_ADDR(func_020c3c48), (void *)func_020c3c48);
    ds_register_fn(DS_ADDR(func_020c3c54), (void *)func_020c3c54);
    ds_register_fn(DS_ADDR(func_020c3c60), (void *)func_020c3c60);
    ds_register_fn(DS_ADDR(func_020c3d2c), (void *)func_020c3d2c);
    ds_register_fn(DS_ADDR(func_020c3d38), (void *)func_020c3d38);
    ds_register_fn(DS_ADDR(func_020c4070), (void *)func_020c4070);
    ds_register_fn(DS_ADDR(func_020c4234), (void *)func_020c4234);
    ds_register_fn(DS_ADDR(func_020c42dc), (void *)func_020c42dc);
    ds_register_fn(DS_ADDR(func_020c4304), (void *)func_020c4304);
    ds_register_fn(DS_ADDR(func_020c5dec), (void *)func_020c5dec);
    ds_register_fn(DS_ADDR(func_020c61d4), (void *)func_020c61d4);
    ds_register_fn(DS_ADDR(func_020c61e0), (void *)func_020c61e0);
    ds_register_fn(DS_ADDR(func_020c6240), (void *)func_020c6240);
    ds_register_fn(DS_ADDR(func_020c62dc), (void *)func_020c62dc);
    ds_register_fn(DS_ADDR(func_020c6458), (void *)func_020c6458);
    ds_register_fn(DS_ADDR(func_020c6578), (void *)func_020c6578);
    ds_register_fn(DS_ADDR(NNS_G3dGetTex), (void *)NNS_G3dGetTex);
    ds_register_fn(DS_ADDR(func_020c65c8), (void *)func_020c65c8);
    ds_register_fn(0x020C47D4u, (void *)ds_g3d_blend_mat_default);
    ds_register_fn(0x020C4824u, (void *)ds_g3d_blend_vis_default);
    ds_register_fn(0x020C66B0u, (void *)ds_g3d_anm_init_bca);
    ds_register_fn(0x020C73B4u, (void *)ds_g3d_anm_init_bma);
    ds_register_fn(DS_ADDR(func_020c744c), (void *)ds_g3d_anm_calc_bma);
    ds_register_fn(0x020C7808u, (void *)ds_g3d_anm_init_bta);
    ds_register_fn(DS_ADDR(NNSi_G3dAnmCalcNsBta), (void *)ds_g3d_anm_calc_bta);
    ds_register_fn(DS_ADDR(func_020c800c), (void *)func_020c800c);
    ds_register_fn(0x020C78E4u, (void *)ds_g3d_anm_init_btp);
    ds_register_fn(DS_ADDR(NNSi_G3dAnmCalcNsBtp), (void *)ds_g3d_anm_calc_btp);
    ds_register_fn(0x020C7B10u, (void *)ds_g3d_anm_init_bva);
    ds_register_fn(DS_ADDR(NNSi_G3dAnmCalcNsBva), (void *)ds_g3d_anm_calc_bva);

    /* Engine Sprite/Object List SDK Helpers (M4.3b) */
    ds_register_fn(DS_ADDR(func_020c099c), (void *)func_020c099c);
    ds_register_fn(DS_ADDR(func_020c0f68), (void *)func_020c0f68);
    ds_register_fn(DS_ADDR(func_020c0f98), (void *)func_020c0f98);
    ds_register_fn(DS_ADDR(func_020c0fb8), (void *)func_020c0fb8);
    ds_register_fn(DS_ADDR(func_020c0fd0), (void *)func_020c0fd0);

    /* Sound commands and alarm callback (M4.3c) */
    ds_register_fn(DS_ADDR(SND_FlushCommand), (void *)SND_FlushCommand);
    ds_register_fn(DS_ADDR(SND_GetChannelStatus), (void *)SND_GetChannelStatus);
    ds_register_fn(DS_ADDR(SND_GetCurrentCommandTag), (void *)SND_GetCurrentCommandTag);
    ds_register_fn(DS_ADDR(SND_Init), (void *)SND_Init);
    ds_register_fn(DS_ADDR(SND_IsFinishedCommandTag), (void *)SND_IsFinishedCommandTag);
    ds_register_fn(DS_ADDR(SND_LockChannel), (void *)SND_LockChannel);
    ds_register_fn(DS_ADDR(SND_RecvCommandReply), (void *)SND_RecvCommandReply);
    ds_register_fn(DS_ADDR(SND_SetChannelPan), (void *)SND_SetChannelPan);
    ds_register_fn(DS_ADDR(SND_SetChannelTimer), (void *)SND_SetChannelTimer);
    ds_register_fn(DS_ADDR(SND_SetChannelVolume), (void *)SND_SetChannelVolume);
    ds_register_fn(DS_ADDR(SND_SetMasterVolume), (void *)SND_SetMasterVolume);
    ds_register_fn(DS_ADDR(SND_SetOutputSelector), (void *)SND_SetOutputSelector);
    ds_register_fn(DS_ADDR(SND_SetupAlarm), (void *)SND_SetupAlarm);
    ds_register_fn(DS_ADDR(SND_SetupCapture), (void *)SND_SetupCapture);
    ds_register_fn(DS_ADDR(SND_SetupChannelPcm), (void *)SND_SetupChannelPcm);
    ds_register_fn(DS_ADDR(SND_StartTimer), (void *)SND_StartTimer);
    ds_register_fn(DS_ADDR(SND_StopTimer), (void *)SND_StopTimer);
    ds_register_fn(DS_ADDR(SND_WaitForCommandProc), (void *)SND_WaitForCommandProc);
    ds_register_fn(DS_ADDR(SND_WaitForFreeCommand), (void *)SND_WaitForFreeCommand);
    ds_register_fn(DS_ADDR(SNDi_CallAlarmHandler), (void *)SNDi_CallAlarmHandler);

    /* Touch panel and FIFO callback (M4.3c) */
    ds_register_fn(DS_ADDR(TP_GetUserInfo), (void *)TP_GetUserInfo);
    ds_register_fn(DS_ADDR(TP_Init), (void *)TP_Init);
    ds_register_fn(DS_ADDR(TP_RequestAutoSamplingStartAsync), (void *)TP_RequestAutoSamplingStartAsync);
    ds_register_fn(DS_ADDR(TP_RequestSamplingAsync), (void *)TP_RequestSamplingAsync);
    ds_register_fn(DS_ADDR(TP_WaitBusy), (void *)TP_WaitBusy);
    ds_register_fn(DS_ADDR(TP_WaitRawResult), (void *)TP_WaitRawResult);
    ds_register_fn(DS_ADDR(func_020d33bc), (void *)func_020d33bc);
    ds_register_fn(DS_ADDR(func_020d36c0), (void *)func_020d36c0);
    ds_register_fn(DS_ADDR(func_020d38bc), (void *)func_020d38bc);
    ds_register_fn(DS_ADDR(func_020d39f4), (void *)func_020d39f4);
    ds_register_fn(DS_ADDR(TPi_TpCallback), (void *)TPi_TpCallback);

    /* Offline wireless and multiboot (M4.3c) */
    ds_register_fn(DS_ADDR(MB_CommGetChildUser), (void *)MB_CommGetChildUser);
    ds_register_fn(DS_ADDR(MB_CommIsBootable), (void *)MB_CommIsBootable);
    ds_register_fn(DS_ADDR(MB_CommSetParentStateCallback), (void *)MB_CommSetParentStateCallback);
    ds_register_fn(DS_ADDR(MB_DisconnectChild), (void *)MB_DisconnectChild);
    ds_register_fn(DS_ADDR(MB_EndToIdle), (void *)MB_EndToIdle);
    ds_register_fn(DS_ADDR(MB_GetSegmentLength), (void *)MB_GetSegmentLength);
    ds_register_fn(DS_ADDR(MB_ReadMultiBootParentBssDesc), (void *)MB_ReadMultiBootParentBssDesc);
    ds_register_fn(DS_ADDR(MB_RegisterFile), (void *)MB_RegisterFile);
    ds_register_fn(DS_ADDR(MB_SetParentCommParam), (void *)MB_SetParentCommParam);
    ds_register_fn(DS_ADDR(MB_StartParentFromIdle), (void *)MB_StartParentFromIdle);
    ds_register_fn(DS_ADDR(WM_Disconnect), (void *)WM_Disconnect);
    ds_register_fn(DS_ADDR(WM_Enable), (void *)WM_Enable);
    ds_register_fn(DS_ADDR(WM_End), (void *)WM_End);
    ds_register_fn(DS_ADDR(WM_EndMP), (void *)WM_EndMP);
    ds_register_fn(DS_ADDR(WM_EndParent), (void *)WM_EndParent);
    ds_register_fn(DS_ADDR(WM_EndScan), (void *)WM_EndScan);
    ds_register_fn(DS_ADDR(WM_GetAllowedChannel), (void *)WM_GetAllowedChannel);
    ds_register_fn(DS_ADDR(WM_GetDispersionBeaconPeriod), (void *)WM_GetDispersionBeaconPeriod);
    ds_register_fn(DS_ADDR(WM_GetDispersionScanPeriod), (void *)WM_GetDispersionScanPeriod);
    ds_register_fn(DS_ADDR(WM_GetLinkLevel), (void *)WM_GetLinkLevel);
    ds_register_fn(DS_ADDR(WM_GetSharedDataAddress), (void *)WM_GetSharedDataAddress);
    ds_register_fn(DS_ADDR(WM_Init), (void *)WM_Init);
    ds_register_fn(DS_ADDR(WM_MeasureChannel), (void *)WM_MeasureChannel);
    ds_register_fn(DS_ADDR(WM_PowerOn), (void *)WM_PowerOn);
    ds_register_fn(DS_ADDR(WM_Reset), (void *)WM_Reset);
    ds_register_fn(DS_ADDR(WM_SetEntry), (void *)WM_SetEntry);
    ds_register_fn(DS_ADDR(WM_SetParentParameter), (void *)WM_SetParentParameter);
    ds_register_fn(DS_ADDR(WM_StartConnectEx), (void *)WM_StartConnectEx);
    ds_register_fn(DS_ADDR(WM_StartDataSharing), (void *)WM_StartDataSharing);
    ds_register_fn(DS_ADDR(WM_StartParent), (void *)WM_StartParent);
    ds_register_fn(DS_ADDR(WM_StartScan), (void *)WM_StartScan);
    ds_register_fn(DS_ADDR(WM_StepDataSharing), (void *)WM_StepDataSharing);
    ds_register_fn(DS_ADDR(func_020d78c0), (void *)func_020d78c0);
    ds_register_fn(DS_ADDR(func_020d7d48), (void *)func_020d7d48);
    ds_register_fn(DS_ADDR(func_020d89bc), (void *)func_020d89bc);
    ds_register_fn(DS_ADDR(func_020d9da4), (void *)func_020d9da4);
    ds_register_fn(DS_ADDR(func_020dc470), (void *)func_020dc470);
}
