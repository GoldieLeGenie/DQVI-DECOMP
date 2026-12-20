#pragma once
#include <globaldefs.h>

// heap block of the allocation log
struct HeapLogEntry {
    int state_;                                 // 0x00 0: free, 1: allocated, 2: allocated before the mark
    void* addr_;                                // 0x04
    int size_;                                  // 0x08
    void* caller_;                              // 0x0C return address of the allocation
    int unused_10;                                 // 0x10
};

// allocation log of the dss heaps
struct HeapLog {
    int enabled_;                               // 0x0000
    int entryCount_;                                 // 0x0004
    int unused_08;                                 // 0x0008
    char name_[0x100];                          // 0x000C
    HeapLogEntry entries_[256];              // 0x010C
    char text_[0x400];                          // 0x150C log text (debug build)

    void initialize();                    // init
    void recordAlloc(const char* name, void* addr, int size, void* caller, void** heap);   // add a block
    void recordFree(const char* name, void* addr, void* caller, void** heap);             // remove a block
    void markLoggedEntries();                    // mark the allocated blocks
    void getHeapInfo(char* buf, void* heap);     // DQ VI: empty (debug build)
};

extern HeapLog g_HeapLog;
