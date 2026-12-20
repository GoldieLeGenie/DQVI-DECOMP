// Sound archive loader: loads sequences, banks and wave archives into a sound heap.
#include "snd_internal.h"
#include <nitro/snd/wavearc.h>

#pragma thumb on

typedef void (*UnkSndHeapCallback)(void* mem, u32 size, void* data1, u32 data2);

typedef struct UnkSndSeqInfo {
    /* 0x00 */ u32 fileId;
    /* 0x04 */ u16 bankNo;
} UnkSndSeqInfo;

typedef struct UnkSndSeqArcInfo {
    /* 0x00 */ u32 fileId;
} UnkSndSeqArcInfo;

typedef struct UnkSndBankInfo {
    /* 0x00 */ u32 fileId;
    /* 0x04 */ u16 waveArcNo[4];
} UnkSndBankInfo;

typedef struct UnkSndWaveArcInfo {
    /* 0x00 */ u32 fileId : 24;
    /* 0x00 */ u32 flags : 8;
} UnkSndWaveArcInfo;

typedef struct UnkSndInstPos {
    /* 0x00 */ u32 prgNo;
    /* 0x04 */ u32 index;
} UnkSndInstPos;

typedef struct UnkSndInstData {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u16 waveNo;
    /* 0x04 */ u16 waveArcNo;
    /* 0x06 */ u8 unk_06[6];
} UnkSndInstData;


void* func_0201b718(void* arc);
void* func_0201b728(void);
void* func_0201b734(int index);
void* func_0201b780(int index);
void* func_0201b7cc(int index);
void* func_0201b818(int index);
u32   func_0201b968(u32 fileId);
s32   func_0201b988(u32 fileId, void* dst, u32 size, u32 offset);
void* func_0201ba40(u32 fileId);
void  func_0201ba60(u32 fileId, void* mem);
void* func_0201bb58(void* heap, u32 size, UnkSndHeapCallback callback, void* data1, u32 data2);
UnkSndInstPos func_02010e24(void);
BOOL  func_02010e34(void* bank, UnkSndInstData* inst, UnkSndInstPos* pos);

int   func_0201bd24(int seqNo, u32 flags, void* heap, BOOL addToArc, void** pData);
int   func_0201bd74(int seqArcNo, u32 flags, void* heap, BOOL addToArc, void** pData);
int   func_0201bdb0(int bankNo, u32 flags, void* heap, BOOL addToArc, void** pData);
int   func_0201be78(int waveArcNo, u32 flags, void* heap, BOOL addToArc, void** pData);
void* func_0201bed4(u32 fileId, UnkSndHeapCallback callback, void* data1, u32 data2, void* heap);
void* func_0201bf38(u32 fileId, void* heap, BOOL addToArc);
void* func_0201bf7c(u32 fileId, void* heap, BOOL addToArc);
void* func_0201bfc0(u32 fileId, void* heap, BOOL addToArc);
void* func_0201c004(u32 fileId, void* heap, BOOL addToArc);
void* func_0201c048(u32 fileId, void* heap, BOOL addToArc);
void  func_0201c110(void* mem, void* arc, u32 fileId);
void  func_0201c14c(void* mem, u32 size, void* data1, u32 data2);
void  func_0201c164(void* mem, u32 size, void* data1, u32 data2);
void  func_0201c184(void* mem, u32 size, void* data1, u32 data2);
void  func_0201c1a4(void* mem, u32 size, void* data1, u32 data2);
void  func_0201c1b8(void* mem, u32 size, void* data1, u32 data2);
BOOL  func_0201c1e4(UnkSndWaveArc* waveArc, u32 index, u32 fileId, void* heap);
BOOL  func_0201c274(UnkSndWaveArc* waveArc, void* bank, int index, u32 fileId, void* heap);

BOOL func_0201bcd4(int seqArcNo, void* heap) {
    return func_0201bd74(seqArcNo, 0xFF, heap, TRUE, NULL) == 0;
}

BOOL func_0201bcf0(int bankNo, void* heap) {
    return func_0201bdb0(bankNo, 0xFF, heap, TRUE, NULL) == 0;
}

BOOL func_0201bd0c(int seqNo, u32 flags, void* heap) {
    return func_0201bd24(seqNo, flags, heap, TRUE, NULL) == 0;
}

int func_0201bd24(int seqNo, u32 flags, void* heap, BOOL addToArc, void** pData) {
    UnkSndSeqInfo* info = func_0201b734(seqNo);
    void* data;
    int result;

    if (info == NULL) {
        return 2;
    }

    result = func_0201bdb0(info->bankNo, flags, heap, addToArc, NULL);
    if (result != 0) {
        return result;
    }

    if (flags & 1) {
        data = func_0201bf38(info->fileId, heap, addToArc);
        if (data == NULL) {
            return 6;
        }
    } else {
        data = func_0201ba40(info->fileId);
    }

    if (pData != NULL) {
        *pData = data;
    }
    return 0;
}

int func_0201bd74(int seqArcNo, u32 flags, void* heap, BOOL addToArc, void** pData) {
    UnkSndSeqArcInfo* info = func_0201b780(seqArcNo);
    void* data;

    if (info == NULL) {
        return 3;
    }

    if (flags & 8) {
        data = func_0201bf7c(info->fileId, heap, addToArc);
        if (data == NULL) {
            return 7;
        }
    } else {
        data = func_0201ba40(info->fileId);
    }

    if (pData != NULL) {
        *pData = data;
    }
    return 0;
}

int func_0201bdb0(int bankNo, u32 flags, void* heap, BOOL addToArc, void** pData) {
    UnkSndBankInfo* info = func_0201b7cc(bankNo);
    void* bank;
    int i;

    if (info == NULL) {
        return 4;
    }

    if (flags & 2) {
        bank = func_0201bfc0(info->fileId, heap, addToArc);
        if (bank == NULL) {
            return 8;
        }
    } else {
        bank = func_0201ba40(info->fileId);
    }

    for (i = 0; i < 4; i++) {
        UnkSndWaveArcInfo* waveArcInfo;
        void* waveArc;
        int result;

        if (info->waveArcNo[i] == 0xFFFF) {
            continue;
        }

        waveArcInfo = func_0201b818(info->waveArcNo[i]);
        if (waveArcInfo == NULL) {
            return 5;
        }

        result = func_0201be78(info->waveArcNo[i], flags, heap, addToArc, &waveArc);
        if (result != 0) {
            return result;
        }

        if ((waveArcInfo->flags & 1) && (flags & 4)) {
            if (!func_0201c274(waveArc, bank, i, waveArcInfo->fileId, heap)) {
                return 9;
            }
        }

        if (bank != NULL && waveArc != NULL) {
            func_02010d24(bank, i, waveArc);
        }
    }

    if (pData != NULL) {
        *pData = bank;
    }
    return 0;
}

int func_0201be78(int waveArcNo, u32 flags, void* heap, BOOL addToArc, void** pData) {
    UnkSndWaveArcInfo* info = func_0201b818(waveArcNo);
    void* data;

    if (info == NULL) {
        return 5;
    }

    if (flags & 4) {
        if (info->flags & 1) {
            data = func_0201c048(info->fileId, heap, addToArc);
        } else {
            data = func_0201c004(info->fileId, heap, addToArc);
        }
        if (data == NULL) {
            return 9;
        }
    } else {
        data = func_0201ba40(info->fileId);
    }

    if (pData != NULL) {
        *pData = data;
    }
    return 0;
}

void* func_0201bed4(u32 fileId, UnkSndHeapCallback callback, void* data1, u32 data2, void* heap) {
    u32 size = func_0201b968(fileId);
    void* mem;

    if (size == 0) {
        return NULL;
    }
    if (heap == NULL) {
        return NULL;
    }

    mem = func_0201bb58(heap, size + 0x20, callback, data1, data2);
    if (mem == NULL) {
        return NULL;
    }

    if (size != func_0201b988(fileId, mem, size, 0)) {
        return NULL;
    }

    DC_CleanRange(mem, size);
    return mem;
}

void* func_0201bf38(u32 fileId, void* heap, BOOL addToArc) {
    void* data = func_0201ba40(fileId);

    if (data == NULL) {
        data = func_0201bed4(fileId, func_0201c14c, addToArc ? func_0201b728() : NULL, fileId, heap);
        if (addToArc && data != NULL) {
            func_0201ba60(fileId, data);
        }
    }
    return data;
}

void* func_0201bf7c(u32 fileId, void* heap, BOOL addToArc) {
    void* data = func_0201ba40(fileId);

    if (data == NULL) {
        data = func_0201bed4(fileId, func_0201c14c, addToArc ? func_0201b728() : NULL, fileId, heap);
        if (addToArc && data != NULL) {
            func_0201ba60(fileId, data);
        }
    }
    return data;
}

void* func_0201bfc0(u32 fileId, void* heap, BOOL addToArc) {
    void* data = func_0201ba40(fileId);

    if (data == NULL) {
        data = func_0201bed4(fileId, func_0201c164, addToArc ? func_0201b728() : NULL, fileId, heap);
        if (addToArc && data != NULL) {
            func_0201ba60(fileId, data);
        }
    }
    return data;
}

void* func_0201c004(u32 fileId, void* heap, BOOL addToArc) {
    void* data = func_0201ba40(fileId);

    if (data == NULL) {
        data = func_0201bed4(fileId, func_0201c184, addToArc ? func_0201b728() : NULL, fileId, heap);
        if (addToArc && data != NULL) {
            func_0201ba60(fileId, data);
        }
    }
    return data;
}

void* func_0201c048(u32 fileId, void* heap, BOOL addToArc) {
    static UnkSndWaveArc data_020acb14;
    u32 size;
    UnkSndWaveArc* waveArc = func_0201ba40(fileId);
    u32 tableSize;
    s32 readSize;

    if (waveArc == NULL) {

        if (func_0201b988(fileId, &data_020acb14, 0x3C, 0) != 0x3C) {
            return NULL;
        }

        tableSize = data_020acb14.waveCount * 4;
        size = tableSize * 2 + 0x3C;

        if (heap == NULL) {
            return NULL;
        }

        waveArc = func_0201bb58(heap, size + 0x20, func_0201c1a4, addToArc ? func_0201b728() : NULL, fileId);
        if (waveArc == NULL) {
            return NULL;
        }

        readSize = func_0201b988(fileId, waveArc, tableSize + 0x3C, 0);
        if (readSize != tableSize + 0x3C) {
            return NULL;
        }

        MI_CpuCopyU8(waveArc->waveOffset, &waveArc->waveOffset[waveArc->waveCount], tableSize);
        MI_CpuSet(waveArc->waveOffset, 0, tableSize);
        DC_CleanRange(waveArc, size);

        if (addToArc) {
            func_0201ba60(fileId, waveArc);
        }
    }
    return waveArc;
}

void func_0201c110(void* mem, void* arc, u32 fileId) {
    void* prev;
    int irq;

    if (arc == NULL) {
        return;
    }

    irq = OS_DisableIRQ();
    prev = func_0201b718(arc);
    if (mem == func_0201ba40(fileId)) {
        func_0201ba60(fileId, NULL);
    }
    func_0201b718(prev);
    OS_RestoreIRQ(irq);
}

void func_0201c14c(void* mem, u32 size, void* data1, u32 data2) {
    func_0201c110(mem, data1, data2);
    func_0201062c(mem, (u8*)mem + size);
}

void func_0201c164(void* mem, u32 size, void* data1, u32 data2) {
    func_0201c110(mem, data1, data2);
    func_02010644(mem, (u8*)mem + size);
    func_02010da4(mem);
}

void func_0201c184(void* mem, u32 size, void* data1, u32 data2) {
    func_0201c110(mem, data1, data2);
    func_0201065c(mem, (u8*)mem + size);
    func_02010df8(mem);
}

void func_0201c1a4(void* mem, u32 size, void* data1, u32 data2) {
    func_0201c110(mem, data1, data2);
    func_02010df8(mem);
}

void func_0201c1b8(void* mem, u32 size, void* data1, u32 data2) {
    if (mem == func_02010f50(data1, data2)) {
        func_02010f30(data1, data2, NULL);
    }
    func_0201065c(mem, (u8*)mem + size);
}

BOOL func_0201c1e4(UnkSndWaveArc* waveArc, u32 index, u32 fileId, void* heap) {
    u32 size;
    u32 offset;
    u32 end;

    if (func_02010f50(waveArc, index) != NULL) {
        return TRUE;
    }

    {
        u32 count = func_02010f2c(waveArc);
        u32 i = waveArc->waveCount + index;
        offset = waveArc->waveOffset[i];
        end = index < count - 1 ? *(waveArc->waveOffset + i + 1) : waveArc->fileSize;
    }
    size = end - offset;

    if (heap == NULL) {
        return FALSE;
    }

    heap = func_0201bb58(heap, size + 0x20, func_0201c1b8, waveArc, index);
    if (heap == NULL) {
        return FALSE;
    }

    if (size != func_0201b988(fileId, heap, size, offset)) {
        return FALSE;
    }

    DC_CleanRange(heap, size);
    func_02010f30(waveArc, index, heap);
    return TRUE;
}

BOOL func_0201c274(UnkSndWaveArc* waveArc, void* bank, int index, u32 fileId, void* heap) {
    UnkSndInstPos pos = func_02010e24();
    UnkSndInstData inst;

    if (bank == NULL) {
        return FALSE;
    }

    while (func_02010e34(bank, &inst, &pos)) {
        if (inst.type == 1 && index == inst.waveArcNo) {
            if (!func_0201c1e4(waveArc, inst.waveNo, fileId, heap)) {
                return FALSE;
            }
        }
    }
    return TRUE;
}
