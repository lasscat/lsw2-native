/* Converted from lsw2-cpp (func_02095240) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Tab {
    s16 v[4];
} Tab;

typedef s32 (*HandlerFn)(ds_ptr, ds_ptr, s32);

enum {
    EVT_STATE_MASK = 0x803,
    HANDLER_ARG    = 0x9000,
    KIND_SPECIAL   = 3,
    SFX_SPECIAL    = 0x67,
    SFX_NORMAL     = 0x1A,
    ITEM_DONE_TIME = 10
};

/* Event handler: for each list item not yet flagged, calls the handler stored in the
 * object; on a hit plays a sound, flags the item with a 10 tick timer and notifies the sink at self+0x38. */
void func_02095240(ds_ptr self_va, ds_ptr evt) {
    Tab tab = DS_GLOBAL(Tab, data_020f6a7c);
    ds_ptr n_va;
    ds_ptr handler;
    s32 adj;
    s32 hit;

    if ((DS_FIELD_R(u32, evt, 8u) & EVT_STATE_MASK) != 1u) {
        return;
    }
    n_va    = DS_FIELD_R(ds_ptr, self_va, 4u);
    handler = DS_FIELD_R(ds_ptr, self_va, 0xa8u);
    adj     = DS_FIELD_R(s32, self_va, 0xacu);

    do {
        ds_ptr it_va    = DS_FIELD_R(ds_ptr, n_va, 0u);
        ds_ptr this_adj = it_va + (u32)(adj >> 1);
        ds_ptr fn_va    = handler;

        n_va = DS_FIELD_R(ds_ptr, n_va, 4u);
        hit  = 0;
        if ((DS_FIELD_R(u16, it_va, 0x20u) & 1u) == 0u) {
            if ((adj & 1) != 0) {
                ds_ptr vt_va = DS_FIELD_R(ds_ptr, this_adj, 0u);
                fn_va = DS_FIELD_R(ds_ptr, vt_va, (u32)handler);
            }
            if (DS_ICALL(fn_va, HandlerFn, this_adj, evt + 0xb0u, HANDLER_ARG) != 0) {
                hit = 1;
            }
        }
        if (hit != 0) {
            u8 kind = DS_FIELD_R(u8, it_va, 0x23u);
            if (kind == KIND_SPECIAL) {
                ds_ptr gr_va;
                ds_ptr w;
                func_020b9584(SFX_SPECIAL, it_va);
                func_02006ad0(evt, 1);
                gr_va = DS_GLOBAL(ds_ptr, data_02107860);
                w     = DS_FIELD_R(ds_ptr, gr_va, 0x10u);
                if (w != 0u) {
                    func_0209d0c4((s32)w, DS_FIELD_R(u8, evt, 0x5dau));
                }
            } else {
                game_save_add_studs(DS_ADDR(data_02104d94), tab.v[kind]);
                func_020b9584(SFX_NORMAL, it_va);
                DS_FIELD_W(u8, self_va, 0xf6u, kind);
            }
            DS_FIELD_W(u16, it_va, 0x20u, 1u);
            DS_FIELD_W(u16, it_va, 0x1eu, ITEM_DONE_TIME);
            {
                ds_ptr sink_va = self_va + 0x38u;
                DS_VCALL(sink_va, 0x08u, void (*)(ds_ptr, ds_ptr), sink_va, it_va);
            }
        }
    } while (n_va != 0u);
}
