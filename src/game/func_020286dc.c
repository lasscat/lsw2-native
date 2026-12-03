/* Converted from lsw2-cpp (func_020286dc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* func_020286dc: switch the owner of a link to a new type value.
 *
 * self->f0 points at the OwnerLink base embedded at +4 of an Owner, so the
 * static_cast back to Owner subtracts 4 (NULL stays NULL).
 * The new value is 0x11 when flag is set, else self->fc; the function returns
 * early when owner->f180 already holds it. The word behind owner->f148
 * (0 if that pointer is NULL) is read before the change and handed to
 * func_0209f948 at the end. Only when flag is clear the owner's fd8 block is
 * refreshed from func_0201ca1c(f180) and func_0201c778/func_02006220.
 * The three virtual calls go through the Owner vtable slots 0x30, 0x34, 0x24.
 */
typedef struct {
    s32 v;} UnkVal;

// Secondary base of Owner, embedded at +4; links point at it.
class OwnerLink {
public:
    u32 f0;
};

/* Lowered decl-only C++ vtable class OwnerBase to DS_VCALL */

class Owner : public OwnerBase, public OwnerLink {
public:
    u8 pad0[0xd4 - 0x8];
    u8 fd4[0x4];
    u8 fd8[0x8];
    void *fe0;
    u8 pad1[0x148 - 0xe4];
    UnkVal *f148;
    u8 pad2[0x180 - 0x14c];
    u16 f180;
};

typedef struct Ref {
    ds_ptr f0;
    u8 pad0[0xc - 0x4];
    s32 fc;} Ref;

static inline Owner *ref_owner(Ref *r) {
    return static_cast<Owner *>(r->f0);
}

void func_020286dc(ds_ptr self_va, s32 flag) {
    Ref *self = (self_va != 0u) ? DS_PTR(Ref, self_va) : NULL;
    UnkVal saved;
    UnkVal *src;
    u16 values[6];
    u16 type;

    type = ref_owner(self)->f180;
    if (type == 0x11 && flag != 0) {
        return;
    }
    if (type == self->fc && flag == 0) {
        return;
    }
    src = ref_owner(self)->f148;
    if (src != 0) {
        saved = *src;
    } else {
        saved.v = 0;
    }
    if (flag != 0 && ref_owner(self) != 0 && ref_owner(self)->fe0 != 0) {
        func_02064fa0(ref_owner(self)->fe0);
    }
    ref_owner(self)->unknown30(flag != 0 ? 0x11 : self->fc, 0);
    if (flag == 0) {
        OwnerLink *link = self->f0;
        u16 t           = static_cast<Owner *>(link)->f180;
        func_020ab40c(static_cast<Owner *>(link)->fd8, func_0201ca1c(t));
        func_0201c778(values);
        func_02006220(ref_owner(self), values);
        func_020ab574(ref_owner(self)->fd8, values, 1);
    }
    ref_owner(self)->unknown34(1);
    ref_owner(self)->unknown24(0x19, 0, 1, 0);
    func_0209f948(ref_owner(self)->fd4, saved);
}
