#ifndef CTRDG_INTERNAL_H
#define CTRDG_INTERNAL_H

#include <nitro/types.h>
#include <nitro/os/thread.h>
#include <nitro/os/cpustat.h>
#include <nitro/os/cache.h>
#include <nitro/mi/cpumem.h>

/* Cartridge information kept in the shared work area (0x027FFC30). */
typedef struct UnkCtrdgInfo {
    /* 0x00 */ u16 unk_00; /* game ID (0xFFFF = none) */
    /* 0x02 */ u8  unk_02[3];
    /* 0x05 */ u8  unk_05_0 : 1; /* AGB cartridge */
    /* 0x05 */ u8  unk_05_1 : 1; /* cartridge was pulled out */
    /* 0x05 */ u8  unk_05_2 : 6;
    /* 0x06 */ u16 unk_06; /* maker code */
    /* 0x08 */ u32 unk_08; /* game code */
} UnkCtrdgInfo;

#define CTRDG_INFO ((UnkCtrdgInfo*)0x027FFC30)

/* data_020a396c */
typedef struct UnkCtrdgCommon2 {
    /* 0x00 */ vu16 unk_00; /* ARM7 finished reading the header */
    /* 0x02 */ u16  unk_02; /* cartridge lock ID */
} UnkCtrdgCommon2;

/* data_020a3984 */
typedef BOOL (*UnkCtrdgPulledOutCallback)(void);
typedef struct UnkCtrdgState {
    /* 0x00 */ u32                       unk_00;
    /* 0x04 */ BOOL                      unk_04; /* CTRDG initialized */
    /* 0x08 */ BOOL                      unk_08; /* pull-out handled */
    /* 0x0C */ u32                       unk_0c[2];
    /* 0x14 */ UnkCtrdgPulledOutCallback unk_14;
} UnkCtrdgState;

/* Saved cartridge lock state. */
typedef struct UnkCtrdgLock {
    /* 0x00 */ u32 unk_00; /* locked by the ARM7 */
    /* 0x04 */ u32 unk_04; /* saved IRQ state */
} UnkCtrdgLock;

/* Saved cartridge access cycles. */
typedef struct UnkCtrdgCycles {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
} UnkCtrdgCycles;

/* Cartridge task (0x24 bytes). */
struct UnkCtrdgTask;
typedef u32 (*UnkCtrdgTaskFunc)(struct UnkCtrdgTask* task);
typedef void (*UnkCtrdgTaskCallback)(struct UnkCtrdgTask* task);
typedef struct UnkCtrdgTask {
    /* 0x00 */ UnkCtrdgTaskFunc     unk_00;
    /* 0x04 */ UnkCtrdgTaskCallback unk_04;
    /* 0x08 */ u32                  unk_08; /* result */
    /* 0x0C */ u32                  unk_0c[5];
    /* 0x20 */ u16                  unk_20;
    /* 0x22 */ u8                   unk_22; /* busy */
    /* 0x23 */ u8                   unk_23;
} UnkCtrdgTask;

/* Cartridge task thread (data_020a3a60, 0xE8 bytes). */
typedef struct UnkCtrdgThread {
    /* 0x00 */ OSThread      unk_00;
    /* 0xC0 */ UnkCtrdgTask* volatile unk_c0; /* current task */
    /* 0xC4 */ UnkCtrdgTask  unk_c4;
} UnkCtrdgThread;

extern BOOL              data_020a3968; /* cartridge access enabled */
extern UnkCtrdgCommon2   data_020a396c;
extern UnkCtrdgState     data_020a3984;
/* Copy of the AGB cartridge header (data_020a39a0, 0xC0 bytes). */
typedef struct UnkCtrdgAgbHeader {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u8  unk_04[0x9C]; /* logo */
    /* 0xA0 */ u8  unk_a0[0x0C]; /* title */
    /* 0xAC */ u32 unk_ac;       /* game code */
    /* 0xB0 */ u16 unk_b0;       /* maker code */
    /* 0xB2 */ u8  unk_b2;       /* fixed 0x96 */
    /* 0xB3 */ u8  unk_b3[2];
    /* 0xB5 */ u8  unk_b5[3];
    /* 0xB8 */ u8  unk_b8[6];
    /* 0xBE */ u16 unk_be;
} UnkCtrdgAgbHeader;

extern UnkCtrdgAgbHeader data_020a39a0;
extern UnkCtrdgThread    data_020a3a60;
extern UnkCtrdgThread*   data_020a3b48; /* task thread */
extern UnkCtrdgTask      data_020a3b4c;

/* external */
void OS_Terminate(void);
u32  OS_GetLockID(void);
void CpuSet(const void* src, void* dst, u32 control);
void WaitByLoop(s32 count);
s32  PXI_SendWordByFifo(u32 tag, u32 data, BOOL err);
void func_0209049c(void);
void func_02090550(u32 tag, void (*callback)(u32 tag, u32 data, BOOL err));
BOOL func_0209059c(u32 tag, BOOL arm7);
u32  func_02090bfc(void* lockWord);
s32  func_02090b78(u16 lockId);
void func_02090b70(u16 lockId);
void func_02091bbc(u32 mask, u32 flags);
u32  func_0209094c(u32 mask);
void func_0200f24c(u32 dma, const void* src, void* dst, u32 size);
void func_02090f54(OSThread* thread, void (*func)(void*), void* arg, void* stack, u32 stackSize, u32 prio);
void func_0209102c(void);

/* ctrdg_common.c */
void func_02008d4c(void);
BOOL func_02008d74(void);
BOOL func_02008d90(void);
BOOL func_02008da0(void);
void func_02008e4c(UnkCtrdgCycles* cycles);
void func_02008e80(const UnkCtrdgCycles* cycles);
void func_02008ea8(u16 lockId, UnkCtrdgLock* lock);
void func_02008ee4(u16 lockId, UnkCtrdgLock* lock);
void func_02008efc(u32 data);
void func_02008f2c(BOOL enable);
void func_02008f64(void);
void func_02008fdc(void);
void func_0200912c(u32 tag, u32 data, BOOL err);
void func_02009148(u32 tag, u32 data, BOOL err);
void func_02009180(void);
void func_02009190(u32 tag, u32 data, BOOL err);

/* ctrdg_task.c */
void func_0200919c(UnkCtrdgThread* thread);
void func_02009200(UnkCtrdgTask* task);
void func_0200920c(void* arg);

#endif
