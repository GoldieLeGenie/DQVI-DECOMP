// Sequence player management (second half of the player module).
#include "snd_internal.h"

#pragma thumb on

typedef struct UnkSndFader {
    /* 0x00 */ s32 origin;
    /* 0x04 */ s32 target;
    /* 0x08 */ s32 counter;
    /* 0x0C */ s32 frames;
} UnkSndFader;

struct UnkSndHandle;
struct UnkSndPlayer;
struct UnkSndPlayerHeap;

typedef struct UnkSndSeqPlayer {
    /* 0x00 */ struct UnkSndHandle* handle;
    /* 0x04 */ struct UnkSndPlayer* player;
    /* 0x08 */ struct UnkSndPlayerHeap* heap;
    /* 0x0C */ UnkLink prioLink;
    /* 0x14 */ UnkLink playerLink;
    /* 0x1C */ UnkSndFader fader;
    /* 0x2C */ u8 status;
    /* 0x2D */ u8 unk_2d;
    /* 0x2E */ u8 unk_2e;
    /* 0x2F */ u8 unk_2f;
    /* 0x30 */ u32 commandTag;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[6];
    /* 0x3C */ u8 playerNo;
    /* 0x3D */ u8 prio;
    /* 0x3E */ u16 unk_3e;
    /* 0x40 */ u8 unk_40;
    /* 0x41 */ u8 unk_41;
} UnkSndSeqPlayer;

typedef struct UnkSndHandle {
    /* 0x00 */ UnkSndSeqPlayer* player;
} UnkSndHandle;

typedef struct UnkSndPlayer {
    /* 0x00 */ UnkList playerList;
    /* 0x0C */ UnkList heapList;
    /* 0x18 */ u32 playableSeqCount;
    /* 0x1C */ u32 allocChBitFlag;
    /* 0x20 */ u32 unk_20;
} UnkSndPlayer; // size 0x24

typedef struct UnkSndPlayerHeap {
    /* 0x00 */ UnkLink link;
    /* 0x08 */ void* heap;
    /* 0x0C */ UnkSndSeqPlayer* seqPlayer;
    /* 0x10 */ int playerNo;
} UnkSndPlayerHeap;

extern UnkList data_020abb6c;           // free seq player list
extern UnkList data_020abb78;           // priority ordered seq player list
extern UnkSndPlayer data_020abfc4[];    // players

void func_0201aa50(UnkSndHandle* handle);
void func_0201bad8(void* heap);
void func_0201bae8(void* heap);
void func_0201d6d0(UnkSndFader* fader, s32 target, s32 frames);
void func_0201d6c4(UnkSndFader* fader);

void func_0201ad30(UnkSndSeqPlayer* seqPlayer, const void* seq, u32 offset, const void* bank);
void func_0201ad70(UnkSndSeqPlayer* seqPlayer, int fadeFrame);
void func_0201ada8(UnkSndSeqPlayer* seqPlayer, BOOL flag);
void* func_0201adcc(int playerNo, UnkSndSeqPlayer* seqPlayer);
void func_0201ae08(UnkSndSeqPlayer* seqPlayer);
void func_0201ae48(UnkSndPlayer* player, UnkSndSeqPlayer* seqPlayer);
void func_0201ae80(UnkSndSeqPlayer* seqPlayer);
void func_0201aebc(UnkSndSeqPlayer* seqPlayer);
UnkSndSeqPlayer* func_0201aeec(int prio);
void func_0201af38(UnkSndSeqPlayer* seqPlayer);
void func_0201af8c(UnkSndPlayerHeap* heap);
void func_0201afc0(UnkSndSeqPlayer* seqPlayer, int prio);

UnkSndSeqPlayer* func_0201acc4(UnkSndHandle* handle, int playerNo, int prio) {
    UnkSndPlayer* player = &data_020abfc4[playerNo];
    UnkSndSeqPlayer* seqPlayer;

    if (handle->player != NULL) {
        func_0201aa50(handle);
    }

    if (player->playerList.numObjects >= player->playableSeqCount) {
        seqPlayer = func_020922e8(&player->playerList, NULL);
        if (seqPlayer == NULL) {
            return NULL;
        }
        if (prio < seqPlayer->prio) {
            return NULL;
        }
        func_0201aebc(seqPlayer);
    }

    seqPlayer = func_0201aeec(prio);
    if (seqPlayer == NULL) {
        return NULL;
    }

    func_0201ae48(player, seqPlayer);
    seqPlayer->handle = handle;
    handle->player = seqPlayer;
    return seqPlayer;
}

void func_0201ad28(UnkSndSeqPlayer* seqPlayer) {
    func_0201af38(seqPlayer);
}

void func_0201ad30(UnkSndSeqPlayer* seqPlayer, const void* seq, u32 offset, const void* bank) {
    UnkSndPlayer* player = seqPlayer->player;

    func_02010498(seqPlayer->playerNo, seq, offset, bank);
    if (player->allocChBitFlag != 0) {
        func_02010500(seqPlayer->playerNo, 0xFFFF, player->allocChBitFlag);
    }
    func_0201ae08(seqPlayer);
    seqPlayer->commandTag = func_02010a28();
    seqPlayer->unk_2f = 1;
    seqPlayer->status = 1;
}

void func_0201ad70(UnkSndSeqPlayer* seqPlayer, int fadeFrame) {
    if (seqPlayer == NULL || seqPlayer->status == 0) {
        return;
    }

    if (fadeFrame == 0) {
        func_0201aebc(seqPlayer);
        return;
    }

    func_0201d6d0(&seqPlayer->fader, 0, fadeFrame);
    func_0201afc0(seqPlayer, 0);
    seqPlayer->status = 2;
}

void func_0201ada8(UnkSndSeqPlayer* seqPlayer, BOOL flag) {
    if (seqPlayer == NULL) {
        return;
    }
    if (flag == seqPlayer->unk_2e) {
        return;
    }
    func_020104c8(seqPlayer->playerNo, flag);
    seqPlayer->unk_2e = flag;
}

void* func_0201adcc(int playerNo, UnkSndSeqPlayer* seqPlayer) {
    UnkSndPlayer* player = &data_020abfc4[playerNo];
    UnkSndPlayerHeap* heap;

    heap = func_020922e8(&player->heapList, NULL);
    if (heap == NULL) {
        return NULL;
    }
    func_020922ac(&player->heapList, heap);
    heap->seqPlayer = seqPlayer;
    seqPlayer->heap = heap;
    func_0201bae8(heap->heap);
    return heap->heap;
}

void func_0201ae08(UnkSndSeqPlayer* seqPlayer) {
    seqPlayer->unk_2e = 0;
    seqPlayer->unk_2d = 0;
    seqPlayer->unk_2f = 0;
    seqPlayer->unk_34 = 0;
    seqPlayer->unk_3e = 0;
    seqPlayer->unk_40 = 0x7F;
    seqPlayer->unk_41 = 0x7F;
    func_0201d6c4(&seqPlayer->fader);
    func_0201d6d0(&seqPlayer->fader, 0x7F00, 1);
}

void func_0201ae48(UnkSndPlayer* player, UnkSndSeqPlayer* seqPlayer) {
    UnkSndSeqPlayer* next = func_020922e8(&player->playerList, NULL);

    while (next != NULL) {
        if (seqPlayer->prio < next->prio) {
            break;
        }
        next = func_020922e8(&player->playerList, next);
    }

    func_02092274(&player->playerList, next, seqPlayer);
    seqPlayer->player = player;
}

void func_0201ae80(UnkSndSeqPlayer* seqPlayer) {
    UnkSndSeqPlayer* next = func_020922e8(&data_020abb78, NULL);

    while (next != NULL) {
        if (seqPlayer->prio < next->prio) {
            break;
        }
        next = func_020922e8(&data_020abb78, next);
    }

    func_02092274(&data_020abb78, next, seqPlayer);
}

void func_0201aebc(UnkSndSeqPlayer* seqPlayer) {
    if (seqPlayer->status == 2) {
        func_020104e0(seqPlayer->playerNo, -723);
    }
    func_02010484(seqPlayer->playerNo);
    func_0201af38(seqPlayer);
}

UnkSndSeqPlayer* func_0201aeec(int prio) {
    UnkSndSeqPlayer* seqPlayer = func_020922e8(&data_020abb6c, NULL);

    if (seqPlayer == NULL) {
        seqPlayer = func_020922e8(&data_020abb78, NULL);
        if (prio < seqPlayer->prio) {
            return NULL;
        }
        func_0201aebc(seqPlayer);
    }

    func_020922ac(&data_020abb6c, seqPlayer);
    seqPlayer->prio = prio;
    func_0201ae80(seqPlayer);
    return seqPlayer;
}

void func_0201af38(UnkSndSeqPlayer* seqPlayer) {
    UnkSndPlayer* player;

    if (seqPlayer->handle != NULL) {
        seqPlayer->handle->player = NULL;
        seqPlayer->handle = NULL;
    }

    player = seqPlayer->player;
    func_020922ac(&player->playerList, seqPlayer);
    seqPlayer->player = NULL;

    if (seqPlayer->heap != NULL) {
        func_0209221c(&player->heapList, seqPlayer->heap);
        seqPlayer->heap->seqPlayer = NULL;
        seqPlayer->heap = NULL;
    }

    func_020922ac(&data_020abb78, seqPlayer);
    func_0209221c(&data_020abb6c, seqPlayer);
    seqPlayer->status = 0;
}

void func_0201af8c(UnkSndPlayerHeap* heap) {
    if (heap->heap == NULL) {
        return;
    }

    func_0201bad8(heap->heap);

    if (heap->seqPlayer != NULL) {
        heap->seqPlayer->heap = NULL;
    } else {
        func_020922ac(&data_020abfc4[heap->playerNo].heapList, heap);
    }
}

void func_0201afc0(UnkSndSeqPlayer* seqPlayer, int prio) {
    UnkSndPlayer* player = seqPlayer->player;

    if (player != NULL) {
        func_020922ac(&player->playerList, seqPlayer);
        seqPlayer->player = NULL;
    }

    func_020922ac(&data_020abb78, seqPlayer);
    seqPlayer->prio = prio;

    if (player != NULL) {
        func_0201ae48(player, seqPlayer);
    }

    func_0201ae80(seqPlayer);
}
