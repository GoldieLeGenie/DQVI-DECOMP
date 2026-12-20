#ifndef SND_INTERNAL_H
#define SND_INTERNAL_H

#include "../sdk_internal.h"

typedef struct UnkSndCommand {
    struct UnkSndCommand* next;
    s32 id;
    u32 arg[4];
} UnkSndCommand;

typedef struct UnkSndPlayerWork {
    s16 variable[16];
    u32 tickCounter;
} UnkSndPlayerWork;

typedef struct UnkSndSharedWork {
    vu32 finishCommandTag;          // 0x00
    vu32 playerStatus;              // 0x04
    vu16 channelStatus;             // 0x08
    vu16 captureStatus;             // 0x0a
    vu32 unk_0c[5];                 // 0x0c
    UnkSndPlayerWork player[16];    // 0x20
    vs16 globalVariable[16];        // 0x260
} UnkSndSharedWork;

typedef void (*UnkSndAlarmHandler)(void* arg);

typedef struct UnkSndAlarm {
    UnkSndAlarmHandler func;
    void* arg;
    u8 id;
} UnkSndAlarm;

UnkSndCommand* func_0201084c(u32 flags);
void func_020108a8(UnkSndCommand* cmd);
BOOL func_020108d0(u32 flags);
UnkSndCommand* func_020107a4(u32 flags);
BOOL func_02010a48(u32 tag);
s32 func_02010a88(void);
s32 func_02010aac(void);
s32 func_02010ad0(void);
void func_02010ae8(u32 tag, u32 data, BOOL err);
void func_02010b00(void);
void func_02010b3c(void);
UnkSndCommand* func_02010b54(void);
BOOL func_02010b84(void);
void func_0201071c(void);
void func_020106fc(void);
void func_0201070c(void);
void func_020106ac(s32 id, u32 arg0, u32 arg1, u32 arg2, u32 arg3);
void func_02010690(u32 arg0, u32 arg1, u32 arg2, u32 arg3);

void func_02010bb4(void);
void func_02010bd0(s32 no);
u8 func_02010be4(s32 no, UnkSndAlarmHandler func, void* arg);
void func_02010c04(s32 data);

u32 func_02010c70(void);
void func_02010c88(UnkSndSharedWork* work);

#endif
