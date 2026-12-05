/* Converted from lsw2-cpp (func_020af460) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Partial interface: unknown virtuals retain their observed vtable slots.
 * Declarations only: the original vtable remains in the ROM data.
 *
 * OwnerAF460: ROM vtable 0x02100668 (address point), the same vtable the
 * classes of src/auto/func_020af214.cpp, src/auto/func_020af718.cpp and
 * src/auto/func_020af7f4.cpp use. Slot 0x00 takes an index and returns a
 * pointer to one of the 0x70-byte elements of the container.
 * Eight slot entries live at offset 0x6b4: u16 tag at +0, u32 value at +4. */

typedef struct {
    u16 tag;
    u32 value;
} ElemAF460;

s32 func_020af460(ds_ptr self) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr e_va = ds_stack_alloc(sizeof(ElemAF460));
    ElemAF460 *e = DS_PTR(ElemAF460, e_va);

    if (DS_FIELD_R(u8, DS_VCALL(self, 0x00u, ds_ptr (*)(ds_ptr, s32), self, -1), 0x6Eu) != 0) {
        if (DS_FIELD_R(u8, DS_VCALL(self, 0x00u, ds_ptr (*)(ds_ptr, s32), self, -1), 0x6Du) != 0) {
            u8 n = 0;
            s32 i;
            for (i = 0; i < 4; i++) {
                u16 flags = DS_FIELD_R(u16, DS_VCALL(self, 0x00u, ds_ptr (*)(ds_ptr, s32), self, 0), 0x66u);
                if ((flags & (1u << (u16)i)) == 0) {
                    continue;
                }
                {
                    u32 idx = DS_FIELD_R(u8, DS_VCALL(self, 0x00u, ds_ptr (*)(ds_ptr, s32), self, (s32)n), 0x6Eu) & 7u;
                    ds_ptr o = DS_VCALL(self, 0x00u, ds_ptr (*)(ds_ptr, s32), self, (s32)n);
                    ds_ptr dst_va = self + 0x6B4u + idx * 8u;
                    e->value = 0u;
                    e->value = DS_FIELD_R(u32, o, 0x60u);
                    e->tag = DS_FIELD_R(u16, o, 0x68u);

                    if (func_020ad2a8(dst_va, e_va) == 0) {
                        func_020ad308(dst_va);
                        func_020ad308(e_va);
                        func_020ad300(e_va);
                        func_020ad300(dst_va);
                        ds_stack_restore(sp_mark);
                        return 0;
                    }
                    n = (u8)(n + 1);
                }
            }
        }
    }
    ds_stack_restore(sp_mark);
    return 1;
}
