#include "main/dss/HeapLog.hpp"
#include "main/dss/MainHeap.hpp"

ARM void HeapLog::initialize()
{
    HeapLogEntry* entry = entries_;
    for (int i = 0; i < 256; i++) {
        entry->state_ = 0;
        entry->addr_ = NULL;
        entry->size_ = 0;
        entry->caller_ = NULL;
        entry++;
    }
    enabled_ = 1;
    entryCount_ = 0;
    char info[0x14];
    getHeapInfo(info, *getAppHeap(&g_MainHeap));
    name_[0] = 0;
}

ARM void HeapLog::recordAlloc(const char* name, void* addr, int size, void* caller, void** heap)
{
    if (enabled_ == 0) {
        return;
    }
    HeapLogEntry* entry = entries_;
    for (int i = 0; i < 256; i++) {
        if (entry->state_ == 0) {
            entry->state_ = 1;
            entry->addr_ = addr;
            entry->size_ = size;
            entry->caller_ = caller;
            return;
        }
        entry++;
    }
}

ARM void HeapLog::recordFree(const char* name, void* addr, void* caller, void** heap)
{
    if (enabled_ == 0) {
        return;
    }
    HeapLogEntry* entry = entries_;
    for (int i = 0; i < 256; i++) {
        if (entry->state_ == 1 && entry->addr_ == addr) {
            entry->state_ = 0;
            entry->addr_ = NULL;
            entry->size_ = 0;
            entry->caller_ = NULL;
            return;
        }
        entry++;
    }
}

ARM void HeapLog::markLoggedEntries()
{
    if (enabled_ == 0) {
        return;
    }
    HeapLogEntry* entry = entries_;
    for (int i = 0; i < 256; i++) {
        if (entry->state_ == 1) {
            entry->state_ = 2;
        }
        entry++;
    }
}

ARM void HeapLog::getHeapInfo(char* buf, void* heap)
{
}

HeapLog g_HeapLog;
