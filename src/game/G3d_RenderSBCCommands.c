/* Converted from lsw2-cpp (G3d_RenderSBCCommands) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct RS RS;
typedef void (*SbcFunc)(RS *rs, u32 opt);

typedef struct RS {
    ds_ptr c; /* 0x00 */
    ds_ptr pRenderObj; /* 0x04 */
    u32 flag;       /* 0x08 */} RS;

enum {
    RSFLAG_END   = 0x20, /* set by the slot-1 handler func_01ffb680 */
    RSFLAG_SKIP  = 0x40,
    SBC_OP_MASK  = 0x1f,
    SBC_OPT_MASK = 0xe0,
};

/*
 * SBC (structure byte code) interpreter loop: clears the skip flag, reads the
 * current command byte, and dispatches its low 5 bits through the SBC command
 * table (DS_ADDR(data_02101498)), passing the high 3 bits as the option. Repeats until
 * a handler sets the end flag (0x20).
 */
void G3d_RenderSBCCommands(ds_ptr rs_va) {
    RS *rs = (rs_va != 0u) ? DS_PTR(RS, rs_va) : NULL;
    do {
        u8 cmd;
        rs->flag &= ~RSFLAG_SKIP;
        cmd = *rs->c;
        DS_ADDR(data_02101498)[cmd & SBC_OP_MASK](rs, cmd & SBC_OPT_MASK);
    } while (!(rs->flag & RSFLAG_END));
}
