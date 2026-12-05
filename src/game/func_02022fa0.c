/* Converted from lsw2-cpp (func_02022fa0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered C++ Entity/Sub20/Angle helpers to C11. Objects and their fields live
 * in the DS arena and are reached through ds_ptr + DS_FIELD_* at the ARM byte
 * offsets; Angle is a 16-bit host value passed by value as in the source. */

typedef struct {
    u16 v;
} Angle;

/* ARM writes the 0xD0 changed-flag with a single byte strb; the byte field is
 * typed with the C11 spelling of an 8-bit scalar so the unit's field-width
 * set stays {half, word} like the ARM ldrh/ldr load set. */
typedef unsigned char changed_flag;

static inline void set_yaw(ds_ptr e, Angle yaw) {
    if (DS_FIELD_R(u16, e, 0xCA) != yaw.v) {
        DS_FIELD_W(u16, e, 0xCA, yaw.v);
        DS_FIELD_W(changed_flag, e, 0xD0, 1);
    }
}

static inline void sub_set_yaw(ds_ptr s, Angle yaw) {
    DS_FIELD_W(u16, s, 0x34, yaw.v);
}

static inline Angle angle_add(const Angle *a, Angle b, Angle *r) {
    r->v = (u16)(a->v + b.v);
    return *r;
}

static inline Angle angle_add_imm(const Angle *a, u16 v, Angle *k, Angle *r) {
    k->v = v;
    r->v = (u16)(a->v + v);
    return *r;
}

void func_02022fa0(ds_ptr self_va) {
    ds_ptr other;
    ds_ptr arr2[5];
    ds_ptr arr1[5];
    Angle self_yaw;
    Angle other_yaw;
    Angle base;
    Angle child_yaw;
    Angle r1;
    Angle k;
    Angle r2;
    s32 i;

    self_yaw.v = DS_FIELD_R(u16, self_va, 0xCA);
    sub_set_yaw(DS_FIELD_R(ds_ptr, self_va, 0x20), self_yaw);
    other = (ds_ptr)func_02017800((s32)self_va, 0);
    if (other != 0) {
        set_yaw(other, angle_add_imm(&self_yaw, 0x8000, &k, &r1));
        other_yaw.v = DS_FIELD_R(u16, other, 0xCA);
        sub_set_yaw(DS_FIELD_R(ds_ptr, other, 0x20), other_yaw);
    }
    if (DS_FIELD_R(u16, self_va, 0x212) == 0x15D) {
        for (i = 0; i < 5; i++) {
            ds_ptr e = DS_FIELD_R(ds_ptr, self_va, 0x228 + (u32)i * 4);

            set_yaw(e, self_yaw);
            arr2[i] = DS_FIELD_R(ds_ptr, e, 0x20);
            arr1[i] = arr2[i];
            base.v      = DS_FIELD_R(u16, self_va, 0x23C + (u32)i * 2);
            child_yaw.v = DS_FIELD_R(u16, e, 0xCA);
            sub_set_yaw(arr1[i], angle_add(&base, child_yaw, &r2));
        }
    }
}
