#include "../nns_internal.h"

#pragma thumb on

typedef struct {
    u32 type;           /* 0x00 */
    const void* pSrc;   /* 0x04 */
    u32 dstAddr;        /* 0x08 */
    u32 szByte;         /* 0x0C */
} VramTransferTask;

typedef struct {
    VramTransferTask* pTaskArray; /* 0x00 */
    u32 lengthOfArray;               /* 0x04 */
    u16 idxFront;                    /* 0x08 */
    u16 idxRear;                     /* 0x0A */
    u16 numTasks;                    /* 0x0C */
    u32 totalSize;                   /* 0x10 */
} UnkVramTransferManager;

typedef void (*UnkVramLoadFunc)(const void* pSrc, u32 dstAddr, u32 szByte);

UnkVramTransferManager data_020a9714;

void func_0200eb58(void);
void func_0200eb90(const void* pSrc, u32 dstAddr, u32 szByte);
void func_0200ec50(void);
void func_0200ec80(void);
void func_0200eca0(const void* pSrc, u32 dstAddr, u32 szByte);
void func_0200ece4(void);
void func_0200ed10(void);
void func_0200ed70(const void* pSrc, u32 szByte);
void func_0200edb0(const void* pSrc, u32 szByte);
void func_0200edf4(void);
void func_0200e708(const void* pSrc, u32 dstAddr, u32 szByte);
void func_0200e780(const void* pSrc, u32 dstAddr, u32 szByte);
void func_0200e7f8(const void* pSrc, u32 dstAddr, u32 szByte);
void func_0200e870(const void* pSrc, u32 dstAddr, u32 szByte);
void func_0200e528(const void* pSrc, u32 dstAddr, u32 szByte);
void func_0200e5a0(const void* pSrc, u32 dstAddr, u32 szByte);
void func_0200e618(const void* pSrc, u32 dstAddr, u32 szByte);
void func_0200e690(const void* pSrc, u32 dstAddr, u32 szByte);
void GX_LoadOBJPltt(const void* pSrc, u32 dstAddr, u32 szByte);
void GX_LoadBGPltt(const void* pSrc, u32 dstAddr, u32 szByte);
void GX_BeginLoadOBJExtPltt(void);
void GX_LoadOBJExtPltt(const void* pSrc, u32 dstAddr, u32 szByte);
void GX_EndLoadOBJExtPltt(void);
void GX_BeginLoadBGExtPltt(void);
void GX_LoadBGExtPltt(const void* pSrc, u32 dstAddr, u32 szByte);
void GX_EndLoadBGExtPltt(void);
void GX_LoadOAM(const void* pSrc, u32 dstAddr, u32 szByte);
void func_0200e4b8(const void* pSrc, u32 dstAddr, u32 szByte);
void func_0200e744(const void* pSrc, u32 dstAddr, u32 szByte);
void func_0200e7bc(const void* pSrc, u32 dstAddr, u32 szByte);
void func_0200e834(const void* pSrc, u32 dstAddr, u32 szByte);
void func_0200e8ac(const void* pSrc, u32 dstAddr, u32 szByte);
void func_0200e564(const void* pSrc, u32 dstAddr, u32 szByte);
void func_0200e5dc(const void* pSrc, u32 dstAddr, u32 szByte);
void func_0200e654(const void* pSrc, u32 dstAddr, u32 szByte);
void func_0200e6cc(const void* pSrc, u32 dstAddr, u32 szByte);
void GXS_LoadOBJPltt(const void* pSrc, u32 dstAddr, u32 szByte);
void GXS_LoadBGPltt(const void* pSrc, u32 dstAddr, u32 szByte);
void GXS_BeginLoadOBJExtPltt(void);
void GXS_LoadOBJExtPltt(const void* pSrc, u32 dstAddr, u32 szByte);
void GXS_EndLoadOBJExtPltt(void);
void GXS_BeginLoadBGExtPltt(void);
void GXS_LoadBGExtPltt(const void* pSrc, u32 dstAddr, u32 szByte);
void GXS_EndLoadBGExtPltt(void);
void GXS_LoadOAM(const void* pSrc, u32 dstAddr, u32 szByte);
void func_0200e4f0(const void* pSrc, u32 dstAddr, u32 szByte);

u16 func_02019f5c(UnkVramTransferManager* mgr, u16 idx)
{
    return (u16)((idx + 1) % mgr->lengthOfArray);
}

BOOL func_02019f70(UnkVramTransferManager* mgr)
{
    return mgr->numTasks == mgr->lengthOfArray;
}

BOOL func_02019f80(UnkVramTransferManager* mgr)
{
    return mgr->numTasks == 0;
}

void func_02019f90(const void* pSrc, u32 dstAddr, u32 szByte)
{
    func_0200eb58();
    func_0200eb90(pSrc, dstAddr, szByte);
    func_0200ec50();
}

void func_02019fac(const void* pSrc, u32 dstAddr, u32 szByte)
{
    func_0200ec80();
    func_0200eca0(pSrc, dstAddr, szByte);
    func_0200ece4();
}

void func_02019fc8(const void* pSrc, u32 dstAddr, u32 szByte)
{
    func_0200ed10();
    func_0200ed70(pSrc, szByte);
    func_0200edf4();
}

void func_02019fe0(const void* pSrc, u32 dstAddr, u32 szByte)
{
    func_0200ed10();
    func_0200edb0(pSrc, szByte);
    func_0200edf4();
}

void func_02019ff8(const void* pSrc, u32 dstAddr, u32 szByte) { func_0200e708(pSrc, dstAddr, szByte); }
void func_0201a000(const void* pSrc, u32 dstAddr, u32 szByte) { func_0200e780(pSrc, dstAddr, szByte); }
void func_0201a008(const void* pSrc, u32 dstAddr, u32 szByte) { func_0200e7f8(pSrc, dstAddr, szByte); }
void func_0201a010(const void* pSrc, u32 dstAddr, u32 szByte) { func_0200e870(pSrc, dstAddr, szByte); }
void func_0201a018(const void* pSrc, u32 dstAddr, u32 szByte) { func_0200e528(pSrc, dstAddr, szByte); }
void func_0201a020(const void* pSrc, u32 dstAddr, u32 szByte) { func_0200e5a0(pSrc, dstAddr, szByte); }
void func_0201a028(const void* pSrc, u32 dstAddr, u32 szByte) { func_0200e618(pSrc, dstAddr, szByte); }
void func_0201a030(const void* pSrc, u32 dstAddr, u32 szByte) { func_0200e690(pSrc, dstAddr, szByte); }
void func_0201a038(const void* pSrc, u32 dstAddr, u32 szByte) { func_0200e618(pSrc, dstAddr, szByte); }
void func_0201a040(const void* pSrc, u32 dstAddr, u32 szByte) { func_0200e690(pSrc, dstAddr, szByte); }
void func_0201a048(const void* pSrc, u32 dstAddr, u32 szByte) { GX_LoadOBJPltt(pSrc, dstAddr, szByte); }
void func_0201a050(const void* pSrc, u32 dstAddr, u32 szByte) { GX_LoadBGPltt(pSrc, dstAddr, szByte); }

void func_0201a058(const void* pSrc, u32 dstAddr, u32 szByte)
{
    GX_BeginLoadOBJExtPltt();
    GX_LoadOBJExtPltt(pSrc, dstAddr, szByte);
    GX_EndLoadOBJExtPltt();
}

void func_0201a074(const void* pSrc, u32 dstAddr, u32 szByte)
{
    GX_BeginLoadBGExtPltt();
    GX_LoadBGExtPltt(pSrc, dstAddr, szByte);
    GX_EndLoadBGExtPltt();
}

void func_0201a090(const void* pSrc, u32 dstAddr, u32 szByte) { GX_LoadOAM(pSrc, dstAddr, szByte); }
void func_0201a098(const void* pSrc, u32 dstAddr, u32 szByte) { func_0200e4b8(pSrc, dstAddr, szByte); }
void func_0201a0a0(const void* pSrc, u32 dstAddr, u32 szByte) { func_0200e744(pSrc, dstAddr, szByte); }
void func_0201a0a8(const void* pSrc, u32 dstAddr, u32 szByte) { func_0200e7bc(pSrc, dstAddr, szByte); }
void func_0201a0b0(const void* pSrc, u32 dstAddr, u32 szByte) { func_0200e834(pSrc, dstAddr, szByte); }
void func_0201a0b8(const void* pSrc, u32 dstAddr, u32 szByte) { func_0200e8ac(pSrc, dstAddr, szByte); }
void func_0201a0c0(const void* pSrc, u32 dstAddr, u32 szByte) { func_0200e564(pSrc, dstAddr, szByte); }
void func_0201a0c8(const void* pSrc, u32 dstAddr, u32 szByte) { func_0200e5dc(pSrc, dstAddr, szByte); }
void func_0201a0d0(const void* pSrc, u32 dstAddr, u32 szByte) { func_0200e654(pSrc, dstAddr, szByte); }
void func_0201a0d8(const void* pSrc, u32 dstAddr, u32 szByte) { func_0200e6cc(pSrc, dstAddr, szByte); }
void func_0201a0e0(const void* pSrc, u32 dstAddr, u32 szByte) { func_0200e654(pSrc, dstAddr, szByte); }
void func_0201a0e8(const void* pSrc, u32 dstAddr, u32 szByte) { func_0200e6cc(pSrc, dstAddr, szByte); }
void func_0201a0f0(const void* pSrc, u32 dstAddr, u32 szByte) { GXS_LoadOBJPltt(pSrc, dstAddr, szByte); }
void func_0201a0f8(const void* pSrc, u32 dstAddr, u32 szByte) { GXS_LoadBGPltt(pSrc, dstAddr, szByte); }

void func_0201a100(const void* pSrc, u32 dstAddr, u32 szByte)
{
    GXS_BeginLoadOBJExtPltt();
    GXS_LoadOBJExtPltt(pSrc, dstAddr, szByte);
    GXS_EndLoadOBJExtPltt();
}

void func_0201a11c(const void* pSrc, u32 dstAddr, u32 szByte)
{
    GXS_BeginLoadBGExtPltt();
    GXS_LoadBGExtPltt(pSrc, dstAddr, szByte);
    GXS_EndLoadBGExtPltt();
}

void func_0201a138(const void* pSrc, u32 dstAddr, u32 szByte) { GXS_LoadOAM(pSrc, dstAddr, szByte); }
void func_0201a140(const void* pSrc, u32 dstAddr, u32 szByte) { func_0200e4f0(pSrc, dstAddr, szByte); }

/* run one transfer task */
/* VRAM load function per transfer type */
const UnkVramLoadFunc data_0209a1ac[36] = {
    func_02019f90, func_02019fac, func_02019fc8, func_02019fe0,
    func_02019ff8, func_0201a000, func_0201a008, func_0201a010,
    func_0201a018, func_0201a020, func_0201a028, func_0201a030,
    func_0201a038, func_0201a040, func_0201a048, func_0201a050,
    func_0201a058, func_0201a074, func_0201a090, func_0201a098,
    func_0201a0a0, func_0201a0a8, func_0201a0b0, func_0201a0b8,
    func_0201a0c0, func_0201a0c8, func_0201a0d0, func_0201a0d8,
    func_0201a0e0, func_0201a0e8, func_0201a0f0, func_0201a0f8,
    func_0201a100, func_0201a11c, func_0201a138, func_0201a140,
};

void func_0201a148(VramTransferTask* task)
{
    UnkVramLoadFunc func = data_0209a1ac[task->type];
    DC_PurgeRange(task->pSrc, task->szByte);
    func(task->pSrc, task->dstAddr, task->szByte);
}

void func_0201a16c(UnkVramTransferManager* mgr)
{
    mgr->idxFront = mgr->idxRear = 0;
    mgr->numTasks = 0;
    mgr->totalSize = 0;
}

BOOL func_0201a17c(UnkVramTransferManager* mgr)
{
    if (!func_02019f70(mgr)) {
        mgr->idxRear = func_02019f5c(mgr, mgr->idxRear);
        mgr->numTasks++;
        return TRUE;
    }
    return FALSE;
}

VramTransferTask* func_0201a1a0(UnkVramTransferManager* mgr)
{
    return &mgr->pTaskArray[mgr->idxFront];
}

VramTransferTask* func_0201a1ac(UnkVramTransferManager* mgr)
{
    return &mgr->pTaskArray[mgr->idxRear];
}

BOOL func_0201a1b8(UnkVramTransferManager* mgr)
{
    if (!func_02019f80(mgr)) {
        mgr->idxFront = func_02019f5c(mgr, mgr->idxFront);
        mgr->numTasks--;
        return TRUE;
    }
    return FALSE;
}

void func_0201a1dc(VramTransferTask* pTaskArray, u32 lengthOfArray)
{
    data_020a9714.pTaskArray = pTaskArray;
    data_020a9714.lengthOfArray = lengthOfArray;
    func_0201a16c(&data_020a9714);
}

void func_0201a1f4(void)
{
    UnkVramTransferManager* mgr = &data_020a9714;
    VramTransferTask* task = func_0201a1a0(mgr);

    while (func_0201a1b8(mgr)) {
        func_0201a148(task);
        mgr->totalSize -= task->szByte;
        task = func_0201a1a0(mgr);
    }
}

BOOL func_0201a234(u32 type, u32 dstAddr, const void* pSrc, u32 szByte)
{
    UnkVramTransferManager* mgr = &data_020a9714;
    VramTransferTask* task;

    if (!func_02019f70(mgr)) {
        task = func_0201a1ac(mgr);
        task->type = type;
        task->pSrc = pSrc;
        task->dstAddr = dstAddr;
        task->szByte = szByte;
        func_0201a17c(mgr);
        mgr->totalSize += task->szByte;
        return TRUE;
    }
    return FALSE;
}

u32 func_0201a278(void)
{
    return data_020a9714.totalSize;
}
