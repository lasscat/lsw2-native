/* Converted from lsw2-cpp (func_02096828) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02096828(ds_ptr factory, ds_vec3 v1, ds_vec3 v2, u32 type, u8 a, u8 b) {
    ds_ptr obj;

    switch (type) {
        case 1u:
            obj = func_0205e80c(0x30u, 0u, 4);
            if (obj != 0) {
                obj = func_02096b78(obj);
            }
            break;
        case 2u:
            obj = func_0205e80c(0x34u, 0u, 4);
            if (obj != 0) {
                obj = func_020974b4(obj);
            }
            break;
        case 3u:
            obj = func_0205e80c(0x40u, 0u, 4);
            if (obj != 0) {
                obj = func_02097524(obj);
            }
            break;
        case 4u:
            obj = func_0205e80c(0x34u, 0u, 4);
            if (obj != 0) {
                obj = func_02097590(obj);
            }
            break;
        case 5u:
            obj = func_0205e80c(0x3Cu, 0u, 4);
            if (obj != 0) {
                obj = func_02097640(obj);
            }
            break;
        case 6u:
            obj = func_0205e80c(0x40u, 0u, 4);
            if (obj != 0) {
                obj = func_02097b28(obj);
            }
            break;
        case 7u:
            obj = func_0205e80c(0x40u, 0u, 4);
            if (obj != 0) {
                obj = func_020982a0(obj);
            }
            break;
        case 8u:
            obj = func_0205e80c(0x3Cu, 0u, 4);
            if (obj != 0) {
                obj = func_02096018(obj);
            }
            break;
        case 9u:
            obj = func_0205e80c(0x3Cu, 0u, 4);
            if (obj != 0) {
                obj = func_02098344(obj);
            }
            break;
        case 10u:
            obj = func_0205e80c(0x3Cu, 0u, 4);
            if (obj != 0) {
                obj = func_02097944(obj);
            }
            break;
        case 11u:
            obj = func_0205e80c(0x30u, 0u, 4);
            if (obj != 0) {
                obj = func_02098240(obj);
            }
            break;
        case 12u:
            obj = func_0205e80c(0x34u, 0u, 4);
            if (obj != 0) {
                obj = func_020981ac(obj);
            }
            break;
        default:
            obj = func_0205e80c(0x2Cu, 0u, 4);
            if (obj != 0) {
                func_020962e8(obj);
            }
            break;
    }

    if (obj != 0) {
        DS_FIELD_W(u8, obj, 0x1C, (u8)type);
        DS_FIELD_W(s32, obj, 0x04, v1.x);
        DS_FIELD_W(s32, obj, 0x08, v1.y);
        DS_FIELD_W(s32, obj, 0x0C, v1.z);
        DS_FIELD_W(s32, obj, 0x10, v2.x);
        DS_FIELD_W(s32, obj, 0x14, v2.y);
        DS_FIELD_W(s32, obj, 0x18, v2.z);
        DS_FIELD_W(u8, obj, 0x21, b);
        DS_FIELD_W(u8, obj, 0x20, a);
        DS_VCALL(factory, 0x08u, void (*)(ds_ptr, ds_ptr), factory, obj);
    }

    return obj;
}
