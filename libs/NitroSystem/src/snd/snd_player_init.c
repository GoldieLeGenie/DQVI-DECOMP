#include "../nns_internal.h"

#pragma thumb on

typedef struct {
    void* prevObject;                       /* 0x00 */
    void* nextObject;                       /* 0x04 */
} UnkFndLink;

typedef struct {
    void* headObject;                       /* 0x00 */
    void* tailObject;                       /* 0x04 */
    u16 numObjects;                         /* 0x08 */
    u16 offset;                             /* 0x0A */
} UnkFndList;

typedef struct {
    u8 unk_00[0x10];                        /* 0x00 */
} UnkSndFader;

typedef struct {
    u8 unk_00[0x20];
    u8 volume;                              /* 0x20 */
} UnkSndPlayerGroup;

struct UnkSndHandle;

typedef struct UnkSndSeqPlayer {
    struct UnkSndHandle* handle;            /* 0x00 */
    UnkSndPlayerGroup* player;              /* 0x04 */
    u8 unk_08[0x14 - 0x08];                 /* 0x08 */
    UnkFndLink prioLink;                    /* 0x14 */
    UnkSndFader fader;                      /* 0x1C */
    u8 status;                              /* 0x2C */
    u8 startedFlag;                         /* 0x2D */
    u8 unk_2e;                              /* 0x2E */
    u8 updateFlag;                          /* 0x2F */
    u32 commandTag;                         /* 0x30 */
    u16 seqType;                            /* 0x34 */
    u16 unk_36;                             /* 0x36 */
    u16 seqNo;                              /* 0x38 */
    u16 seqArcIndex;                        /* 0x3A */
    u8 playerNo;                            /* 0x3C */
    u8 unk_3d;                              /* 0x3D */
    s16 extVolume;                          /* 0x3E */
    u8 initVolume;                          /* 0x40 */
    u8 volume;                              /* 0x41 */
    u8 unk_42[2];                           /* 0x42 */
} UnkSndSeqPlayer;

typedef struct UnkSndHandle {
    UnkSndSeqPlayer* volatile player;       /* 0x00 */
} UnkSndHandle;

typedef struct {
    UnkFndList playerList;                  /* 0x00 */
    UnkFndList heapList;                    /* 0x0C */
    u32 playableSeqCount;                   /* 0x18 */
    u32 allocSize;                          /* 0x1C */
    u8 volume;                              /* 0x20 */
    u8 unk_21[3];                           /* 0x21 */
} UnkSndPlayerGroupState;

typedef struct {
    UnkFndLink link;                        /* 0x00 */
    void* heap;                             /* 0x08 */
    u32 unk_0c;                             /* 0x0C */
    int playerNo;                           /* 0x10 */
} UnkSndPlayerHeap;

UnkFndList data_020abb6c;               /* free player list */
UnkFndList data_020abb78;               /* priority player list */
UnkSndSeqPlayer data_020abb84[16];
UnkSndPlayerGroupState data_020abfc4[32];
extern const s16 data_02099770[];

void func_020921f4(UnkFndList* list, u16 offset);
void func_0209221c(UnkFndList* list, void* object);
void* func_020922e8(UnkFndList* list, void* object);
void* func_0201bb58(void* heap, u32 size, void (*callback)(void*, u32, u32, u32), u32 data1, u32 data2);
void* func_0201ba8c(void* buffer, u32 size);
void func_0201af8c(void* mem, u32 size, u32 data1, u32 data2);
void func_0201ad70(UnkSndSeqPlayer* player);
void func_0201ada8(UnkSndSeqPlayer* player, BOOL flag);
void func_020104f0(u32 playerNo, int fadeFrame);
BOOL func_02010c4c(u32 playerNo);
u32 func_02010c30(void);
BOOL func_02010a48(u32 tag);
void func_0201af38(UnkSndSeqPlayer* player);
void func_0201d708(UnkSndFader* fader);
int func_0201d6e8(UnkSndFader* fader);
BOOL func_0201d718(UnkSndFader* fader);
void func_020104e0(u32 playerNo, int volume);
void func_0201aebc(UnkSndSeqPlayer* player);
void func_020104b4(u32 playerNo);

void func_0201a9ac(int playerNo, int seqCount)
{
    data_020abfc4[playerNo].playableSeqCount = (u16)seqCount;
}

void func_0201a9c0(int playerNo, u32 size)
{
    data_020abfc4[playerNo].allocSize = size;
}

BOOL func_0201a9d0(int playerNo, void* heap, u32 size)
{
    UnkSndPlayerHeap* playerHeap;
    void* buffer;

    playerHeap = func_0201bb58(heap, size + sizeof(UnkSndPlayerHeap), func_0201af8c, 0, 0);
    if (playerHeap == NULL) {
        return FALSE;
    }
    playerHeap->unk_0c = 0;
    playerHeap->playerNo = playerNo;
    playerHeap->heap = NULL;

    buffer = func_0201ba8c(playerHeap + 1, size);
    if (buffer == NULL) {
        return FALSE;
    }
    playerHeap->heap = buffer;
    func_0209221c(&data_020abfc4[playerNo].heapList, playerHeap);
    return TRUE;
}

void func_0201aa30(UnkSndHandle* handle)
{
    func_0201ad70(handle->player);
}

void func_0201aa3c(UnkSndHandle* handle, BOOL flag)
{
    func_0201ada8(handle->player, flag);
}

void func_0201aa48(UnkSndHandle* handle)
{
    handle->player = NULL;
}

void func_0201aa50(UnkSndHandle* handle)
{
    if (handle->player == NULL) {
        return;
    }
    handle->player->handle = NULL;
    handle->player = NULL;
}

int func_0201aa60(u16 seqNo)
{
    int count = 0;
    UnkSndSeqPlayer* player = func_020922e8(&data_020abb78, NULL);

    while (player != NULL) {
        if (player->seqType == 1 && player->seqNo == seqNo) {
            count++;
        }
        player = func_020922e8(&data_020abb78, player);
    }
    return count;
}

void func_0201aa94(UnkSndHandle* handle, u8 volume)
{
    if (handle->player != NULL) {
        handle->player->volume = volume;
    }
}

void func_0201aaa4(UnkSndHandle* handle, u8 volume)
{
    if (handle->player != NULL) {
        handle->player->initVolume = volume;
    }
}

void func_0201aab4(UnkSndHandle* handle, int fadeFrame)
{
    if (handle->player == NULL) {
        return;
    }
    func_020104f0(handle->player->playerNo, fadeFrame);
}

void func_0201aac8(UnkSndHandle* handle, u32 trackBitMask, u32 chBitMask)
{
    if (handle->player == NULL) {
        return;
    }
    func_02010500(handle->player->playerNo, trackBitMask, chBitMask);
}

void func_0201aadc(UnkSndHandle* handle, u16 seqNo)
{
    if (handle->player == NULL) {
        return;
    }
    handle->player->seqType = 1;
    handle->player->seqNo = seqNo;
}

void func_0201aaf0(UnkSndHandle* handle, u16 seqArcNo, u16 index)
{
    if (handle->player == NULL) {
        return;
    }
    handle->player->seqType = 2;
    handle->player->seqNo = seqArcNo;
    handle->player->seqArcIndex = index;
}

BOOL func_0201ab0c(UnkSndHandle* handle)
{
    UnkSndSeqPlayer* player;

    if (handle->player == NULL) {
        return FALSE;
    }
    player = handle->player;
    if (!player->startedFlag) {
        return FALSE;
    }
    return func_02010c4c(player->playerNo);
}

void func_0201ab34(void)
{
    int i;
    UnkSndSeqPlayer* player;
    UnkSndPlayerGroupState* group;

    func_020921f4(&data_020abb78, 0x14);
    func_020921f4(&data_020abb6c, 0x14);

    player = data_020abb84;
    for (i = 0; i < 16; i++, player++) {
        player->status = 0;
        player->playerNo = i;
        func_0209221c(&data_020abb6c, player);
    }

    group = data_020abfc4;
    for (i = 0; i < 32; i++, group++) {
        func_020921f4(&group->playerList, 0xc);
        func_020921f4(&group->heapList, 0);
        group->volume = 0x7f;
        group->playableSeqCount = 1;
        group->allocSize = 0;
    }
}

void func_0201abac(void)
{
    UnkSndSeqPlayer* player;
    UnkSndSeqPlayer* next;
    int volume;
    u32 status;
    int seqVol, initVol, groupVol;

    status = func_02010c30();
    player = func_020922e8(&data_020abb78, NULL);

    while (player != NULL) {
        next = func_020922e8(&data_020abb78, player);

        if (!player->startedFlag) {
            if (func_02010a48(player->commandTag)) {
                player->startedFlag = TRUE;
            }
        }

        if (player->startedFlag && !(status & (1 << player->playerNo))) {
            func_0201af38(player);
        } else {
            func_0201d708(&player->fader);
            seqVol = data_02099770[player->volume];
            initVol = data_02099770[player->initVolume];
            groupVol = data_02099770[player->player->volume];
            volume = data_02099770[func_0201d6e8(&player->fader) >> 8];
            volume += initVol + seqVol + groupVol;
            if (volume < -0x8000) {
                volume = -0x8000;
            } else if (volume > 0x7fff) {
                volume = 0x7fff;
            }
            if (volume != player->extVolume) {
                func_020104e0(player->playerNo, volume);
                player->extVolume = volume;
            }
            if (player->status == 2 && func_0201d718(&player->fader)) {
                func_0201aebc(player);
            }
            if (player->updateFlag) {
                func_020104b4(player->playerNo);
                player->updateFlag = FALSE;
            }
        }
        player = next;
    }
}
