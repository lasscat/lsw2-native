/* Converted from lsw2-cpp (func_020463c4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020463c4 (140 bytes).
 *
 * State machine of a request object: state 0 arms the request, state 1
 * sends the request when the child is in the expected mode.
 */
/* Twelve byte aggregate, passed by value. */
typedef struct {
    u32 a;
    u32 b;
    u32 c;} UnkTriple;

void func_020463c4(ds_ptr arg0) {
    switch (DS_FIELD_R(u8, arg0, 0xD)) {
        case 0:
            DS_FIELD_W(u8, arg0, 0xD, 1);
            break;
        case 1:
            if (DS_FIELD_R(u16, DS_FIELD_R(u32, arg0, 0x10) + 0x100, 0x82) == 0x47) {
                UnkTriple temp_r1 = *(UnkTriple *) (DS_FIELD_R(u32, DS_FIELD_R(u32, arg0, 0x10), 0x34) + 4);
                func_02006b74(DS_FIELD_R(u32, arg0, 4), temp_r1);
                func_02018200(DS_FIELD_R(u32, arg0, 4), DS_FIELD_R(u32, arg0, 0x10), 0);
            }
            if (((u32) (DS_FIELD_R(u16, DS_FIELD_R(u32, arg0, 4) + 0x100, 0x4E) << 0x1E) >> 0x1F) == 1) {
                DS_FIELD_R(u8, arg0, 0xC) |= 1;
            }
            break;
    }
}
