// Sound archive player: player setup from the archive and sequence start helpers.
#include "snd_internal.h"

#pragma thumb on

typedef struct UnkSndPlayerInfo {
    /* 0x00 */ u8 seqMax;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u16 allocChBitFlag;
    /* 0x04 */ u32 heapSize;
} UnkSndPlayerInfo;

typedef struct UnkSndSeqParam {
    /* 0x00 */ u32 fileId; // offset inside the archive for a sequence archive entry
    /* 0x04 */ u16 bankNo;
    /* 0x06 */ u8 volume;
    /* 0x07 */ u8 channelPrio;
    /* 0x08 */ u8 playerPrio;
    /* 0x09 */ u8 playerNo;
} UnkSndSeqParam;

typedef struct UnkSndSeqData {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u32 dataOffset;
} UnkSndSeqData;

void* func_0201b728(void);
void* func_0201b734(int index);
void* func_0201b780(int index);
void* func_0201b8b0(int index);
void* func_0201ba40(u32 fileId);
int   func_0201bd24(int seqNo, u32 flags, void* heap, BOOL addToArc, void** pData);
int   func_0201bdb0(int bankNo, u32 flags, void* heap, BOOL addToArc, void** pData);
UnkSndSeqParam* func_0201d698(void* seqArc, int index);
void* func_0201acc4(void* handle, int playerNo, int prio);
void  func_0201ad28(void* seqPlayer);
void  func_0201ad30(void* seqPlayer, const void* seq, u32 offset, const void* bank);
void* func_0201adcc(int playerNo, void* seqPlayer);
void  func_0201a9ac(int playerNo, int seqMax);
void  func_0201a9c0(int playerNo, u32 allocChBitFlag);
BOOL  func_0201a9d0(int playerNo, void* heap, u32 size);
void  func_0201aaa4(void* handle, int volume);
void  func_0201aab4(void* handle, int prio);
void  func_0201aadc(void* handle, int seqNo);
void  func_0201aaf0(void* handle, int seqArcNo, int index);

BOOL func_0201c428(void* handle, int playerNo, int bankNo, int playerPrio, UnkSndSeqParam* param, int seqNo);
BOOL func_0201c4bc(void* handle, int playerNo, int bankNo, int playerPrio, UnkSndSeqParam* param, UnkSndSeqData* seqArc, int seqArcNo, int index);

BOOL func_0201c2e0(void* heap) {
    int i;

    func_0201b728();

    for (i = 0; i < 32; i++) {
        UnkSndPlayerInfo* info = func_0201b8b0(i);
        if (info == NULL) {
            continue;
        }

        func_0201a9ac(i, info->seqMax);
        func_0201a9c0(i, info->allocChBitFlag);

        if (info->heapSize != 0 && heap != NULL) {
            int j;
            for (j = 0; j < info->seqMax; j++) {
                if (!func_0201a9d0(i, heap, info->heapSize)) {
                    return FALSE;
                }
            }
        }
    }

    return TRUE;
}

BOOL func_0201c33c(void* handle, int seqNo) {
    UnkSndSeqParam* info = func_0201b734(seqNo);

    if (info == NULL) {
        return FALSE;
    }
    return func_0201c428(handle, info->playerNo, info->bankNo, info->playerPrio, info, seqNo);
}

BOOL func_0201c368(void* handle, int seqArcNo, int index) {
    u32* info = func_0201b780(seqArcNo);
    UnkSndSeqData* seqArc;
    UnkSndSeqParam* param;

    if (info == NULL) {
        return FALSE;
    }

    seqArc = func_0201ba40(*info);
    if (seqArc == NULL) {
        return FALSE;
    }

    param = func_0201d698(seqArc, index);
    if (param == NULL) {
        return FALSE;
    }

    return func_0201c4bc(handle, param->playerNo, param->bankNo, param->playerPrio, param, seqArc, seqArcNo, index);
}

BOOL func_0201c3bc(void* handle, int playerNo, int bankNo, int playerPrio, int seqArcNo, int index) {
    u32* info = func_0201b780(seqArcNo);
    UnkSndSeqData* seqArc;
    UnkSndSeqParam* param;

    if (info == NULL) {
        return FALSE;
    }

    seqArc = func_0201ba40(*info);
    if (seqArc == NULL) {
        return FALSE;
    }

    param = func_0201d698(seqArc, index);
    if (param == NULL) {
        return FALSE;
    }

    if (playerPrio < 0) {
        playerPrio = param->playerPrio;
    }
    if (bankNo < 0) {
        bankNo = param->bankNo;
    }
    if (playerNo < 0) {
        playerNo = param->playerNo;
    }
    return func_0201c4bc(handle, playerNo, bankNo, playerPrio, param, seqArc, seqArcNo, index);
}

BOOL func_0201c428(void* handle, int playerNo, int bankNo, int playerPrio, UnkSndSeqParam* param, int seqNo) {
    void* seqPlayer;
    void* heap;
    UnkSndSeqData* seq;
    void* bank;

    seqPlayer = func_0201acc4(handle, playerNo, playerPrio);
    if (seqPlayer == NULL) {
        return FALSE;
    }

    heap = func_0201adcc(playerNo, seqPlayer);

    if (func_0201bdb0(bankNo, 6, heap, FALSE, &bank) != 0) {
        func_0201ad28(seqPlayer);
        return FALSE;
    }

    if (func_0201bd24(seqNo, 1, heap, FALSE, (void**)&seq) != 0) {
        func_0201ad28(seqPlayer);
        return FALSE;
    }

    func_0201ad30(seqPlayer, (u8*)seq + seq->dataOffset, 0, bank);
    func_0201aaa4(handle, param->volume);
    func_0201aab4(handle, param->channelPrio);
    func_0201aadc(handle, seqNo);
    return TRUE;
}

BOOL func_0201c4bc(void* handle, int playerNo, int bankNo, int playerPrio, UnkSndSeqParam* param, UnkSndSeqData* seqArc, int seqArcNo, int index) {
    void* seqPlayer;
    void* heap;
    void* bank;

    seqPlayer = func_0201acc4(handle, playerNo, playerPrio);
    if (seqPlayer == NULL) {
        return FALSE;
    }

    heap = func_0201adcc(playerNo, seqPlayer);

    if (func_0201bdb0(bankNo, 6, heap, FALSE, &bank) != 0) {
        func_0201ad28(seqPlayer);
        return FALSE;
    }

    func_0201ad30(seqPlayer, (u8*)seqArc + seqArc->dataOffset, param->fileId, bank);
    func_0201aaa4(handle, param->volume);
    func_0201aab4(handle, param->channelPrio);
    func_0201aaf0(handle, seqArcNo, index);
    return TRUE;
}
