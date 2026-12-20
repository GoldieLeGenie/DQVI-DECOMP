#include "main/dss/MainHeap.hpp"
#include "main/dss/HeapLog.hpp"
#include "nitro/os.hpp"

THUMB void setCompressedData(void* src)
{
    g_uncompressBuffers[0] = src;
}

THUMB void uncompressData(void* dst)
{
    g_uncompressBuffers[1] = dst;
    switch (*(unsigned int*)g_uncompressBuffers[0] & 0xf0) {
    case 0x10:
        func_0200fb48(g_uncompressBuffers[0], dst);
        break;
    case 0x20:
        func_0200fc48(g_uncompressBuffers[0], dst);
        break;
    case 0x30:
        func_0200fd40(g_uncompressBuffers[0], dst);
        break;
    }
    DC_CleanAll();
}

THUMB unsigned int getUncompressedSize(void* src)
{
    if (src != NULL) {
        return *(unsigned int*)src >> 8;
    }
    return *(unsigned int*)g_uncompressBuffers[0] >> 8;
}

THUMB int isCompressed(void* data)
{
    switch (*(int*)data & 0xf0) {
    case 0x10:
    case 0x20:
    case 0x30:
    case 0x80:
        return 1;
    }
    return 0;
}

THUMB void* uncompressAlloc(void* data)
{
    setCompressedData(data);
    void* dst = allocAppHeap(&g_MainHeap, getUncompressedSize(data), 4);
    uncompressData(dst);
    return dst;
}

ARM void initHeap(MainHeap* heap, unsigned int size0, unsigned int size1, unsigned int size2, int mode)
{
    void* memory0;
    void* memory1;
    void* memory2 = 0;
    unsigned int size;
    memory0 = OS_AllocFromArenaLo(0, size0, 0x20);
    memory1 = OS_AllocFromArenaLo(0, size1, 0x20);
    int lo = roundUp((int)OS_GetArenaLo(0), 0x20);
    size = roundDown((unsigned int)OS_GetArenaHi(0), 0x20) - lo;
    switch (mode) {
    case 0:
        memory2 = OS_AllocFromArenaLo(0, size, 0x20);
        break;
    case 1:
        memory0 = OS_AllocFromArenaLo(2, size0, 0x20);
        memory1 = OS_AllocFromArenaLo(2, size1, 0x20);
        size = size2;
        memory2 = OS_AllocFromArenaLo(2, size2, 0x20);
        break;
    case 2:
        memory0 = OS_AllocFromArenaLo(2, size0, 0x20);
        memory1 = OS_AllocFromArenaLo(2, size1, 0x20);
        size += 0x2e000;
        memory2 = OS_AllocFromArenaLo(2, size, 0x20);
        break;
    }
    heap->heap0_ = func_02092710(memory0, size0, 2);
    heap->heap1_ = func_02092710(memory1, size1, 2);
    heap->heap2_ = func_02092710(memory2, size, 1);
    func_02092b34(&heap->allocator0_, (int)heap->heap0_, 0x20);
    func_02092b34(&heap->allocator1_, (int)heap->heap1_, 0x20);
    func_02092b34(&heap->allocator2_, (int)heap->heap2_, 0x20);
    heap->size0_ = size0;
    heap->size1_ = size1;
    heap->size2_ = size;
    heap->free0_ = getHeap0FreeSize(heap);
    heap->free1_ = getSystemHeapFreeSize(heap);
    heap->free2_ = getAppHeapFreeSize(heap);
    heap->programSize_ = (int)memory0 - 0x02000000;
    g_HeapLog.initialize();
}

ARM int roundUp(int value, int alignment)
{
    return (value + (alignment - 1)) & ~(alignment - 1);
}

// freeSystemHeap/allocAppHeap/freeAppHeap read the caller's address from lr: no C equivalent (inline asm).
ARM void freeSystemHeap(MainHeap* heap, void* p)
{
    register void* caller = 0;
    asm { mov caller, lr }
    func_02092838(heap->heap1_, p);
    g_HeapLog.recordFree("SYS", p, caller, &heap->heap1_);
}

static char s_appHeapName[] = "APP";       // one copy for allocAppHeap and freeAppHeap

ARM void* allocAppHeap(MainHeap* heap, int size, int align)
{
    register void* caller = 0;
    asm { mov caller, lr }
    register void* p = 0;
    p = func_02092730(heap->heap2_, size, align);
    g_HeapLog.recordAlloc(s_appHeapName, p, size, caller, &heap->heap2_);
    return p;
}

ARM void freeAppHeap(MainHeap* heap, void* p)
{
    register void* caller = 0;
    asm { mov caller, lr }
    func_02092838(heap->heap2_, p);
    g_HeapLog.recordFree(s_appHeapName, p, caller, &heap->heap2_);
}

ARM unsigned int getHeap0FreeSize(MainHeap* heap)
{
    return func_02092864(heap->heap0_);
}

ARM unsigned int getSystemHeapFreeSize(MainHeap* heap)
{
    return func_02092864(heap->heap1_);
}

ARM unsigned int getAppHeapFreeSize(MainHeap* heap)
{
    return func_02092864(heap->heap2_);
}

ARM unsigned int getAppHeapTotalFreeSize(MainHeap* heap)
{
    return func_02092864(heap->heap2_);
}

ARM void** getHeap0(MainHeap* heap)
{
    return &heap->heap0_;
}

ARM void** getSystemHeap(MainHeap* heap)
{
    return &heap->heap1_;
}

ARM void** getAppHeap(MainHeap* heap)
{
    return &heap->heap2_;
}

ARM unsigned int getAppHeapAllocatableSize(MainHeap* heap)
{
    return func_0209287c(heap->heap2_, 4);
}

ARM void freeSystemMemory(void* p)
{
    freeSystemHeap(&g_MainHeap, p);
}

void* g_uncompressBuffers[2];
MainHeap g_MainHeap;
