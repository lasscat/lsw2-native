/* Converted from lsw2-cpp (func_02024b20) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Creates a 0x6f8-byte object at the actor-local offset (0, 1.0, 8.0) (12-bit
 * fixed point; rotated by the actor matrix, rebuilt first if the rotation is
 * dirty, then scaled and moved to world space), yaw copied from the actor.
 * The create id is the actor variant, replaced (variants below 0x54 only) when
 * query 0xe or 0x10 of data_02104d90 succeeds, by one of two ids per query
 * picked by func_0207b68c. While either query succeeds, the variant table's
 * halfword is passed to the new object. Then sets object flag 0x2000, copies
 * actor word 0x218, applies the variant 0x40 / 0x5f extras, hands the object
 * to func_02025024 and sets actor byte 0x231 to 90.
 */
enum {
    FIXED_ONE        = 0x1000,
    FIXED_EIGHT      = 0x8000,
    OBJECT_SIZE      = 0x6f8,
    QUERY_A          = 0xe,
    QUERY_B          = 0x10,
    VARIANT_LIMIT    = 0x54,
    ID_A_SET         = 0x43,
    ID_A_CLEAR       = 0x10,
    ID_B_SET         = 0x20,
    ID_B_CLEAR       = 9,
    OBJECT_FLAG      = 0x2000,
    VARIANT_EXTRA    = 0x40,
    EXTRA_ARG        = 0x22,
    VARIANT_PAIRED   = 0x5f,
    PART_KIND_LINKED = 3,
    COUNTER_START    = 0x5a,
    VARIANT_STRIDE   = 0x18,
};

#define A_MATRIX     0x8cu
#define A_ROTATION   0xc8u
#define A_POSITION_X 0xb0u
#define A_SCALE_X    0xbcu
#define A_ROT_DIRTY  0xd0u
#define A_MTX_DIRTY  0xd1u
#define A_FLAGS      0x8u
#define A_VALUE      0x218u
#define A_VARIANT    0x21cu
#define A_COUNTER    0x231u
#define O_FLAGS      0x1a8u
#define O_PART       0x5f8u
#define O_VALUE      0x6b0u

static inline void initializeVector(ds_ptr value, s32 x, s32 y, s32 z) {
    DS_FIELD_W(s32, value, 0, x);
    DS_FIELD_W(s32, value, 4, y);
    DS_FIELD_W(s32, value, 8, z);
}

static inline s32 multiplyFixed(s32 value, s32 scale) {
    return (s32) (((s64) value * (s64) scale + 0x800) >> 12);
}

static inline void worldOffset(ds_ptr result, ds_ptr actor, ds_ptr offset) {
    if (DS_FIELD_R(u8, actor, A_ROT_DIRTY) != 0) {
        DS_FIELD_W(u8, actor, A_MTX_DIRTY, 1u);
        DS_FIELD_W(u8, actor, A_ROT_DIRTY, 0u);
        func_01ffa6f8(actor + A_MATRIX, actor + A_ROTATION);
    }
    func_01ffa958(result, actor + A_MATRIX, offset);
    if (DS_FIELD_R(s32, actor, A_SCALE_X) != FIXED_ONE ||
        DS_FIELD_R(s32, actor, A_SCALE_X + 4u) != FIXED_ONE ||
        DS_FIELD_R(s32, actor, A_SCALE_X + 8u) != FIXED_ONE) {
        DS_FIELD_W(s32, result, 0,
                   multiplyFixed(DS_FIELD_R(s32, result, 0),
                                 DS_FIELD_R(s32, actor, A_SCALE_X)));
        DS_FIELD_W(s32, result, 4,
                   multiplyFixed(DS_FIELD_R(s32, result, 4),
                                 DS_FIELD_R(s32, actor, A_SCALE_X + 4u)));
        DS_FIELD_W(s32, result, 8,
                   multiplyFixed(DS_FIELD_R(s32, result, 8),
                                 DS_FIELD_R(s32, actor, A_SCALE_X + 8u)));
    }
    DS_FIELD_W(s32, result, 0, DS_FIELD_R(s32, result, 0) + DS_FIELD_R(s32, actor, A_POSITION_X));
    DS_FIELD_W(s32, result, 4, DS_FIELD_R(s32, result, 4) + DS_FIELD_R(s32, actor, A_POSITION_X + 4u));
    DS_FIELD_W(s32, result, 8, DS_FIELD_R(s32, result, 8) + DS_FIELD_R(s32, actor, A_POSITION_X + 8u));
}

s32 func_02024b20(ds_ptr actor_va) {
    ds_ptr mark;
    ds_ptr frame;
    ds_ptr offset;
    ds_ptr result;
    ds_ptr rot;
    ds_ptr scl;
    ds_ptr tpl;
    ds_ptr param_ptr;
    ds_ptr query_out;
    ds_ptr actor;
    ds_ptr obj;
    ds_ptr part;
    u32 variant;
    u16 tableHalf;
    s32 flag;

    mark      = ds_stack_mark();
    frame     = ds_stack_alloc(0x8c);
    offset    = frame + 44u;   /* sp+0x2c */
    result    = frame + 56u;   /* sp+0x38 */
    rot       = frame + 20u;   /* sp+0x14 */
    scl       = frame + 32u;   /* sp+0x20 */
    tpl       = frame + 68u;   /* sp+0x44 */
    param_ptr = frame + 28u;   /* sp+0x1c */
    query_out = frame + 16u;   /* sp+0x10 */
    actor     = actor_va;

    initializeVector(offset, 0, FIXED_ONE, FIXED_EIGHT);
    worldOffset(result, actor, offset);

    variant   = (u32)DS_FIELD_R(u8, actor, A_VARIANT);
    tableHalf = DS_FIELD_R(u16, DS_ADDR(data_020ef58a), variant * VARIANT_STRIDE);
    if (game_save_is_extra_enabled(DS_ADDR(data_02104d90), QUERY_A) != 0 && variant < VARIANT_LIMIT) {
        variant = func_0207b68c((s32)variant) ? ID_A_SET : ID_A_CLEAR;
    } else if (game_save_is_extra_enabled(DS_ADDR(data_02104d90), QUERY_B) != 0 && variant < VARIANT_LIMIT) {
        variant = func_0207b68c((s32)variant) ? ID_B_SET : ID_B_CLEAR;
    }

    obj = func_0205e80c(OBJECT_SIZE, 0, 4);
    if (obj != 0u) {
        DS_FIELD_W(u16, rot, 0, 0u);
        DS_FIELD_W(u16, rot, 2, DS_FIELD_R(u16, actor, A_ROTATION + 2u));
        DS_FIELD_W(u16, rot, 4, 0u);
        DS_FIELD_W(s32, scl, 0, FIXED_ONE);
        DS_FIELD_W(s32, scl, 4, FIXED_ONE);
        DS_FIELD_W(s32, scl, 8, FIXED_ONE);
        func_020accac(tpl, result, rot, scl);

        flag = (DS_FIELD_R(u32, actor, A_FLAGS) & 0x80000000u) != 0u ? 0 : 1;
        obj = func_020029c4(obj, 2, variant, flag, tpl);
    }

    if (game_save_is_extra_enabled(DS_ADDR(data_02104d90), QUERY_A) != 0 ||
        game_save_is_extra_enabled(DS_ADDR(data_02104d90), QUERY_B) != 0) {
        func_02003998(obj, (s8)tableHalf);
    }

    DS_FIELD_W(u16, obj + 0x100u, 0xa8u,
               (u16)(DS_FIELD_R(u16, obj + 0x100u, 0xa8u) | OBJECT_FLAG));
    func_020043f4(obj);
    DS_FIELD_W(s32, obj, O_VALUE, DS_FIELD_R(s32, actor, A_VALUE));

    if (DS_FIELD_R(u8, actor, A_VARIANT) == VARIANT_EXTRA) {
        func_02004b78(obj, EXTRA_ARG);
    } else if (DS_FIELD_R(u8, actor, A_VARIANT) == VARIANT_PAIRED) {
        part = DS_FIELD_R(ds_ptr, obj, O_PART);
        if (part != 0u && DS_FIELD_R(u8, part, 0xeu) == PART_KIND_LINKED) {
            DS_FIELD_W(s32, param_ptr, 0, 0);
            func_02093568(query_out, DS_ADDR(data_0210930c), result, param_ptr);
            func_02035720(part, DS_FIELD_R(s32, param_ptr, 0));
        }
    }

    func_02025024(actor, obj);
    DS_FIELD_W(u8, actor, A_COUNTER, COUNTER_START);
    ds_stack_restore(mark);
    return 0;
}
