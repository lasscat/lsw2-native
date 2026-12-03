/* Converted from lsw2-cpp (func_020bc3cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* One-word by-value wrapper: the original takes the step in r1 and reads it
 * back from the argument home area (push {r0-r3} prologue). */
typedef struct {
    s32 v;} Step;

enum {
    FLAG_KEEP_ACTIVE = 0x2,         /* on expiry clear the active byte instead of setting DONE */
    FLAG_DONE        = 0x80000000,  /* timer finished; also stops the per-step update loop */
};

/* Advances an object by one step (dt): runs func_020bc568, then repeats the
 * per-item update func_020bca64 (items * steps from func_020bd720) while the
 * active byte is set, and counts down the timer at +0x398; on expiry it
 * either clears the active byte or marks the object done. */
void func_020bc3cc(ds_ptr self, s32 dt) {
    s32 n;
    s32 i;
    s32 j;
    s32 timer;
    u32 flags;

    if (DS_FIELD_R(ds_ptr, self, 0x48) == NULL) {
        return;
    }
    func_020bc568(self, dt);
    if (DS_FIELD_R(u8, self, 0x39c) != 0 && !(DS_FIELD_R(u32, self, 0x384) & FLAG_DONE)) {
        n = func_020bd720(DS_FIELD_R(ds_ptr, self, 0x48), dt);
        for (i = 0; i < n; i++) {
            for (j = 0; j < DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, self, 0x48), 4); j++) {
                func_020bca64(self);
            }
        }
    }
    timer = DS_FIELD_R(s32, self, 0x398);
    if (timer == 0) {
        return;
    }
    timer -= dt.v;
    DS_FIELD_W(s32, self, 0x398, timer);
    if (timer > 0) {
        return;
    }
    flags = DS_FIELD_R(u32, self, 0x384);
    if (flags & FLAG_KEEP_ACTIVE) {
        DS_FIELD_W(u8, self, 0x39c, 0);
    } else {
        DS_FIELD_W(u32, self, 0x384, flags | FLAG_DONE);
    }
    DS_FIELD_W(s32, self, 0x398, 0);
}
