#ifndef GFD_LNKVRAM_H
#define GFD_LNKVRAM_H

#include "../nns_internal.h"

typedef struct UnkLnkVramBlock {
    u32 addr;                       /* 0x00 */
    u32 szByte;                     /* 0x04 */
    struct UnkLnkVramBlock* pPrev;  /* 0x08 */
    struct UnkLnkVramBlock* pNext;  /* 0x0C */
} UnkLnkVramBlock;

typedef struct {
    UnkLnkVramBlock* pFreeList;     /* 0x00 */
} UnkLnkVramMan;

void func_0201a314(UnkLnkVramMan* pMgr);
UnkLnkVramBlock* func_0201a31c(UnkLnkVramBlock* pArray, u32 num);
BOOL func_0201a348(UnkLnkVramMan* pMgr, UnkLnkVramBlock** ppBlockPool, u32 baseAddr, u32 szByte);
BOOL func_0201a380(UnkLnkVramMan* pMgr, UnkLnkVramBlock** ppBlockPool, u32* pRetAddr, u32 szByte);
BOOL func_0201a390(UnkLnkVramMan* pMgr, UnkLnkVramBlock** ppBlockPool, u32* pRetAddr, u32 szByte, u32 alignment);
void func_0201a46c(UnkLnkVramBlock** ppList, UnkLnkVramBlock** ppBlockPool);
BOOL func_0201a4b0(UnkLnkVramMan* pMgr, UnkLnkVramBlock** ppBlockPool, u32 baseAddr, u32 szByte);

#endif
