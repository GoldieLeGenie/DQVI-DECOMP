#include "gfd_lnkvram.h"

#pragma thumb on

typedef struct {
    UnkLnkVramMan mgr;              /* 0x00 */
    UnkLnkVramBlock* pBlockPool;    /* 0x04 */
    u32 szByte;                     /* 0x08 */
    void* pWork;                    /* 0x0C */
    u32 szWork;                     /* 0x10 */
} UnkLnkPlttVramManager;

typedef u32 (*UnkAllocPlttVramFunc)(u32 szByte, BOOL is4pltt, u32 opt);
typedef int (*UnkFreePlttVramFunc)(u32 key);

UnkLnkPlttVramManager data_020a9744;
extern UnkAllocPlttVramFunc data_0209b5a0;
extern UnkFreePlttVramFunc data_0209b5a4;

void func_0201a818(void);
u32 func_0201a764(u32 szByte, BOOL is4pltt, u32 opt);
int func_0201a7e8(u32 plttKey);

u32 func_0201a728(u32 numMemBlk)
{
    return numMemBlk * sizeof(UnkLnkVramBlock);
}

void func_0201a72c(u32 szByte, void* pManagementWork, u32 szManagementWork, BOOL useAsDefault)
{
    UnkLnkPlttVramManager* pMgr = &data_020a9744;

    pMgr->szByte = szByte;
    pMgr->pWork = pManagementWork;
    pMgr->szWork = szManagementWork;
    func_0201a818();

    if (useAsDefault) {
        data_0209b5a0 = func_0201a764;
        data_0209b5a4 = func_0201a7e8;
    }
}

u32 func_0201a764(u32 szByte, BOOL is4pltt, u32 opt)
{
    u32 addr;
    BOOL result;
    u32 sz = (szByte == 0) ? 8 : ((szByte + 7) & ~7);

    if (sz >= 0x7fff8) {
        return 0;
    }

    if (is4pltt) {
        result = func_0201a390(&data_020a9744.mgr, &data_020a9744.pBlockPool, &addr, sz, 8);
        if (addr + sz > 0x10000) {
            func_0201a4b0(&data_020a9744.mgr, &data_020a9744.pBlockPool, addr, sz);
            return 0;
        }
    } else {
        result = func_0201a390(&data_020a9744.mgr, &data_020a9744.pBlockPool, &addr, sz, 16);
    }
    if (result) {
        return ((sz >> 3) << 16) | ((addr >> 3) & 0xffff);
    }
    return 0;
}

int func_0201a7e8(u32 plttKey)
{
    u32 addr = (plttKey & 0xffff) << 3;
    u32 szByte = ((plttKey & 0xffff0000) >> 16) << 3;
    BOOL result = func_0201a4b0(&data_020a9744.mgr, &data_020a9744.pBlockPool, addr, szByte);

    return result ? 0 : 1;
}

void func_0201a818(void)
{
    data_020a9744.pBlockPool = func_0201a31c(data_020a9744.pWork, data_020a9744.szWork / sizeof(UnkLnkVramBlock));
    func_0201a314(&data_020a9744.mgr);
    func_0201a348(&data_020a9744.mgr, &data_020a9744.pBlockPool, 0, data_020a9744.szByte);
    func_0201a46c(&data_020a9744.mgr.pFreeList, &data_020a9744.pBlockPool);
}
