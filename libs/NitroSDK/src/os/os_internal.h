#ifndef H_OS_H_H
#define H_OS_H_H

#include <nitro/types.h>
#include <nitro/reg.h>
#include <nitro/os/cpustat.h>
#include <stdarg.h>

// ---------------------------------------------------------------- externals
void WaitByLoop(s32 count);                                  // 0x02000074 (thumb, svc)
void func_0200f74c(u32 data, void* dst, u32 size);           // 32-bit fill
s32  func_02067b80(u32 value, void* dst);                    // atomic word swap
void CP_SaveContext(void* context);                          // 0x0205e8c0
void CPi_RestoreContext(void* context);                      // 0x0205e900
void OS_Terminate(void);                                     // 0x0207a058
void func_020921e8(void);                                    // halt

// ---------------------------------------------------------------- interrupts
typedef void (*UnkIrqFunction)(void);

typedef struct UnkIrqCallbackInfo {
    /* 0x00 */ void (*func)(void*);
    /* 0x04 */ u32   enable;
    /* 0x08 */ void* arg;
} UnkIrqCallbackInfo; // size 0xc

typedef struct UnkThreadQueue UnkThreadQueue;
struct UnkThreadQueue {
    void* head;
    void* tail;
};

extern UnkIrqFunction     data_027e0000[22];  // DTCM IRQ handler table
extern UnkThreadQueue     data_027e0060;      // IRQ thread queue (DTCM)
extern UnkIrqCallbackInfo data_0212cdc0[8];   // DMA (0..3) + timer (4..7) callbacks

void OS_InitIRQQueue(void);
void func_02090830(u32 mask, UnkIrqFunction func);
UnkIrqFunction func_0209088c(u32 mask);
void func_020908e8(u32 dmaNo, void (*func)(void*), void* arg);
void func_0209091c(u32 timerNo, void (*func)(void*), void* arg);
u32  func_0209094c(u32 mask);
u32  func_0209096c(u32 mask);
u32  func_02090990(u32 mask);
u32  func_020909b4(u32 mask);
void func_020909d4(void);

// ---------------------------------------------------------------- spin locks
typedef struct UnkLockWord {
    /* 0x00 */ u32 lockFlag;
    /* 0x04 */ u16 ownerID;
    /* 0x06 */ u16 extension;
} UnkLockWord;

void func_02090a00(void);
s32  func_02090a80(u16 lockID, UnkLockWord* lockp, void (*ctrlFunc)(void), BOOL disableFiq);
s32  func_02090aac(u16 lockID, UnkLockWord* lockp, void (*ctrlFunc)(void));
s32  func_02090ab8(u16 lockID, UnkLockWord* lockp, void (*ctrlFunc)(void), BOOL disableFiq);
s32  func_02090b00(u16 lockID, UnkLockWord* lockp, void (*ctrlFunc)(void));
s32  func_02090b0c(u16 lockID, UnkLockWord* lockp, void (*ctrlFunc)(void), BOOL disableFiq);
s32  func_02090b58(u16 lockID);
s32  func_02090b70(u16 lockID);
s32  func_02090b78(u16 lockID);
void func_02090b90(void);
void func_02090ba0(void);
s32  func_02090bb0(u16 lockID);
s32  func_02090bc4(u16 lockID);
void func_02090bd8(void);
void func_02090bec(void);
u16  func_02090bfc(UnkLockWord* lockp);
s32  OS_GetLockID(void);

// ---------------------------------------------------------------- printf
int func_02079420(char* dst, u32 len, const char* fmt, va_list vlist); // formatter (std)
int func_020873c0(char* dst, u32 len, const char* fmt, ...);
int func_020873dc(char* dst, u32 len, const char* fmt, va_list vlist);

#endif
