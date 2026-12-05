/* Converted from lsw2-cpp (func_02024e10) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Creates an object from the actor's variant at the actor-local offset (0, 1.0, 8.0) (12-bit fixed point, scaled
   and rotated to world space, yaw copied from the actor). For variant 0x5f, when the new object's part and the other
   holder's part are both of kind 3, each is passed to a pairing callee in turn. */
enum {
    FIXED_ONE          = 0x1000,
    FIXED_EIGHT        = 0x8000,
    OBJECT_SIZE        = 0x6f8,
    VARIANT_PAIRED     = 0x5f,
    PART_KIND_LINKABLE = 3,
};

typedef struct {
    s32 x, y, z;} Vec3;
typedef struct {
    s32 value;} Fixed;
typedef struct {
    Fixed x, y, z;} Scale;
typedef struct {
    u8 pad[0xe];
    u8 kind;} Part;
typedef struct {
    u8 pad[0x5f8];
    ds_ptr part;} Holder;
typedef struct {
    u8 pad00[8];
    u32 flags;
    u8 pad0c[0x80];
    s32 matrix[9];
    Vec3 position;
    Scale scale;
    u16 rotation[4];
    u8 rotationDirty;
    u8 matrixDirty;
    u8 pad_d2[0x14a];
    u8 variant;} Actor;
typedef struct {
    u8 data[0x48];} Template;

static inline Vec3 *initializeVector(Vec3 *value, s32 x, s32 y, s32 z) {
    value->x = x;
    value->y = y;
    value->z = z;
    return value;
}

static inline s32 multiplyFixed(s32 value, const Fixed *scale) {
    return (s32) (((s64) value * scale->value + 0x800) >> 12);
}

static inline void worldOffset(Vec3 *result, Actor *actor, const Vec3 *offset) {
    Fixed x, y, z;
    if (actor->rotationDirty) {
        actor->matrixDirty   = 1;
        actor->rotationDirty = 0;
        func_01ffa6f8(ds_host_to_va(&actor->matrix), ds_host_to_va(&actor->rotation));
    }
    func_01ffa958(ds_host_to_va(result), ds_host_to_va(&actor->matrix), ds_host_to_va(offset));
    if (actor->scale.x.value != FIXED_ONE || actor->scale.y.value != FIXED_ONE || actor->scale.z.value != FIXED_ONE) {
        x         = actor->scale.x;
        result->x = multiplyFixed(result->x, &x);
        y         = actor->scale.y;
        result->y = multiplyFixed(result->y, &y);
        z         = actor->scale.z;
        result->z = multiplyFixed(result->z, &z);
    }
    result->x += actor->position.x;
    result->y += actor->position.y;
    result->z += actor->position.z;
}

void func_02024e10(ds_ptr actor_va, ds_ptr other_va, s32 arg2) {
    Actor *actor = (actor_va != 0u) ? DS_PTR(Actor, actor_va) : NULL;
    Holder *other = (other_va != 0u) ? DS_PTR(Holder, other_va) : NULL;
    ds_ptr locals_mark = ds_stack_mark();
    u8 *base = DS_PTR(u8, ds_stack_alloc(0x84));
    u16 *rot = (u16 *) (base + 0x10);
    s32 *scl = (s32 *) (base + 0x18);
    Vec3 *offset = (Vec3 *) (base + 0x24);
    Vec3 *result = (Vec3 *) (base + 0x30);
    Template *tpl = (Template *) (base + 0x3c);
    ds_ptr obj;
    ds_ptr obj_part;

    initializeVector(offset, 0, FIXED_ONE, FIXED_EIGHT);
    worldOffset(result, actor, offset);
    obj = func_0205e80c(OBJECT_SIZE, 0, 4);
    if (obj != 0) {
        rot[0] = 0;
        rot[1] = actor->rotation[1];
        rot[2] = 0;
        scl[0] = FIXED_ONE;
        scl[1] = FIXED_ONE;
        scl[2] = FIXED_ONE;
        func_020accac(ds_host_to_va(tpl), ds_host_to_va(result), ds_host_to_va(rot), ds_host_to_va(scl));
        {
            s32 flag     = 1;
            Template *ps = tpl;
            if (actor->flags & 0x80000000) {
                flag = 0;
            }
            obj = func_020029c4(obj, 2, (u32) actor->variant, flag, ds_host_to_va(ps));
        }
    }
    func_020043f4(obj);
    if (actor->variant != VARIANT_PAIRED) {
        ds_stack_restore(locals_mark);
        return;
    }
    obj_part = DS_PTR(Holder, obj)->part;
    if (obj_part == 0 || DS_PTR(Part, obj_part)->kind != PART_KIND_LINKABLE) {
        ds_stack_restore(locals_mark);
        return;
    }
    func_020351c0(obj_part, (s32) other_va, (s8) arg2);
    if (other->part == 0 || DS_PTR(Part, other->part)->kind != PART_KIND_LINKABLE) {
        ds_stack_restore(locals_mark);
        return;
    }
    func_0203638c(other->part, (s32) obj, arg2);
    ds_stack_restore(locals_mark);
}
