#include "../sdk_internal.h"
#include "rtc_internal.h"

#pragma thumb on

typedef void (*UnkRtcCallback)(s32 result, void* arg);
typedef void (*UnkRtcInterruptCallback)(void);

/* raw RTC data the ARM7 leaves in the shared work area (0x027FFDE8) */
typedef union UnkRtcRawData {
    struct {
        struct {
            u32 year : 8;
            u32 month : 5;
            u32 : 3;
            u32 day : 6;
            u32 : 10;
        } date;
        struct {
            u32 hour : 6;
            u32 : 2;
            u32 minute : 7;
            u32 : 1;
            u32 second : 7;
            u32 : 9;
        } time;
    } t;
    struct {
        u16 unk_00;
        struct {
            u16 intrMode : 4;
            u16 : 2;
            u16 intr2 : 1;
            u16 : 9;
        } status2;
        struct {
            u32 week : 3;
            u32 : 4;
            u32 weekEnable : 1;
            u32 hour : 6;
            u32 : 1;
            u32 hourEnable : 1;
            u32 minute : 7;
            u32 minuteEnable : 1;
            u32 : 8;
        } alarm;
    } a;
} UnkRtcRawData;

#define RTC_RAW (*(UnkRtcRawData*)0x027FFDE8)

typedef struct UnkRtcAlarmParam {
    u32 week;
    u32 hour;
    u32 minute;
    u32 enable;
} UnkRtcAlarmParam;

typedef struct UnkRtcWork {
    /* 0x00 */ u32                     unk_00[2]; /* not used by this code */
    /* 0x08 */ vu32                    lock;
    /* 0x0C */ UnkRtcCallback          callback;
    /* 0x10 */ void*                   buffer[2];
    /* 0x18 */ void*                   callbackArg;
    /* 0x1C */ u32                     sequence;
    /* 0x20 */ u32                     index;
    /* 0x24 */ UnkRtcInterruptCallback interrupt;
    /* 0x28 */ s32                     commonResult;
} UnkRtcWork;

static u16        data_020a4074;
static UnkRtcWork data_020a4078;

static void func_02010064(u32 tag, u32 data, BOOL err);
static u32  func_02010380(u32 bcd);
static void func_020103c8(s32 result, void* arg);
static void func_020103d4(void);

void func_0200ffb8(void) {
    if (data_020a4074) {
        return;
    }
    data_020a4074 = 1;
    data_020a4078.lock      = 0;
    data_020a4078.callback  = NULL;
    data_020a4078.interrupt = NULL;
    data_020a4078.buffer[0] = NULL;
    data_020a4078.buffer[1] = NULL;
    func_0209049c();
    while (!func_0209059c(5, 1)) {
    }
    func_02090550(5, func_02010064);
}

s32 func_0200fff8(RTCTime* time, UnkRtcCallback callback, void* arg) {
    u32 enabled = OS_DisableIRQ();

    if (data_020a4078.lock != 0) {
        OS_RestoreIRQ(enabled);
        return 1;
    }
    data_020a4078.lock = 1;
    OS_RestoreIRQ(enabled);

    data_020a4078.sequence    = 1;
    data_020a4078.index       = 0;
    data_020a4078.buffer[0]   = time;
    data_020a4078.callback    = callback;
    data_020a4078.callbackArg = arg;
    if (func_020103ec()) {
        return 0;
    }
    return 3;
}

s32 func_02010040(RTCTime* time) {
    data_020a4078.commonResult = func_0200fff8(time, func_020103c8, NULL);
    if (data_020a4078.commonResult == 0) {
        func_020103d4();
    }
    return data_020a4078.commonResult;
}

static void func_02010064(u32 tag, u32 data, BOOL err) {
#pragma unused(tag)
    s32 result;
    u8  status;
    u8  command;

    if (err) {
        if (data_020a4078.index != 0) {
            data_020a4078.index = 0;
        }
        if (data_020a4078.lock != 0) {
            data_020a4078.lock = 0;
        }
        if (data_020a4078.callback != NULL) {
            UnkRtcCallback callback = data_020a4078.callback;
            data_020a4078.callback  = NULL;
            callback(6, data_020a4078.callbackArg);
        }
        return;
    }

    status  = (u8)data;
    command = (u8)((data & 0x7F00) >> 8);
    if (command == 0x30) {
        if (data_020a4078.interrupt != NULL) {
            data_020a4078.interrupt();
        }
        return;
    }

    if (status == 0) {
        result = 0;
        switch (data_020a4078.sequence) {
        case 0: {
            RTCDate* date = (RTCDate*)data_020a4078.buffer[0];
            date->year    = func_02010380(RTC_RAW.t.date.year);
            date->month   = func_02010380(RTC_RAW.t.date.month);
            date->day     = func_02010380(RTC_RAW.t.date.day);
            date->unk     = func_02010424(date);
        } break;
        case 1: {
            RTCTime* time = (RTCTime*)data_020a4078.buffer[0];
            time->hour    = func_02010380(RTC_RAW.t.time.hour);
            time->minute  = func_02010380(RTC_RAW.t.time.minute);
            time->second  = func_02010380(RTC_RAW.t.time.second);
        } break;
        case 2: {
            RTCDate* date = (RTCDate*)data_020a4078.buffer[0];
            RTCTime* time;
            date->year   = func_02010380(RTC_RAW.t.date.year);
            date->month  = func_02010380(RTC_RAW.t.date.month);
            date->day    = func_02010380(RTC_RAW.t.date.day);
            date->unk    = func_02010424(date);
            time         = (RTCTime*)data_020a4078.buffer[1];
            time->hour   = func_02010380(RTC_RAW.t.time.hour);
            time->minute = func_02010380(RTC_RAW.t.time.minute);
            time->second = func_02010380(RTC_RAW.t.time.second);
        } break;
        case 3:
        case 4:
        case 5:
            break;
        case 6:
        {
            u32* enable = (u32*)data_020a4078.buffer[0];
            if (RTC_RAW.a.status2.intrMode == 4) {
                *enable = 1;
            } else {
                *enable = 0;
            }
        } break;
        case 7:
        {
            u32* enable = (u32*)data_020a4078.buffer[0];
            if (RTC_RAW.a.status2.intr2) {
                *enable = 1;
            } else {
                *enable = 0;
            }
        } break;
        case 8: {
            UnkRtcAlarmParam* param = (UnkRtcAlarmParam*)data_020a4078.buffer[0];
            param->week   = RTC_RAW.a.alarm.week;
            param->hour   = func_02010380(RTC_RAW.a.alarm.hour);
            param->minute = func_02010380(RTC_RAW.a.alarm.minute);
            param->enable = 0;
            if (RTC_RAW.a.alarm.weekEnable) {
                param->enable += 1;
            }
            if (RTC_RAW.a.alarm.hourEnable) {
                param->enable += 2;
            }
            if (RTC_RAW.a.alarm.minuteEnable) {
                param->enable += 4;
            }
        } break;
        case 9:
            if (data_020a4078.index == 0) {
                if (*(u32*)data_020a4078.buffer[0] == 1) {
                    if (RTC_RAW.a.status2.intrMode != 4) {
                        data_020a4078.index++;
                        RTC_RAW.a.status2.intrMode = 4;
                        if (!func_020103f8()) {
                            data_020a4078.index = 0;
                            result              = 3;
                        }
                    }
                } else {
                    if (RTC_RAW.a.status2.intrMode != 0) {
                        data_020a4078.index++;
                        RTC_RAW.a.status2.intrMode = 0;
                        if (!func_020103f8()) {
                            data_020a4078.index = 0;
                            result              = 3;
                        }
                    }
                }
            } else {
                data_020a4078.index = 0;
            }
            break;
        case 10:
            if (data_020a4078.index == 0) {
                if (*(u32*)data_020a4078.buffer[0] == 1) {
                    if (!RTC_RAW.a.status2.intr2) {
                        data_020a4078.index++;
                        RTC_RAW.a.status2.intr2 = 1;
                        if (!func_020103f8()) {
                            data_020a4078.index = 0;
                            result              = 3;
                        }
                    }
                } else {
                    if (RTC_RAW.a.status2.intr2) {
                        data_020a4078.index++;
                        RTC_RAW.a.status2.intr2 = 0;
                        if (!func_020103f8()) {
                            data_020a4078.index = 0;
                            result              = 3;
                        }
                    }
                }
            } else {
                data_020a4078.index = 0;
            }
            break;
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            result              = 4;
            data_020a4078.index = 0;
            break;
        }
    } else {
        data_020a4078.index = 0;
        switch (status) {
        case 1:
            result = 4;
            break;
        case 2:
            result = 5;
            break;
        case 3:
            result = 1;
            break;
        case 4:
        default:
            result = 6;
            break;
        }
    }

    if (data_020a4078.index == 0) {
        if (data_020a4078.lock != 0) {
            data_020a4078.lock = 0;
        }
        if (data_020a4078.callback != NULL) {
            UnkRtcCallback callback = data_020a4078.callback;
            data_020a4078.callback  = NULL;
            callback(result, data_020a4078.callbackArg);
        }
    }
}

static u32 func_02010380(u32 bcd) {
    u32 hex = 0;
    s32 i;
    u32 mul;

    for (i = 0; i < 8; i++) {
        if (((bcd >> (i * 4)) & 0xF) >= 10) {
            return 0;
        }
    }
    for (i = 0, mul = 1; i < 8; i++, mul *= 10) {
        hex += ((bcd >> (i * 4)) & 0xF) * mul;
    }
    return hex;
}

static void func_020103c8(s32 result, void* arg) {
#pragma unused(arg)
    data_020a4078.commonResult = result;
}

/* hand-written: spins on the lock word through r12 */
#pragma thumb off
// clang-format off
static asm void func_020103d4(void) {
    ldr r12, =data_020a4078.lock
@loop:
    ldr r0, [r12]
    cmp r0, #1
    beq @loop
    bx lr
}
// clang-format on
