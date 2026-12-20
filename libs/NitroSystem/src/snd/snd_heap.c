// Sound heap: frame heap with sections of blocks that carry a free callback.
#include "snd_internal.h"

#pragma thumb on

typedef void (*UnkSndHeapCallback)(void* mem, u32 size, void* data1, u32 data2);

typedef struct UnkSndHeap {
    /* 0x00 */ void* frmHeap;
    /* 0x04 */ UnkList sectionList;
} UnkSndHeap; // size 0x10

typedef struct UnkSndHeapSection {
    /* 0x00 */ UnkList blockList;
    /* 0x0C */ UnkLink link;
} UnkSndHeapSection; // size 0x14

typedef struct UnkSndHeapBlock {
    /* 0x00 */ UnkLink link;
    /* 0x08 */ u32 size;
    /* 0x0C */ UnkSndHeapCallback callback;
    /* 0x10 */ void* data1;
    /* 0x14 */ u32 data2;
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ u8 buffer[0];
} UnkSndHeapBlock; // size 0x20

void func_0201bae8(UnkSndHeap* heap);
void func_0201bc64(UnkList* list);
BOOL func_0201bc70(UnkSndHeap* heap, void* frmHeap);
BOOL func_0201bc94(UnkSndHeap* heap);
void func_0201bcbc(void);

UnkSndHeap* func_0201ba8c(void* startAddress, u32 size) {
    u32 endAddress = (u32)startAddress + size;
    UnkSndHeap* heap = (UnkSndHeap*)(((u32)startAddress + 3) & ~3);
    void* frmHeap;

    if ((u32)heap > endAddress) {
        return NULL;
    }
    if (endAddress - (u32)heap < sizeof(UnkSndHeap)) {
        return NULL;
    }

    frmHeap = func_02092998(heap + 1, endAddress - (u32)heap - sizeof(UnkSndHeap), 0);
    if (frmHeap == NULL) {
        return NULL;
    }

    if (!func_0201bc70(heap, frmHeap)) {
        func_020929b8(frmHeap);
        return NULL;
    }

    return heap;
}

void func_0201bad8(UnkSndHeap* heap) {
    func_0201bae8(heap);
    func_020929b8(heap->frmHeap);
}

void func_0201bae8(UnkSndHeap* heap) {
    UnkSndHeapSection* section;
    BOOL doCallback = FALSE;
    UnkSndHeapBlock* block;

    while ((section = func_020922f8(&heap->sectionList, NULL)) != NULL) {
        for (block = func_020922f8(&section->blockList, NULL); block != NULL; block = func_020922f8(&section->blockList, block)) {
            if (block->callback != NULL) {
                block->callback(block->buffer, block->size, block->data1, block->data2);
                doCallback = TRUE;
            }
        }
        func_020922ac(&heap->sectionList, section);
    }

    func_020929e4(heap->frmHeap, 3);

    if (doCallback) {
        func_0201bcbc();
    }

    func_0201bc94(heap);
}

void* func_0201bb58(UnkSndHeap* heap, u32 size, UnkSndHeapCallback callback, void* data1, u32 data2) {
    UnkSndHeapSection* section;
    UnkSndHeapBlock* block = func_020929c0(heap->frmHeap, ((size + 0x1F) & ~0x1F) + sizeof(UnkSndHeapBlock), 32);

    if (block == NULL) {
        return NULL;
    }

    section = func_020922f8(&heap->sectionList, NULL);
    block->size = size;
    block->callback = callback;
    block->data1 = data1;
    block->data2 = data2;
    func_0209221c(&section->blockList, block);
    return block->buffer;
}

s32 func_0201bb9c(UnkSndHeap* heap) {
    if (!func_02092a04(heap->frmHeap, heap->sectionList.numObjects)) {
        return -1;
    }
    if (!func_0201bc94(heap)) {
        func_02092a34(heap->frmHeap, 0);
        return -1;
    }
    return heap->sectionList.numObjects - 1;
}

void func_0201bbd0(UnkSndHeap* heap, int level) {
    UnkSndHeapSection* section;
    UnkSndHeapBlock* block = NULL;
    BOOL doCallback = FALSE;

    if (level == 0) {
        func_0201bae8(heap);
        return;
    }

    while (level < heap->sectionList.numObjects) {
        section = func_020922f8(&heap->sectionList, NULL);

        for (block = func_020922f8(&section->blockList, block); block != NULL; block = func_020922f8(&section->blockList, block)) {
            if (block->callback != NULL) {
                block->callback(block->buffer, block->size, block->data1, block->data2);
                doCallback = TRUE;
            }
        }
        func_020922ac(&heap->sectionList, section);
    }

    func_02092a34(heap->frmHeap, level);

    if (doCallback) {
        func_0201bcbc();
    }

    func_02092a04(heap->frmHeap, heap->sectionList.numObjects);
    func_0201bc94(heap);
}

void func_0201bc64(UnkList* list) {
    func_020921f4(list, 0);
}

BOOL func_0201bc70(UnkSndHeap* heap, void* frmHeap) {
    func_020921f4(&heap->sectionList, 0xC);
    heap->frmHeap = frmHeap;

    if (!func_0201bc94(heap)) {
        return FALSE;
    }
    return TRUE;
}

BOOL func_0201bc94(UnkSndHeap* heap) {
    UnkSndHeapSection* section = func_020929c0(heap->frmHeap, sizeof(UnkSndHeapSection), 4);

    if (section == NULL) {
        return FALSE;
    }

    func_0201bc64(&section->blockList);
    func_0209221c(&heap->sectionList, section);
    return TRUE;
}

void func_0201bcbc(void) {
    u32 tag = func_02010a28();
    func_020108d0(1);
    func_020109e4(tag);
}
