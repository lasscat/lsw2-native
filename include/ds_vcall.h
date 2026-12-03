/*
 * lsw2-native: Virtual & Indirect Function Dispatch Contract.
 *
 * Maps 32-bit NDS function addresses (from vtables in DS RAM/ROM or function
 * pointer fields) to their compiled native C host function pointers.
 */
#ifndef LSW2_DS_VCALL_H
#define LSW2_DS_VCALL_H

#include "ds_mem.h"
#include "ds_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Resolve a 32-bit NDS function address (Thumb bit masked) -> host fn ptr. */
void *ds_lookup_fn(ds_ptr fn_va);

/* Register a mapping at startup or inside unit tests. */
void ds_register_fn(ds_ptr fn_va, void *host_fn);

/* Clear all dynamic registrations (for test isolation). */
void ds_fn_table_reset(void);

/*
 * Virtual call through the vtable pointer stored at offset +0 of `obj_va`.
 * `slot_byte_off` is the byte offset inside the vtable (e.g. 0x08 for slot 2).
 */
#define DS_VCALL(obj_va, slot_byte_off, FN_TYPE, ...)                     \
    (((FN_TYPE)ds_lookup_fn(                                              \
        DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, (obj_va), 0), (slot_byte_off)) \
    ))(__VA_ARGS__))

/* Direct indirect call through a 32-bit NDS function pointer `fn_va`. */
#define DS_ICALL(fn_va, FN_TYPE, ...) \
    (((FN_TYPE)ds_lookup_fn((ds_ptr)(fn_va)))(__VA_ARGS__))

/* Zero-argument indirect call (avoids empty __VA_ARGS__ in strict C11). */
#define DS_ICALL0(fn_va, FN_TYPE) \
    (((FN_TYPE)ds_lookup_fn((ds_ptr)(fn_va)))())

#ifdef __cplusplus
}
#endif

#endif /* LSW2_DS_VCALL_H */
