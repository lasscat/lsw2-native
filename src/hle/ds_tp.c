#include "ds_compat.h"
#include "ds_tp.h"
#include "game_protos.h"

#include <string.h>

enum {
    TP_USER_INFO = 0x027ffc80u,
    TP_ARM7_SAMPLE = 0x027fffaa,
    TP_REQUEST_SAMPLE = 0,
    TP_REQUEST_AUTO_START = 1,
    TP_AUTO_SAMPLE = 0x10,
    TP_FIFO_ERROR = 4,
    TP_FIFO_END = 0x01000000,
    TP_FRAME_LINES = 263
};

typedef struct TpData {
    u16 x, y, touch, validity;
} TpData;

typedef struct TpCalibrateParam {
    s16 x_origin, y_origin, x_dot_size, y_dot_size;
} TpCalibrateParam;

typedef struct TpAxis {
    s32 origin;
    s32 dot_size;
    s32 reciprocal;
} TpAxis;

typedef struct TpWork {
    u16 initialized;
    u16 reserved;
    ds_ptr callback;
    TpData sample;
    u16 index;
    u16 frequency;
    ds_ptr buffer;
    u16 size;
    TpAxis x, y;
    u16 calibrated;
    u16 state;
    u16 errors;
    u16 busy;
} TpWork;

DS_STATIC_ASSERT(sizeof(TpData) == 8, "TPData size");
DS_STATIC_ASSERT(sizeof(TpCalibrateParam) == 8, "TPCalibrateParam size");
DS_STATIC_ASSERT(offsetof(TpWork, x) == 0x1c, "TP calibration offset");
DS_STATIC_ASSERT(offsetof(TpWork, busy) == 0x3a, "TP busy offset");

static u16 first_sample_line;

static TpWork *touch_work(void) {
    return DS_PTR(TpWork, DS_ADDR(data_02117450));
}

static s64 floor_shift(s64 value, unsigned shift) {
    s64 scale = (s64)1 << shift;
    return value >= 0 ? value / scale : -((-value + scale - 1) / scale);
}

void ds_tp_set_raw(u16 x, u16 y, int down, u16 validity) {
    u32 word = down ? ((u32)x & 0xfffu) | (((u32)y & 0xfffu) << 12) |
                       (1u << 24) | (((u32)validity & 3u) << 25)
                    : 3u << 25;
    DS_FIELD_W(u16, TP_ARM7_SAMPLE, 0, (u16)word);
    DS_FIELD_W(u16, TP_ARM7_SAMPLE, 2, (u16)(word >> 16));
}

void ds_tp_reset(void) {
    first_sample_line = 0;
    ds_tp_set_raw(0, 0, 0, 3);
}

static TpData read_sample(void) {
    u32 word = DS_FIELD_R(u16, TP_ARM7_SAMPLE, 0) |
               ((u32)DS_FIELD_R(u16, TP_ARM7_SAMPLE, 2) << 16);
    return (TpData){ (u16)(word & 0xfffu), (u16)(word >> 12 & 0xfffu),
                     (u16)(word >> 24 & 1u), (u16)(word >> 25 & 3u) };
}

static void notify(const TpWork *work, u32 command, u8 result, u16 index) {
    if (work->callback) {
        DS_ICALL(work->callback, void (*)(u32, u8, u16), command, result, index);
    }
}

void TPi_TpCallback(u32 tag, u32 data, s32 error) {
    DS_UNUSED(tag);
    TpWork *work = touch_work();
    u32 command = data >> 8 & 0x7fu;
    u16 mask = command < 16 ? (u16)(1u << command) : 0;
    if (error) {
        work->errors |= mask;
        notify(work, command, TP_FIFO_ERROR, 0);
        return;
    }
    if (command == TP_AUTO_SAMPLE) {
        if (work->state == 2 && work->size && work->buffer) {
            work->index = (u16)((work->index + 1u) % work->size);
            DS_PTR(TpData, work->buffer)[work->index] = read_sample();
            notify(work, command, 0, (u8)work->index);
        }
        return;
    }
    if (!(data & TP_FIFO_END)) {
        return;
    }

    u8 result = (u8)data;
    if (result == 0) {
        if (command == TP_REQUEST_SAMPLE) {
            work->sample = read_sample();
            work->state = 0;
        } else if (command == TP_REQUEST_AUTO_START) {
            work->state = 2;
        } else if (command == 2) {
            work->state = 0;
        }
    } else if (result >= 2 && result <= 4) {
        work->errors |= mask;
        result--;
    } else {
        DS_ICALL0(DS_ADDR(OS_Terminate), void (*)(void));
        return;
    }
    work->busy &= (u16)~mask;
    notify(work, command, result, 0);
}

static void complete_request(u32 command) {
    TPi_TpCallback(6, TP_FIFO_END | ((command | 0x80u) << 8), 0);
}

void TP_Init(void) {
    TpWork *work = touch_work();
    if (!work->initialized) {
        *work = (TpWork){ .initialized = 1, .sample = { 0, 0, 0, 3 } };
    }
}

static int calc_axis(s16 *origin, s16 *dot_size, u16 raw1, u16 raw2, u8 px1, u8 px2, u16 limit) {
    if (raw1 >= 4096 || raw2 >= 4096 || px1 >= limit || px2 >= limit ||
        raw1 == raw2 || px1 == px2) {
        return 0;
    }
    s32 size = ((s32)raw1 - raw2) * 256 / ((s32)px1 - px2);
    if (size < INT16_MIN || size > INT16_MAX) {
        return 0;
    }
    *dot_size = (s16)size;
    *origin = (s16)floor_shift(((s32)raw1 + raw2) * 256 - ((s32)px1 + px2) * size, 7);
    return 1;
}

s32 TP_GetUserInfo(ds_ptr param) {
    if (param) {
        TpCalibrateParam cal;
        if (!calc_axis(&cal.x_origin, &cal.x_dot_size, DS_FIELD_R(u16, TP_USER_INFO, 0x58),
                       DS_FIELD_R(u16, TP_USER_INFO, 0x5e), DS_FIELD_R(u8, TP_USER_INFO, 0x5c),
                       DS_FIELD_R(u8, TP_USER_INFO, 0x62), 256) ||
            !calc_axis(&cal.y_origin, &cal.y_dot_size, DS_FIELD_R(u16, TP_USER_INFO, 0x5a),
                       DS_FIELD_R(u16, TP_USER_INFO, 0x60), DS_FIELD_R(u8, TP_USER_INFO, 0x5d),
                       DS_FIELD_R(u8, TP_USER_INFO, 0x63), 192)) {
            cal = (TpCalibrateParam){0};
        }
        *DS_PTR(TpCalibrateParam, param) = cal;
    }
    return 1;
}

/* TP_SetCalibrateParam */
void func_020d33bc(ds_ptr param) {
    TpWork *work = touch_work();
    if (!param) {
        work->calibrated = 0;
        return;
    }
    const TpCalibrateParam *cal = DS_PTR(TpCalibrateParam, param);
    work->x = cal->x_dot_size ? (TpAxis){ cal->x_origin, cal->x_dot_size,
                                       0x10000000 / cal->x_dot_size } : (TpAxis){0};
    work->y = cal->y_dot_size ? (TpAxis){ cal->y_origin, cal->y_dot_size,
                                       0x10000000 / cal->y_dot_size } : (TpAxis){0};
    work->calibrated = 1;
}

void TP_RequestSamplingAsync(void) {
    TpWork *work = touch_work();
    work->errors &= (u16)~1u;
    work->busy |= 1;
}

void TP_RequestAutoSamplingStartAsync(s32 vcount, s32 frequency, ds_ptr buffer, u32 size) {
    TpWork *work = touch_work();
    if (!buffer || size == 0 || size > UINT16_MAX ||
        vcount < 0 || vcount >= TP_FRAME_LINES || frequency < 1 || frequency > 16) {
        work->errors |= 2;
        notify(work, TP_REQUEST_AUTO_START, TP_FIFO_ERROR, 0);
        return;
    }
    first_sample_line = (u16)vcount;
    work->buffer = buffer;
    work->size = (u16)size;
    work->index = 0;
    work->frequency = (u16)frequency;
    TpData *samples = DS_PTR(TpData, buffer);
    for (u32 i = 0; i < size; i++) {
        samples[i].touch = 0;
    }
    work->errors &= (u16)~2u;
    work->busy |= 2;
}

void TP_WaitBusy(s32 mask) {
    TpWork *work = touch_work();
    if (work->busy & (u32)mask & 1u) {
        complete_request(TP_REQUEST_SAMPLE);
    }
    if (work->busy & (u32)mask & 2u) {
        complete_request(TP_REQUEST_AUTO_START);
    }
}

s32 TP_WaitRawResult(ds_ptr result) {
    TP_WaitBusy(1);
    if (!result || (touch_work()->errors & 1u)) {
        return 1;
    }
    *DS_PTR(TpData, result) = touch_work()->sample;
    return 0;
}

void ds_tp_scanline(u16 line) {
    TP_WaitBusy(3);
    const TpWork *work = touch_work();
    if (work->state != 2) {
        return;
    }
    for (u32 i = 0; i < work->frequency; i++) {
        if (line == (first_sample_line + i * TP_FRAME_LINES / work->frequency) % TP_FRAME_LINES) {
            TPi_TpCallback(6, TP_AUTO_SAMPLE << 8, 0);
            break;
        }
    }
}

/* TP_GetLatestIndexInAuto */
u16 func_020d36c0(void) {
    return touch_work()->index;
}

static u16 calibrated_coordinate(u16 raw, TpAxis axis, u16 max) {
    s16 px = (s16)floor_shift((s64)axis.reciprocal * ((s32)raw * 4 - axis.origin), 22);
    if (px < 0) {
        return 0;
    }
    return px > max ? max : (u16)px;
}

/* TP_GetCalibratedPoint */
void func_020d38bc(ds_ptr dst, ds_ptr src) {
    const TpWork *work = touch_work();
    TpData sample = *DS_PTR(TpData, src);
    if (work->calibrated) {
        sample.x = sample.touch ? calibrated_coordinate(sample.x, work->x, 255) : 0;
        sample.y = sample.touch ? calibrated_coordinate(sample.y, work->y, 191) : 0;
    }
    *DS_PTR(TpData, dst) = sample;
}

/* TP_CheckError */
s32 func_020d39f4(s32 mask) {
    return touch_work()->errors & mask;
}
