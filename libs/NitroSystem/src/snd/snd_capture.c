// Capture effect: worker thread, volume fade and stop/sleep handling.
// Keep the whole capture state: the thread setup that uses part of it is not linked into DQ VI.
#pragma define_section sdk_state ".data" ".bss.keep" ".rodata" RW
#include "snd_internal.h"

#pragma thumb on

typedef struct UnkSndFader {
    /* 0x00 */ s32 origin;
    /* 0x04 */ s32 target;
    /* 0x08 */ s32 counter;
    /* 0x0C */ s32 frames;
} UnkSndFader;

typedef void (*UnkCaptureCallback)(void* buf0, void* buf1, u32 size, int format, void* arg);

typedef struct UnkSndCapture {
    /* 0x00 */ BOOL active;
    /* 0x04 */ int type;
    /* 0x08 */ int format;
    /* 0x0C */ void* buf0;
    /* 0x10 */ void* buf1;
    /* 0x14 */ u32 bufSize;
    /* 0x18 */ u32 unk_18;
    /* 0x1C */ u32 unk_1c;
    /* 0x20 */ u32 lockedChBitMask;
    /* 0x24 */ u32 chBitMask;
    /* 0x28 */ u32 capBitMask;
    /* 0x2C */ int alarmNo;
    /* 0x30 */ u32 unk_30;
    /* 0x34 */ UnkCaptureCallback callback;
    /* 0x38 */ void* arg;
    /* 0x3C */ UnkSndFader fader;
    /* 0x4C */ BOOL stopAfterFade;
    /* 0x50 */ int volume;
} UnkSndCapture;

typedef struct UnkSndCaptureMsg {
    /* 0x00 */ UnkSndCapture* capture;
    /* 0x04 */ u32 size;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ void* buf0;
    /* 0x10 */ void* buf1;
} UnkSndCaptureMsg;

typedef struct UnkMessageQueue {
    /* 0x00 */ u8 unk_00[0x20];
} UnkMessageQueue;

typedef struct UnkSndCaptureUnk {
    /* 0x00 */ u32 unk_00[0x28];
} UnkSndCaptureUnk;

__declspec(sdk_state) BOOL             data_020ac514;        // capture thread created
__declspec(sdk_state) u32              data_020ac518;
__declspec(sdk_state) UnkMessageQueue  data_020ac51c;        // capture message queue
__declspec(sdk_state) void*            data_020ac53c[8];     // capture messages
__declspec(sdk_state) UnkSndCapture    data_020ac55c;        // capture state
__declspec(sdk_state) UnkSndCaptureUnk data_020ac5b0;        // used only by code that is not linked into the ROM
__declspec(sdk_state) OSThread         data_020ac650;        // capture thread
__declspec(sdk_state) u8               data_020ac710[0x400]; // capture thread stack

// Uses data_020ac5b0 like the library code that is not linked into the ROM (keeps it in the pooled .bss,
// between the capture state and the capture thread).
static void unkfunc_unused_25(void) {
    data_020ac5b0.unk_00[0] = 0;
}

void OS_WakeupThreadDirect(void* thread);
s32  func_0201d6e8(UnkSndFader* fader);
void func_0201d708(UnkSndFader* fader);
BOOL func_0201d718(UnkSndFader* fader);

void func_0201b420(void);
void func_0207c084(void* arg);

void func_0207be8c(u32 prio) {
    if (data_020ac514) {
        return;
    }

    data_020ac518 = 0;
    func_020913b8(&data_020ac51c, data_020ac53c, 8);
    func_02090f54(&data_020ac650, func_0207c084, NULL, data_020ac710 + sizeof(data_020ac710), sizeof(data_020ac710), prio);
    data_020ac514 = TRUE;
    OS_WakeupThreadDirect(&data_020ac650);
}

void func_0201b3b8(void) {
    data_020ac514 = FALSE;
    data_020ac55c.active = FALSE;
}

void func_0201b3c8(void) {
    UnkSndCapture* capture = &data_020ac55c;
    UnkSndFader* fader;
    int volume;

    if (!data_020ac55c.active) {
        return;
    }
    if (capture->type != 0) {
        return;
    }

    fader = &capture->fader;
    func_0201d708(fader);

    if (capture->stopAfterFade && func_0201d718(fader)) {
        func_0201b420();
        return;
    }

    volume = func_0201d6e8(fader) >> 8;
    if (volume == capture->volume) {
        return;
    }

    SND_SetChannelVolume(capture->chBitMask, volume, 0);
    capture->volume = volume;
}

void func_0201b420(void) {
    UnkSndCapture* capture = &data_020ac55c;
    BOOL hasAlarm;

    if (!data_020ac55c.active) {
        return;
    }

    hasAlarm = capture->alarmNo >= 0;
    func_02010534(capture->chBitMask, capture->capBitMask, hasAlarm ? 1 << capture->alarmNo : 0, 0);

    if (hasAlarm) {
        u32 tag = func_02010a28();
        func_020108d0(1);
        func_020109e4(tag);

        while (func_02091428(&data_020ac51c, NULL, 0)) {
        }
    }

    if (capture->capBitMask != 0) {
        func_0201a94c(capture->capBitMask);
    }
    if (capture->lockedChBitMask != 0) {
        func_0201a930(capture->lockedChBitMask);
    }
    if (hasAlarm) {
        func_0201a988(capture->alarmNo);
    }
    if (capture->type == 1) {
        func_02010674(0, 0, 0, 0);
    }

    capture->active = FALSE;
}

void func_0201b4bc(void) {
    UnkSndCapture* capture = &data_020ac55c;
    u32 tag;

    if (!data_020ac55c.active) {
        return;
    }

    func_02010534(capture->chBitMask, capture->capBitMask, capture->alarmNo >= 0 ? 1 << capture->alarmNo : 0, 0);

    tag = func_02010a28();
    func_020108d0(1);
    func_020109e4(tag);
}

void func_0201b500(void) {
    UnkSndCapture* capture = &data_020ac55c;

    if (!data_020ac55c.active) {
        return;
    }

    capture->unk_1c = 0;
    func_0200f74c(0, capture->buf0, capture->bufSize);
    func_0200f74c(0, capture->buf1, capture->bufSize);
    DC_PurgeRange(capture->buf0, capture->bufSize);
    DC_PurgeRange(capture->buf1, capture->bufSize);

    func_02010518(capture->chBitMask, capture->capBitMask, capture->alarmNo >= 0 ? 1 << capture->alarmNo : 0, 0);
}

void func_0207c084(void* arg) {
    void* msg;

    while (TRUE) {
        UnkSndCaptureMsg* info;
        UnkSndCapture* capture;

        func_02091428(&data_020ac51c, &msg, 1);
        info = msg;
        if (info == NULL) {
            break;
        }

        DC_InvalidateRange(info->buf0, info->size);
        DC_InvalidateRange(info->buf1, info->size);

        capture = info->capture;
        capture->callback(info->buf0, info->buf1, info->size, capture->format, capture->arg);
    }
}
