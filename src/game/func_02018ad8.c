/* Converted from lsw2-cpp (func_02018ad8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Rebuilds the 3x3 rotation matrix at obj+0x8C from the rotation at obj+0xC8 (same Transform
 * layout as src/auto/func_020084b0.c: matrix, position, scale, rotation, dirty flags). */
/* Fields of one 12-byte record per entry, indexed by the byte at obj+0x1C3. */
enum {
    RECORD_SIZE     = 12,   /* stride of the table at DS_ADDR(data_020f4d10) */
    FX_FRAC_BITS    = 12,   /* 20.12 fixed point */
    NO_RECORD_VALUE = 0xC9, /* value at record +4 that skips func_020b95bc */
};

typedef struct {
    s32 x, y, z;} V3;

/* out = v * m in 20.12 fixed point: each component sums v.x, v.y, v.z times the matching
 * component of matrix rows 0, 1, 2 with 64-bit products. Reading v into locals first is
 * needed for the match (keeps both weight copies in one register). */
static inline void mult_vec33(const V3 *v, const V3 *m, V3 *out) {
    s32 x  = v->x;
    s32 y  = v->y;
    s32 z  = v->z;
    out->x = (s32) (((s64) x * m[0].x + (s64) y * m[1].x + (s64) z * m[2].x) >> FX_FRAC_BITS);
    out->y = (s32) (((s64) x * m[0].y + (s64) y * m[1].y + (s64) z * m[2].y) >> FX_FRAC_BITS);
    out->z = (s32) (((s64) x * m[0].z + (s64) y * m[1].z + (s64) z * m[2].z) >> FX_FRAC_BITS);
}

/* Recomputes the vector at obj+0x60 by rotating a weight vector through the object's rotation
 * matrix (refreshed first if its rotation is dirty). The record value (byte << 8) goes on the
 * third row when useThirdRow != 0, otherwise on the first row; the other two rows use
 * DS_GLOBAL(s32, data_020ff9a8). Afterwards an optional record byte (flag bit 1 at record +6, amount at +2) is
 * added to the result's y in whole units, record +1 is stored at obj+0x1C6, and record +4 is
 * passed to func_020b95bc unless it is NO_RECORD_VALUE. */
void func_02018ad8(ds_ptr obj, s32 useThirdRow) {
    s32 recordTerm;
    V3 weights;

    recordTerm = DS_PTR(u8, DS_ADDR(data_020f4d10))[DS_FIELD_R(u8, obj, 0x1C3) * RECORD_SIZE] << 8;
    if (useThirdRow != 0) {
        if (DS_FIELD_R(u8, obj, 0xD0) != 0) { /* rotation dirty: mark matrix dirty, rebuild */
            DS_FIELD_W(u8, obj, 0xD1, 1);
            DS_FIELD_W(u8, obj, 0xD0, 0);
            func_01ffa6f8(obj + 0x8C, obj + 0xC8);
        }
        weights.x = DS_GLOBAL(s32, data_020ff9a8);
        weights.y = DS_GLOBAL(s32, data_020ff9a8);
        weights.z = recordTerm;
        mult_vec33(&weights, DS_PTR(V3, obj + 0x8C), DS_PTR(V3, obj + 0x60));
    } else {
        if (DS_FIELD_R(u8, obj, 0xD0) != 0) {
            DS_FIELD_W(u8, obj, 0xD1, 1);
            DS_FIELD_W(u8, obj, 0xD0, 0);
            func_01ffa6f8(obj + 0x8C, obj + 0xC8);
        }
        weights.x = recordTerm;
        weights.y = DS_GLOBAL(s32, data_020ff9a8);
        weights.z = DS_GLOBAL(s32, data_020ff9a8);
        mult_vec33(&weights, DS_PTR(V3, obj + 0x8C), DS_PTR(V3, obj + 0x60));
    }
    if (DS_PTR(u8, DS_ADDR(data_020f4d16))[DS_FIELD_R(u8, obj, 0x1C3) * RECORD_SIZE] & 2) {
        DS_FIELD_R(s32, obj, 0x64) += DS_PTR(u8, DS_ADDR(data_020f4d12))[DS_FIELD_R(u8, obj, 0x1C3) * RECORD_SIZE] << FX_FRAC_BITS;
    }
    DS_FIELD_W(u16, obj, 0x1C6, DS_PTR(u8, DS_ADDR(data_020f4d11))[DS_FIELD_R(u8, obj, 0x1C3) * RECORD_SIZE]);
    if (DS_PTR(u8, DS_ADDR(data_020f4d14))[DS_FIELD_R(u8, obj, 0x1C3) * RECORD_SIZE] != NO_RECORD_VALUE) {
        func_020b95bc(DS_PTR(u8, DS_ADDR(data_020f4d14))[DS_FIELD_R(u8, obj, 0x1C3) * RECORD_SIZE], obj);
    }
}
