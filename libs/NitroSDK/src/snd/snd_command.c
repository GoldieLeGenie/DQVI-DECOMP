#include "snd_internal.h"

#pragma thumb on

/* Command manager state: separate file statics (each one gets its own alias class, which lets the
   scheduler move the command-table load past the recvIndex store). The definition order gives the
   .bss layout under -ipa file. */
static u32            data_020a40c4; /* finished tag */
static u32            data_020a40e0; /* current tag */
static UnkSndCommand* data_020a40d0; /* free list end */
static UnkSndCommand* data_020a40c8; /* reserve list */
static UnkSndCommand* data_020a40c0; /* free list */
static UnkSndCommand* data_020a40cc; /* reserve list end */
static s32            data_020a40d4; /* receive index */
static s32            data_020a40d8; /* send index */
static s32            data_020a40dc; /* send count */
static UnkSndCommand* data_020a40e4[9];
static UnkSndSharedWork data_020a4120 __attribute__((aligned(32)));
static UnkSndCommand data_020a43a0[256] __attribute__((aligned(32)));
extern UnkSndSharedWork* data_020a5c00;


void func_0201071c(void) {
    s32 i;

    func_02010b00();
    data_020a40c0 = data_020a43a0;
    for (i = 0; i < 255; i++) {
        data_020a43a0[i].next = &data_020a43a0[i + 1];
    }
    data_020a43a0[255].next = NULL;
    data_020a40d0 = &data_020a43a0[255];
    data_020a40c8 = NULL;
    data_020a40cc = NULL;
    data_020a40dc = 0;
    data_020a40d4 = 0;
    data_020a40d8 = 0;
    data_020a40e0 = 1;
    data_020a40c4 = 0;
    data_020a5c00 = &data_020a4120;
    func_02010c88(&data_020a4120);

    {
        UnkSndCommand* cmd = func_0201084c(1);
        if (cmd == NULL) {
            return;
        }
        cmd->id = 29;
        cmd->arg[0] = (u32)data_020a5c00;
        func_020108a8(cmd);
        func_020108d0(1);
    }
}

UnkSndCommand* func_020107a4(u32 flags) {
    u32 enabled = OS_DisableIRQ();
    UnkSndCommand* head;
    UnkSndCommand* tail;

    if (flags & 1) {
        while (data_020a40c4 == func_02010c70()) {
            OS_RestoreIRQ(enabled);
            OS_Delay(100);
            enabled = OS_DisableIRQ();
        }
    } else if (data_020a40c4 == func_02010c70()) {
        OS_RestoreIRQ(enabled);
        return NULL;
    }

    head = data_020a40e4[data_020a40d4];
    data_020a40d4++;
    if (data_020a40d4 > 8) {
        data_020a40d4 = 0;
    }

    tail = head;
    while (tail->next != NULL) {
        tail = tail->next;
    }

    if (data_020a40d0 != NULL) {
        data_020a40d0->next = head;
    } else {
        data_020a40c0 = head;
    }
    data_020a40d0 = tail;
    data_020a40dc--;
    data_020a40c4++;

    OS_RestoreIRQ(enabled);
    return head;
}

UnkSndCommand* func_0201084c(u32 flags) {
    UnkSndCommand* cmd;

    if (!func_02010b84()) {
        return NULL;
    }
    cmd = func_02010b54();
    if (cmd != NULL) {
        return cmd;
    }
    if (!(flags & 1)) {
        return NULL;
    }

    if (func_02010ad0() > 0) {
        while (func_020107a4(0) != NULL) {
        }
        cmd = func_02010b54();
        if (cmd != NULL) {
            return cmd;
        }
    } else {
        func_020108d0(1);
    }

    func_02010b3c();
    do {
        func_020107a4(1);
        cmd = func_02010b54();
    } while (cmd == NULL);
    return cmd;
}

void func_020108a8(UnkSndCommand* cmd) {
    u32 enabled = OS_DisableIRQ();

    if (data_020a40cc == NULL) {
        data_020a40c8 = cmd;
        data_020a40cc = cmd;
    } else {
        data_020a40cc->next = cmd;
        data_020a40cc = cmd;
    }
    cmd->next = NULL;

    OS_RestoreIRQ(enabled);
}

BOOL func_020108d0(u32 flags) {
    u32 enabled = OS_DisableIRQ();

    if (data_020a40c8 == NULL) {
        OS_RestoreIRQ(enabled);
        return TRUE;
    }

    if (data_020a40dc >= 8) {
        if (!(flags & 1)) {
            OS_RestoreIRQ(enabled);
            return FALSE;
        }
        do {
            func_020107a4(1);
        } while (data_020a40dc >= 8);

        if (data_020a40c8 == NULL) {
            OS_RestoreIRQ(enabled);
            return TRUE;
        }
    }

    DC_PurgeRange(data_020a43a0, sizeof(data_020a43a0));
    if (PXI_SendWordByFifo(7, (u32)data_020a40c8, FALSE) < 0) {
        if (!(flags & 1)) {
            OS_RestoreIRQ(enabled);
            return FALSE;
        }
        while (data_020a40dc >= 8 || PXI_SendWordByFifo(7, (u32)data_020a40c8, FALSE) < 0) {
            OS_RestoreIRQ(enabled);
            func_020107a4(0);
            enabled = OS_DisableIRQ();
            DC_PurgeRange(data_020a43a0, sizeof(data_020a43a0));
            if (data_020a40c8 == NULL) {
                OS_RestoreIRQ(enabled);
                return TRUE;
            }
        }
    }

    data_020a40e4[data_020a40d8] = data_020a40c8;
    data_020a40d8++;
    if (data_020a40d8 > 8) {
        data_020a40d8 = 0;
    }
    data_020a40c8 = NULL;
    data_020a40cc = NULL;
    data_020a40dc++;
    data_020a40e0++;

    OS_RestoreIRQ(enabled);

    if (flags & 2) {
        func_02010b3c();
    }
    return TRUE;
}

void func_020109e4(u32 tag) {
    if (func_02010a48(tag)) {
        return;
    }
    while (func_020107a4(0) != NULL) {
    }
    if (func_02010a48(tag)) {
        return;
    }
    func_02010b3c();
    if (func_02010a48(tag)) {
        return;
    }
    do {
        func_020107a4(1);
    } while (!func_02010a48(tag));
}

u32 func_02010a28(void) {
    u32 tag;
    u32 enabled = OS_DisableIRQ();

    if (data_020a40c8 == NULL) {
        tag = data_020a40c4;
    } else {
        tag = data_020a40e0;
    }
    OS_RestoreIRQ(enabled);
    return tag;
}

BOOL func_02010a48(u32 tag) {
    BOOL result;
    u32 enabled = OS_DisableIRQ();

    if (tag > data_020a40c4) {
        if (tag - data_020a40c4 < 0x80000000) {
            result = FALSE;
        } else {
            result = TRUE;
        }
    } else {
        if (data_020a40c4 - tag < 0x80000000) {
            result = TRUE;
        } else {
            result = FALSE;
        }
    }
    OS_RestoreIRQ(enabled);
    return result;
}

s32 func_02010a88(void) {
    u32 enabled = OS_DisableIRQ();
    s32 count = 0;
    UnkSndCommand* cmd;

    for (cmd = data_020a40c0; cmd != NULL; cmd = cmd->next) {
        count++;
    }
    OS_RestoreIRQ(enabled);
    return count;
}

s32 func_02010aac(void) {
    u32 enabled = OS_DisableIRQ();
    s32 count = 0;
    UnkSndCommand* cmd;

    for (cmd = data_020a40c8; cmd != NULL; cmd = cmd->next) {
        count++;
    }
    OS_RestoreIRQ(enabled);
    return count;
}

s32 func_02010ad0(void) {
    s32 freeCount = func_02010a88();
    s32 reserveCount = func_02010aac();
    return 256 - freeCount - reserveCount;
}

void func_02010ae8(u32 tag, u32 data, BOOL err) {
    u32 enabled = OS_DisableIRQ();
    func_02010c04(data);
    OS_RestoreIRQ(enabled);
}

void func_02010b00(void) {
    func_02090550(7, func_02010ae8);
    if (!func_02010b84()) {
        return;
    }
    while (!func_0209059c(7, 1)) {
        OS_Delay(100);
    }
}

void func_02010b3c(void) {
    while (PXI_SendWordByFifo(7, 0, FALSE) < 0) {
    }
}

UnkSndCommand* func_02010b54(void) {
    UnkSndCommand* cmd;
    u32 enabled = OS_DisableIRQ();

    cmd = data_020a40c0;
    if (cmd == NULL) {
        OS_RestoreIRQ(enabled);
        return NULL;
    }
    data_020a40c0 = cmd->next;
    if (data_020a40c0 == NULL) {
        data_020a40d0 = NULL;
    }
    OS_RestoreIRQ(enabled);
    return cmd;
}

BOOL func_02010b84(void) {
    u32 enabled;
    u32 result;

    if (!func_020913a4()) {
        return TRUE;
    }
    enabled = OS_DisableIRQ();
    *(vu32*)0x04fff200 = 0x10;
    result = *(vu32*)0x04fff200;
    OS_RestoreIRQ(enabled);
    return result ? TRUE : FALSE;
}
