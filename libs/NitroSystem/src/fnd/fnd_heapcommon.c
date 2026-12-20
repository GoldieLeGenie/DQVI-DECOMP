#include "fnd_types.h"

#pragma thumb on

BOOL       data_0212d1bc; // root heap list initialized
UnkFndList data_0212d1c0; // root heap list

/* Recursively finds the heap (in list or its children) whose memory range contains memBlock. */
UnkFndHeapHead* func_02092308(UnkFndList* list, const void* memBlock) {
    UnkFndHeapHead* heap = NULL;

    while ((heap = func_020922e8(list, heap)) != NULL) {
        if (heap->unk_18 <= memBlock && memBlock < heap->unk_1c) {
            UnkFndHeapHead* child = func_02092308(&heap->unk_0c, memBlock);

            if (child != NULL) {
                return child;
            }
            return heap;
        }
    }
    return NULL;
}

/* Returns the list a heap at this address must be registered in. */
UnkFndList* func_02092348(void* heap) {
    UnkFndList* list = &data_0212d1c0;
    UnkFndHeapHead* containHeap = func_02092308(list, heap);

    if (containHeap != NULL) {
        list = &containHeap->unk_0c;
    }
    return list;
}

void func_02092364(UnkFndHeapHead* heap, u32 signature, void* start, void* end, u16 option) {
    heap->unk_00 = signature;
    heap->unk_18 = start;
    heap->unk_1c = end;
    heap->unk_20 = 0;
    heap->unk_20 &= ~0xff;
    heap->unk_20 |= option & 0xff;
    func_020921f4(&heap->unk_0c, 4);
    if (!data_0212d1bc) {
        func_020921f4(&data_0212d1c0, 4);
        data_0212d1bc = TRUE;
    }
    func_0209221c(func_02092348(heap), heap);
}

void func_020923c0(UnkFndHeapHead* heap) {
    func_020922ac(func_02092348(heap), heap);
}
