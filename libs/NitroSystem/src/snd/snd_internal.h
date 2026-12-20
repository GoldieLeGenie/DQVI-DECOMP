#ifndef SND_INTERNAL_H
#define SND_INTERNAL_H

// Placeholder declarations shared by the sound system files of this range.

#include <nitro/types.h>
#include <nitro/os/cpustat.h>
#include <nitro/os/thread.h>
#include <nitro/os/mutex.h>
#include <nitro/fs/file.h>

// ---- intrusive list (link at a fixed offset inside each object) ----
typedef struct UnkList {
    /* 0x00 */ void* head;
    /* 0x04 */ void* tail;
    /* 0x08 */ u16 numObjects;
    /* 0x0A */ u16 offset;
} UnkList; // size 0xC

typedef struct UnkLink {
    /* 0x00 */ void* prev;
    /* 0x04 */ void* next;
} UnkLink;

void  func_020921f4(UnkList* list, u16 offset);                 // init list
void  func_0209221c(UnkList* list, void* obj);                  // append
void  func_02092274(UnkList* list, void* target, void* obj);    // insert before target
void  func_020922ac(UnkList* list, void* obj);                  // remove
void* func_020922e8(UnkList* list, void* obj);                  // next
void* func_020922f8(UnkList* list, void* obj);                  // prev

// ---- frame heap ----
void* func_02092998(void* start, u32 size, u16 opt);            // create
void  func_020929b8(void* heap);                                // destroy
void* func_020929c0(void* heap, u32 size, int align);           // alloc
void  func_020929e4(void* heap, int mode);                      // free
BOOL  func_02092a04(void* heap, u32 tagName);                   // record state
BOOL  func_02092a34(void* heap, u32 tagName);                   // free by state

// ---- file system ----
BOOL func_0200a724(FS_FileIdentifier* id, const char* path);
void func_0200a5f0(FS_File* file);
BOOL func_0200a77c(FS_File* file, FS_FileIdentifier id);
BOOL func_0200a7f0(FS_File* file);
BOOL func_0200a8b0(FS_File* file);
s32  func_0200a8ec(FS_File* file, void* dst, s32 len);
BOOL func_0200a8f8(FS_File* file, s32 offset, int origin);

// ---- memory / cache ----
void MI_CpuCopyU8(const void* src, void* dest, u32 count);
void MI_CpuSet(void* dest, u8 value, u32 count);
void func_0200f74c(u32 data, void* dest, u32 size);
void DC_PurgeRange(void* ptr, u32 size);
void DC_CleanRange(void* ptr, u32 size);
void DC_InvalidateRange(void* ptr, u32 size);

// ---- os ----
void func_02090f54(OSThread* thread, void (*func)(void*), void* arg, void* stack, u32 stackSize, u32 prio);
void func_020913b8(void* queue, void* msgs, s32 count);
BOOL func_02091428(void* queue, void* msg, s32 flags);

// ---- runtime ----
u32 _u32_div_f(u32 a, u32 b);
s32 _s32_div_f(s32 a, s32 b);
u64 func_02005fe4(u32 lo, u32 hi, u32 dlo, u32 dhi);

// ---- low level sound ----
void SND_SetupChannelPcm(int ch, int format, const void* data, int loop, int loopStart, int loopLen, int volume, int shift, int timer, int pan);
void SND_SetupAlarm(int alarm, u32 tick, u32 period, void (*callback)(void*), void* arg);
void SND_SetChannelVolume(u32 chBitMask, int volume, int shift);
void SND_SetChannelPan(u32 chBitMask, int pan);
void func_02010484(int playerNo);
void func_02010498(int playerNo, const void* seq, u32 offset, const void* bank);
void func_020104e0(int playerNo, int volume);
void func_020104c8(int playerNo, BOOL flag);
void func_02010500(int playerNo, u32 trackBitMask, u32 chBitMask);
void func_02010518(u32 chBitMask, u32 capBitMask, u32 alarmBitMask, u32 flags);
void func_02010534(u32 chBitMask, u32 capBitMask, u32 alarmBitMask, u32 flags);
void func_0201062c(const void* start, const void* end);
void func_02010644(const void* start, const void* end);
void func_0201065c(const void* start, const void* end);
void func_02010674(int a, int b, int c, int d);
void func_020108d0(int flag);
void func_020109e4(u32 tag);
u32  func_02010a28(void);
s32  func_02010cd0(int volume);
void func_02010d24(void* bank, int index, void* waveArc);
void func_02010da4(void* bank);
void func_02010df8(void* waveArc);


u32  func_02010f2c(void* waveArc);
void* func_02010f50(void* waveArc, u32 index);
void func_02010f30(void* waveArc, u32 index, void* wave);
void func_0201a94c(u32 capBitMask);
BOOL func_0201a930(u32 chBitMask);
BOOL func_02009fe0(u32 chBitMask);
int  func_0201a95c(void);
void func_0201a988(int alarm);

#endif
