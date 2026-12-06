/* Converted from lsw2-cpp (func_0205b488) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Traversal record: the node cursor at +0x08, the argument handed to
 * func_0205b850 at +0x04 and a use counter at +0x00. */
typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;} Unk0205b488Rec;

/* The parameter is updated in place through &node, so the original node is
 * kept in a copy (a callee-saved register) for the two calls that follow. */
void func_0205b488(ds_ptr out_va, ds_ptr rec_va, s32 node) {
    s32 *out = (out_va != 0u) ? DS_PTR(s32, out_va) : NULL;
    Unk0205b488Rec *rec = (rec_va != 0u) ? DS_PTR(Unk0205b488Rec, rec_va) : NULL;
    s32 cur = node;
    if (node == rec->unk_08) {
        ds_ptr mark    = ds_stack_mark();
        ds_ptr node_va = ds_stack_alloc((u32) sizeof(s32));
        *DS_PTR(s32, node_va) = node;
        func_0205b5d8(node_va);
        rec->unk_08 = *DS_PTR(s32, node_va);
        ds_stack_restore(mark);
    }
    *out = func_0205b850(cur, rec->unk_04);
    func_0205e84c(cur);
    rec->unk_00 -= 1;
}
