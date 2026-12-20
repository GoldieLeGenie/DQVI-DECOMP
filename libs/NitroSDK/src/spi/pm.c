#include "../sdk_internal.h"

#pragma thumb on

/* DQ VI: newer PM library than DQ V (no register reads or mutex, LED/backlight commands sent as two words,
   sleep request sent with a synchronous retry) */

typedef void (*PMCallback)(u32 result, void* arg);
typedef void (*PMSleepCallback)(void* arg);
typedef void (*PMiWaitBusyMethod)(void);

typedef struct PMSleepCallbackInfo {
    PMSleepCallback func;
    void* arg;
    struct PMSleepCallbackInfo* next;
} PMSleepCallbackInfo;

typedef struct PMiWork {
    u16 initialized;                // 0x00
    u16 unk_02;
    u32 lcdOffCount;                // 0x04 VBlank count when the LCD was switched off
    u32 lcdOnCount;                 // 0x08
    vu32 wakeUp;                    // 0x0c set by notification 0x63
    u32 ampState;                   // 0x10 amp state restored when the LCD is switched on
    PMSleepCallbackInfo* postList;  // 0x14 post-sleep callback list
    PMSleepCallbackInfo* preList;   // 0x18 pre-sleep callback list
    vu32 lock;                      // 0x1c
    PMCallback callback;            // 0x20
    void* callbackArg;              // 0x24
    u16* buffer;                    // 0x28 result of command 0x61
    u8 unk_2c[0x40 - 0x2c];
} PMiWork;

PMiWork PMi_Work;

#define VBLANK_COUNT (*(vu32*)0x027ffc3c)
#define REG_POWCNT   (*(vu16*)0x04000304)
#define REG_IME_     (*(vu16*)0x04000208)
#define PM_BUSY_WAIT 0xa3a47 /* HW_CPU_CLOCK_ARM9 / 100 */

u32 OS_GetCPUMode(void);
void OS_Wait(void);
void WaitByLoop(s32 count);
void func_0200f40c(void);

void PMi_WaitBusy(void);
void PMi_WaitBusyIrqDisabled(void);
void PMi_WaitBusyAnyMode(void);

PMiWaitBusyMethod PMi_WaitBusyFunc = PMi_WaitBusy;

void PMi_CommonCallback(u32 tag, u32 data, BOOL err);
void PMi_SendPxiData(u32 data);
BOOL PMi_SetLCDPower(u32 sw, u32 led, BOOL skipWait, BOOL isSync);
u32 PMi_SetLED(u32 led);
u32 func_02011d70(void);
BOOL func_02011d5c(u32 sw);
void PMi_ExecuteList(PMSleepCallbackInfo* info);
void PMi_PrepareForPowerOff(void);

BOOL PMi_Lock(void) {
    if (PMi_Work.lock) {
        return FALSE;
    }
    PMi_Work.lock = TRUE;
    return TRUE;
}

void PMi_WaitBusy(void) {
    vu32* lock = &PMi_Work.lock;

    if (PMi_Work.lock) {
        do {
            if (OS_GetCPUMode() == 0x12) {
                PXIi_HandlerRecvFifoNotEmpty();
            }
        } while (*lock);
    }
}

void PMi_WaitBusyIrqDisabled(void) {
    vu32* lock = &PMi_Work.lock;

    if (PMi_Work.lock) {
        do {
            if (OS_GetIRQFlag() == 0x80 || REG_IME_ == 0) {
                PXIi_HandlerRecvFifoNotEmpty();
            }
        } while (*lock);
    }
}

void PMi_WaitBusyAnyMode(void) {
    vu32* lock = &PMi_Work.lock;

    if (PMi_Work.lock) {
        do {
            if (OS_GetIRQFlag() == 0x80 || REG_IME_ == 0 || OS_GetCPUMode() == 0x12) {
                PXIi_HandlerRecvFifoNotEmpty();
            }
        } while (*lock);
    }
}

void PMi_DummyCallback(u32 result, void* arg) {
    if (arg) {
        *(u32*)arg = result;
    }
}

void PMi_CallCallbackAndUnlock(u32 result) {
    PMCallback callback = PMi_Work.callback;
    void* arg = PMi_Work.callbackArg;

    PMi_Work.lock = FALSE;
    if (callback) {
        PMi_Work.callback = NULL;
        callback(result, arg);
    }
}

// PM_Init
void func_020115f8(void) {
    if (PMi_Work.initialized) {
        return;
    }
    PMi_Work.initialized = TRUE;
    PMi_Work.lock = FALSE;
    PMi_Work.callback = NULL;

    func_0209049c();
    while (!func_0209059c(8, 1)) {
        WaitByLoop(100);
    }
    func_02090550(8, PMi_CommonCallback);
    PMi_Work.lcdOffCount = PMi_Work.lcdOnCount = VBLANK_COUNT;
}

void PMi_CommonCallback(u32 tag, u32 data, BOOL err) {
    u16 command = (u16)((data & 0x7f00) >> 8);
    u16 result = (u16)(data & 0xff);

    if (err) {
        PMi_CallCallbackAndUnlock((command == 0x61 || command == 0x62) ? 1 : 2);
        return;
    }

    switch (command) {
    case 0x61:
        if (PMi_Work.buffer) {
            *PMi_Work.buffer = result;
        }
        result = 0;
        break;
    case 0x60:
        result = 0;
        break;
    case 0x62:
        break;
    case 0x63:
        PMi_Work.wakeUp = TRUE;
        break;
    }
    PMi_CallCallbackAndUnlock(result);
}

void PMi_SendPxiDataArraySync(const u32* data, int num) {
    vu32 result;
    u32 enabled;
    int i;

    for (;;) {
        enabled = OS_DisableIRQ();
        if (!PMi_Lock()) {
            OS_RestoreIRQ(enabled);
            continue;
        }
        result = 0xffff0000;
        PMi_Work.callback = (PMCallback)PMi_DummyCallback;
        PMi_Work.callbackArg = (void*)&result;
        for (i = 0; i < num; i++) {
            PMi_SendPxiData(data[i]);
        }
        OS_RestoreIRQ(enabled);

        while (result == 0xffff0000) {
            OS_Delay(PM_BUSY_WAIT);
        }
        if (result == 0) {
            break;
        }
        OS_Delay(PM_BUSY_WAIT);
    }
}

u32 PMi_SendSleepStart(u16 trigger, u16 keyIntrData) {
    u32 command[2];

    command[0] = 0x03006000;
    PMi_SendPxiDataArraySync(command, 1);
    while (PMi_SetLCDPower(0, 2, FALSE, TRUE) != TRUE) {
    }
    command[0] = 0x02006200 | (trigger & 0xff);
    command[1] = 0x01010000 | (keyIntrData & 0xffff);
    PMi_SendPxiDataArraySync(command, 2);
    return 0;
}

u32 PMi_SendCommandAsync(u32 command, u32 data, u16* buffer, PMCallback callback, void* arg) {
    u32 enabled = OS_DisableIRQ();

    if (!PMi_Lock()) {
        OS_RestoreIRQ(enabled);
        return 1;
    }
    PMi_Work.callback = callback;
    PMi_Work.callbackArg = arg;
    PMi_Work.buffer = buffer;
    PMi_SendPxiData(0x02006100 | (command & 0xff));
    PMi_SendPxiData(0x01010000 | (u16)data);
    OS_RestoreIRQ(enabled);
    return 0;
}

u32 PMi_SendCommand(u32 command, u32 data, u16* buffer) {
    u32 syncResult;
    u32 result = PMi_SendCommandAsync(command, data, buffer, PMi_DummyCallback, &syncResult);

    if (result != 0) {
        return result;
    }
    PMi_WaitBusyFunc();
    return syncResult;
}

u32 PMi_SetLEDAsync(u32 led, PMCallback callback, void* arg) {
    u32 command;

    switch (led) {
    case 1:
        command = 1;
        break;
    case 3:
        command = 2;
        break;
    case 2:
        command = 3;
        break;
    default:
        command = 0;
        break;
    }
    if (command != 0) {
        return PMi_SendCommandAsync(command, 0, NULL, callback, arg);
    }
    return 0xffff;
}

u32 PMi_SetLED(u32 led) {
    u32 syncResult;
    u32 result = PMi_SetLEDAsync(led, PMi_DummyCallback, &syncResult);

    if (result != 0) {
        return result;
    }
    PMi_WaitBusyFunc();
    return syncResult;
}

u32 PM_SetBackLightAsync(u32 target, u32 on, PMCallback callback, void* arg) {
    u32 command = 0;

    if (target == 0) {
        if (on == 1) {
            command = 6;
        }
        if (on == 0) {
            command = 7;
        }
    } else if (target == 1) {
        if (on == 1) {
            command = 4;
        }
        if (on == 0) {
            command = 5;
        }
    } else if (target == 2) {
        if (on == 1) {
            command = 8;
        }
        if (on == 0) {
            command = 9;
        }
    }
    if (command != 0) {
        return PMi_SendCommandAsync(command, 0, NULL, callback, arg);
    }
    return 0xffff;
}

u32 PM_SetBackLight(u32 target, u32 on) {
    u32 syncResult;
    u32 result = PM_SetBackLightAsync(target, on, PMi_DummyCallback, &syncResult);

    if (result != 0) {
        return result;
    }
    PMi_WaitBusyFunc();
    return syncResult;
}

u32 PM_ForceToPowerOffAsync(PMCallback callback, void* arg) {
    PMiWaitBusyMethod method = PMi_WaitBusyFunc;

    PMi_WaitBusyFunc = PMi_WaitBusyAnyMode;
    PMi_PrepareForPowerOff();
    PMi_WaitBusyFunc = method;
    return PMi_SendCommandAsync(14, 0, NULL, callback, arg);
}

u32 PMi_ForceToPowerOff(void) {
    u32 syncResult;
    u32 result = PM_ForceToPowerOffAsync(PMi_DummyCallback, &syncResult);

    if (result != 0) {
        return result;
    }
    PMi_WaitBusyFunc = PMi_WaitBusyIrqDisabled;
    PMi_WaitBusyFunc();
    PMi_WaitBusyFunc = PMi_WaitBusy;
    return syncResult;
}

// PM_ForceToPowerOff
u32 func_02011958(void) {
    while (PMi_ForceToPowerOff() != 0) {
        OS_Delay(PM_BUSY_WAIT);
    }
    OS_DisableIRQ();
    func_0200f40c();
    while (TRUE) {
        func_020921e8();
    }
}

u32 PMi_SetAmp(u32 amp) {
    if (func_02011d70()) {
        return PMi_SendCommand(0x10, (u16)amp, NULL);
    }
    return 0;
}

u32 PM_GetBackLight(BOOL* top, BOOL* bottom) {
    u16 status;
    u32 result = PMi_SendCommand(0xf, 1, &status);

    if (result != 0) {
        return result;
    }
    if (top) {
        *top = (status & 8) ? TRUE : FALSE;
    }
    if (bottom) {
        *bottom = (status & 4) ? TRUE : FALSE;
    }
    return result;
}

void PMi_SendPxiData(u32 data) {
    while (PXI_SendWordByFifo(8, data, FALSE) != 0) {
    }
}

static inline u16 PmDisableInterrupts(void) {
    u16 prev = REG_IME_;
    REG_IME_ = 0;
    return prev;
}

static inline u16 PmEnableInterrupts(void) {
    u16 prev = REG_IME_;
    REG_IME_ = 1;
    return prev;
}

static inline u16 PmRestoreInterrupts(u16 ime) {
    u16 prev = REG_IME_;
    REG_IME_ = ime;
    return prev;
}

static inline u32 GetVBlankCount(void) {
    return VBLANK_COUNT;
}

// PM_GoSleepMode
void func_02011a00(u32 trigger, u32 logic, u16 keyPattern) {
    BOOL top;
    BOOL bottom;
    vu32 vcount;
    u32 prevIntr;
    u32 prevIrqMask;
    BOOL powerOff = FALSE;
    u32 dispCnt;
    u32 dbDispCnt;
    u32 lcdPower;
    u16 prevIme;

    PMi_ExecuteList(PMi_Work.preList);

    prevIme = PmDisableInterrupts();
    prevIntr = OS_DisableIRQ();
    prevIrqMask = func_02090990(0x3fffff);
    func_0209094c(0x40000 | (func_02091e30() ? 8 : 0));
    OS_RestoreIRQ(prevIntr);
    PmEnableInterrupts();

    if (trigger & 8) {
        if (*(vu16*)0x027ffc40 == 2) {
            trigger &= ~8;
        }
    }
    if (trigger & 0x10) {
        if (!func_02008da0()) {
            trigger &= ~0x10;
        }
    }

    dispCnt = *(vu32*)0x04000000;
    dbDispCnt = *(vu32*)0x04001000;
    lcdPower = func_02011d70();
    while (PM_GetBackLight(&top, &bottom) != 0) {
        OS_Delay(PM_BUSY_WAIT);
    }
    while (PM_SetBackLight(2, 0) != 0) {
        OS_Delay(PM_BUSY_WAIT);
    }

    vcount = GetVBlankCount();
    while (vcount == GetVBlankCount()) {
    }
    vcount = GetVBlankCount();
    *(vu32*)0x04000000 &= ~0x30000;
    *(vu32*)0x04001000 &= ~0x10000;
    while (vcount == GetVBlankCount()) {
    }
    vcount = GetVBlankCount();
    while (vcount == GetVBlankCount()) {
    }

    PMi_Work.wakeUp = FALSE;
    PMi_SendSleepStart((u16)(trigger | (top ? 0x40 : 0) | (bottom ? 0x80 : 0)), (u16)(logic | keyPattern));
    while (!PMi_Work.wakeUp) {
        func_020921e8();
    }

    if (trigger & 8) {
        if (*(vu32*)0x04000214 & 0x100000) {
            powerOff = TRUE;
        }
    }

    if (!powerOff) {
        if (lcdPower == 1) {
            while (PMi_SetLCDPower(1, 1, TRUE, TRUE) != TRUE) {
            }
        } else {
            while (PMi_SetLED(1) != 0) {
                OS_Delay(PM_BUSY_WAIT);
            }
        }
        *(vu32*)0x04000000 = dispCnt;
        *(vu32*)0x04001000 = dbDispCnt;
    }

    OS_Delay(0x360000);
    OS_DisableIRQ();
    func_0209094c(prevIrqMask);
    OS_RestoreIRQ(prevIntr);
    PmRestoreInterrupts(prevIme);

    if (powerOff) {
        func_02011958();
    }
    PMi_ExecuteList(PMi_Work.postList);
}

BOOL PMi_SetLCDPower(u32 sw, u32 led, BOOL skipWait, BOOL isSync) {
    switch (sw) {
    case 1:
        if (!skipWait) {
            if ((u32)(VBLANK_COUNT - PMi_Work.lcdOffCount) <= 7) {
                return FALSE;
            }
        }
        if (led) {
            if (isSync) {
                while (PMi_SetLED(led) != 0) {
                    OS_Delay(PM_BUSY_WAIT);
                }
            } else {
                while (PMi_SetLEDAsync(led, NULL, NULL) != 0) {
                    OS_Delay(PM_BUSY_WAIT);
                }
            }
        }
        REG_POWCNT |= 1;
        while (PMi_SetAmp(PMi_Work.ampState) != 0) {
            OS_Delay(PM_BUSY_WAIT);
        }
        break;
    case 0:
        while (PMi_SetAmp(0) != 0) {
            OS_Delay(PM_BUSY_WAIT);
        }
        if ((u32)(VBLANK_COUNT - PMi_Work.lcdOnCount) <= 2) {
            OS_Wait();
            OS_Wait();
        }
        REG_POWCNT &= ~1;
        PMi_Work.lcdOffCount = VBLANK_COUNT;
        if (led) {
            if (isSync) {
                while (PMi_SetLED(led) != 0) {
                    OS_Delay(PM_BUSY_WAIT);
                }
            } else {
                while (PMi_SetLEDAsync(led, NULL, NULL) != 0) {
                    OS_Delay(PM_BUSY_WAIT);
                }
            }
        }
        break;
    }
    return TRUE;
}

// PM_SetLCDPower
BOOL func_02011d5c(u32 sw) {
    if (sw != 1) {
        sw = 0;
    }
    return PMi_SetLCDPower(sw, 0, FALSE, TRUE);
}

// PM_GetLCDPower
u32 func_02011d70(void) {
    return (REG_POWCNT & 1) ? 1 : 0;
}

void PMi_PrependList(PMSleepCallbackInfo** list, PMSleepCallbackInfo* info) {
    if (list) {
        info->next = *list;
        *list = info;
    }
}

void PMi_AppendList(PMSleepCallbackInfo** list, PMSleepCallbackInfo* info) {
    PMSleepCallbackInfo* p;

    if (!list) {
        return;
    }
    p = *list;
    if (p == NULL) {
        info->next = NULL;
        *list = info;
        return;
    }
    while (p->next) {
        p = p->next;
    }
    info->next = p->next;
    p->next = info;
}

void PMi_DeleteList(PMSleepCallbackInfo** list, PMSleepCallbackInfo* info) {
    PMSleepCallbackInfo* p;
    PMSleepCallbackInfo* prev;
    u32 enabled;

    if (!list) {
        return;
    }
    enabled = OS_DisableIRQ();
    prev = p = *list;
    while (p) {
        if (p == info) {
            if (p == prev) {
                *list = p->next;
            } else {
                prev->next = p->next;
            }
            break;
        }
        prev = p;
        p = p->next;
    }
    OS_RestoreIRQ(enabled);
}

void PMi_ExecuteList(PMSleepCallbackInfo* info) {
    while (info) {
        info->func(info->arg);
        info = info->next;
    }
}

// PM_AppendPreSleepCallback
void func_02011e04(PMSleepCallbackInfo* info) {
    PMi_AppendList(&PMi_Work.preList, info);
}

// PM_PrependPreSleepCallback
void func_02011e14(PMSleepCallbackInfo* info) {
    PMi_PrependList(&PMi_Work.preList, info);
}

// PM_AppendPostSleepCallback
void func_02011e24(PMSleepCallbackInfo* info) {
    PMi_AppendList(&PMi_Work.postList, info);
}

// PM_DeletePreSleepCallback
void func_02011e34(PMSleepCallbackInfo* info) {
    PMi_DeleteList(&PMi_Work.preList, info);
}

// PM_DeletePostSleepCallback
void func_02011e44(PMSleepCallbackInfo* info) {
    PMi_DeleteList(&PMi_Work.postList, info);
}

void PMi_PrepareForPowerOff(void) {
    OS_Delay(0x360000);
    if (func_02011d70() != 1) {
        while (PM_SetBackLight(2, 0) != 0) {
            OS_Delay(PM_BUSY_WAIT);
        }
        while (!func_02011d5c(1)) {
            OS_Delay(10);
        }
    }
}
