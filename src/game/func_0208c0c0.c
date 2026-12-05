/* Converted from lsw2-cpp (func_0208c0c0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u32 hours;
    u32 minutes;
    u32 seconds;} TimeStruct;

typedef struct VObj {
    void (**vtbl)(struct VObj *);} VObj;

typedef struct {
    u8 pad[0x4c8];
    s32 now; /* running counter, read as seconds here */} GameTimer;
enum {
    CLEAR_FILL         = 0x400040,
    TIME_RELATIVE_FLAG = 0x80000000, /* func_020bb964: negative input = flag + seconds */
    COUNTDOWN_SECONDS  = 180,
    REFRESH_INTERVAL   = 15,
    MAX_MINUTES        = 3,
    MAX_SECONDS        = 60,
};

/*
 * Refreshes a status display owned by p.
 * 1. Looks up the current value for slot p[0x86]; if it differs from the cached p[0x88],
 *    caches it. If it now equals p[0x87], clears 0x80 bytes at +0x580 of the u16 buffer from
 *    func_02053b14(p + 8), drops flags 0x60 of p+0x78, calls virtual slot 1 of the objects at
 *    p+0x5c/p+0x60, nulls both pointers and stops.
 * 2. Otherwise a changed value is printed (format DS_ADDR(data_020ff460)) into that buffer at +0x59e.
 * 3. If flag 0x20 is set, a 3-minute countdown (180 s minus now - p+0x7c) is converted by
 *    func_020bb964 and printed as minutes/seconds (format DS_ADDR(data_020ff468)) at +0x5b8; unless
 *    forced (arg1), only on every 15th tick of DS_ADDR(data_02102988)[DS_GLOBAL(s32, data_027e02a4)].
 * Local buffers passed as DS addresses live in the DS scratch stack.
 */
void func_0208c0c0(ds_ptr arg0, s32 arg1) {
    ds_ptr mark    = ds_stack_mark();
    ds_ptr buf_va  = ds_stack_alloc(0x20);
    ds_ptr conv_va = ds_stack_alloc(0xc);
    ds_ptr rem_va  = ds_stack_alloc(0x4);
    TimeStruct *conv = DS_PTR(TimeStruct, conv_va);
    u32 *rem         = DS_PTR(u32, rem_va);
    s32 changed = 0;
    s32 reached = 0;
    s32 entry;
    u8 stored;
    u32 remaining;
    TimeStruct clock;
    ds_ptr o;

    entry  = func_0209084c(DS_FIELD_R(u32, DS_ADDR(data_0210930c), 0x68), DS_FIELD_R(u8, arg0, 0x86));
    stored = (u8)DS_FIELD_R(u32, (ds_ptr)entry, 0);
    if (stored != DS_FIELD_R(u8, arg0, 0x88)) {
        DS_FIELD_W(u8, arg0, 0x88, stored);
        changed = 1;
        if (stored == DS_FIELD_R(u8, arg0, 0x87)) {
            reached = 1;
        }
    }
    if (reached != 0) {
        MIi_CpuClearFast(CLEAR_FILL, (ds_ptr)((u32)func_02053b14(arg0 + 0x8) + 0x580), 0x80);
        DS_FIELD_W(u32, arg0, 0x78, DS_FIELD_R(u32, arg0, 0x78) & ~(u32)0x60);
        o = DS_FIELD_R(ds_ptr, arg0, 0x5c);
        if (o != 0) {
            DS_VCALL(o, 0x4, void (*)(ds_ptr), o);
        }
        DS_FIELD_W(ds_ptr, arg0, 0x5c, 0);
        o = DS_FIELD_R(ds_ptr, arg0, 0x60);
        if (o != 0) {
            DS_VCALL(o, 0x4, void (*)(ds_ptr), o);
        }
        DS_FIELD_W(ds_ptr, arg0, 0x60, 0);
        ds_stack_restore(mark);
        return;
    }
    if (changed != 0) {
        ds_sprintf(buf_va, DS_ADDR(data_020ff460), stored, DS_FIELD_R(u8, arg0, 0x87));
        func_0208adb8((s32)arg0, (ds_ptr)((u32)func_02053b14(arg0 + 0x8) + 0x9e + 0x500), buf_va);
    }
    if ((DS_FIELD_R(u32, arg0, 0x78) & 0x20u) == 0) {
        ds_stack_restore(mark);
        return;
    }
    if (arg1 == 0) {
        u32 idx  = DS_FIELD_R(u32, DS_ADDR(data_027e02a4), 0x0);
        u32 tick = DS_FIELD_R(u32, DS_ADDR(data_02102988), idx * 0x4);
        if (tick % REFRESH_INTERVAL != 0) {
            ds_stack_restore(mark);
            return;
        }
    }
    remaining = (u32)((u32)TIME_RELATIVE_FLAG + (u32)COUNTDOWN_SECONDS -
                      (DS_FIELD_R(u32, DS_ADDR(data_02108d90), 0x4c8) - DS_FIELD_R(u32, arg0, 0x7c)));
    *rem = remaining;
    func_020bb964(conv_va, rem_va);
    clock = *conv;
    if (clock.minutes > MAX_MINUTES || clock.seconds > MAX_SECONDS) {
        clock.minutes = 0;
        clock.seconds = 0;
    }
    ds_sprintf(buf_va, DS_ADDR(data_020ff468), clock.minutes, clock.seconds);
    func_0208adb8((s32)arg0, (ds_ptr)((u32)func_02053b14(arg0 + 0x8) + 0x1b8 + 0x400), buf_va);
    ds_stack_restore(mark);
}
