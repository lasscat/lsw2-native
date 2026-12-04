/* Converted from lsw2-cpp (func_01ffc438) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Spin until the pending asynchronous display-list send has completed
 * (0x01ffc438; cleared by DMA-done callback func_01ffc450).
 */
void func_01ffc438(void) {
    while (*DS_PTR(volatile s32, DS_ADDR(data_027e0e78)) != 0) {
    }
}
