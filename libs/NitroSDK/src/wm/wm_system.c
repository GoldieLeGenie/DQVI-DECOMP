#include "wm_internal.h"

#pragma thumb on

static u16 data_020a5c80;
static UnkWmArm9Buf* data_020a5c84;
static UnkMessageQueue data_020a5c88;
static void* data_020a5ca8[10];
static UnkWmPortRecvCallback data_020a5cd0;
static u16 data_020a5d20[10][0x80] __attribute__((aligned(32)));
static u32 data_0209b318 = 0x10000;

#define WM_FIFO_FLAG (*(u16*)0x027fff96)

u32 func_02011f8c(void* buf, u16 dmaNo) {
    u32 result = func_02011fa8(buf, dmaNo, 0xf00);

    if (result != 0) {
        return result;
    }
    data_020a5c84->unk_016 = 0;
    return result;
}

u32 func_02011fa8(void* buf, u16 dmaNo, u32 size) {
    u32 enabled = OS_DisableIRQ();
    s32 i;

    if (data_020a5c80) {
        OS_RestoreIRQ(enabled);
        return 3;
    }
    if (buf == NULL) {
        OS_RestoreIRQ(enabled);
        return 6;
    }
    if (dmaNo > 3) {
        OS_RestoreIRQ(enabled);
        return 6;
    }
    if ((u32)buf & 0x1f) {
        OS_RestoreIRQ(enabled);
        return 6;
    }

    func_0209049c();
    if (!func_0209059c(10, 1)) {
        OS_RestoreIRQ(enabled);
        return 4;
    }

    DC_InvalidateRange(buf, size);
    func_0200f19c(dmaNo, buf, 0, size);

    data_020a5c84 = (UnkWmArm9Buf*)buf;
    data_020a5c84->unk_000 = (u8*)buf + 0x200;
    data_020a5c84->status = (UnkWmStatus*)((u8*)data_020a5c84->unk_000 + 0x300);
    data_020a5c84->unk_00c = (u8*)data_020a5c84->status + 0x800;
    data_020a5c84->unk_010 = (u8*)data_020a5c84->unk_00c + 0x100;

    func_02012568();

    data_020a5c84->dmaNo = dmaNo;
    data_020a5c84->connectedAidBitmap = 0;
    data_020a5c84->myAid = 0;
    {
        s32 j;
        for (j = 0; j < 16; j++) {
            data_020a5c84->portCallbackTable[j] = NULL;
            data_020a5c84->portCallbackArgument[j] = NULL;
        }
    }

    func_020913b8(&data_020a5c88, data_020a5ca8, 10);
    for (i = 0; i < 10; i++) {
        data_020a5d20[i][0] = 0x8000;
        DC_CleanRange(data_020a5d20[i], 2);
        func_020913cc(&data_020a5c88, data_020a5d20[i], 1);
    }

    func_02090550(10, (PxiCallback)func_020122dc);
    data_020a5c80 = TRUE;
    OS_RestoreIRQ(enabled);
    return 0;
}

u32 func_020120e0(void) {
    u32 result;
    u32 enabled = OS_DisableIRQ();

    if (func_02012248() != 0) {
        OS_RestoreIRQ(enabled);
        return 3;
    }
    result = func_0201228c(1, 0);
    if (result != 0) {
        return result;
    }

    func_02012568();
    func_02090550(10, NULL);
    data_020a5c84 = NULL;
    data_020a5c80 = FALSE;
    OS_RestoreIRQ(enabled);
    return 0;
}

void func_02012128(u32 id, UnkWmCallbackFunc callback) {
    data_020a5c84->callbackTable[id] = callback;
}

u32* func_02012138(void) {
    u32* buf;

    if (!func_02091428(&data_020a5c88, &buf, 0)) {
        return NULL;
    }
    DC_InvalidateRange(buf, 2);
    if (!(*(u16*)buf & 0x8000)) {
        func_02091490(&data_020a5c88, buf, 1);
        return NULL;
    }
    return buf;
}

u32 func_02012174(u16 id, u16 paramNum, ...) {
    va_list args;
    s32 i;
    s32 result;
    u32* buf = func_02012138();

    if (buf == NULL) {
        return 8;
    }
    *(u16*)buf = id;

    va_start(args, paramNum);
    for (i = 0; i < paramNum; i++) {
        buf[i + 1] = va_arg(args, u32);
    }
    va_end(args);

    DC_CleanRange(buf, 0x100);
    result = PXI_SendWordByFifo(10, (u32)buf, FALSE);
    func_020913cc(&data_020a5c88, buf, 1);
    if (result < 0) {
        return 8;
    }
    return 2;
}

u32 func_020121f0(void* data, u32 length) {
    s32 result;
    u32* buf = func_02012138();

    if (buf == NULL) {
        return 8;
    }
    MI_CpuCopyU8(data, buf, length);
    DC_CleanRange(buf, length);
    result = PXI_SendWordByFifo(10, (u32)buf, FALSE);
    func_020913cc(&data_020a5c88, buf, 1);
    if (result < 0) {
        return 8;
    }
    return 2;
}

UnkWmArm9Buf* func_0201223c(void) {
    return data_020a5c84;
}

u32 func_02012248(void) {
    if (data_020a5c80) {
        return 0;
    }
    return 3;
}

u32 func_0201225c(void) {
    u32 result = func_02012248();

    if (result != 0) {
        return result;
    }
    DC_InvalidateRange(&data_020a5c84->status->state, 2);
    if (data_020a5c84->status->state <= 1) {
        return 3;
    }
    return 0;
}

u32 func_0201228c(s32 paramNum, ...) {
    u32 result;
    u16 now;
    va_list args;

    result = func_02012248();
    if (result != 0) {
        return result;
    }
    DC_InvalidateRange(&data_020a5c84->status->state, 2);
    now = data_020a5c84->status->state;

    result = 3;
    va_start(args, paramNum);
    for (; paramNum; paramNum--) {
        if (va_arg(args, u32) == now) {
            result = 0;
        }
    }
    va_end(args);
    return result;
}

void func_020122dc(u32 tag, u32 data, BOOL err) {
    UnkWmArm9Buf* p = data_020a5c84;
    UnkWmCallback* cb = (UnkWmCallback*)data;

    if (err) {
        return;
    }

    DC_InvalidateRange(p->unk_010, 0x100);
    if (p->unk_016 == 0) {
        DC_InvalidateRange(p->status, 0x800);
    }
    if ((void*)cb != p->unk_010) {
        DC_InvalidateRange(cb, 0x100);
    }

    if (cb->apiid >= 0x2c) {
        if (cb->apiid == 0x80) {
            if (cb->errcode == 0x13) {
                OS_Terminate();
            }
            if (p->indCallback) {
                p->indCallback(cb);
            }
        } else if (cb->apiid == 0x82) {
            UnkWmPortRecvCallback* cbPort = (UnkWmPortRecvCallback*)cb;
            if (p->portCallbackTable[cbPort->port]) {
                cbPort->arg = p->portCallbackArgument[cbPort->port];
                cbPort->connectedAidBitmap = (u16)p->connectedAidBitmap;
                DC_InvalidateRange(cbPort->recvBuf, p->status->unk_072);
                p->portCallbackTable[cbPort->port](cb);
            }
        } else if (cb->apiid == 0x81) {
            UnkWmUnknownCallback* cbUnknown = (UnkWmUnknownCallback*)cb;
            cb->apiid = 0xf;
            if (cbUnknown->callback) {
                cbUnknown->callback(cb);
            }
        }
    } else {
        if (cb->apiid == 0xe) {
            UnkWmStartMPCallback* cbStartMP = (UnkWmStartMPCallback*)cb;
            if ((cbStartMP->state == 11 || cbStartMP->state == 12) && cb->errcode == 0) {
                DC_InvalidateRange(cbStartMP->recvBuf, p->status->unk_072);
            }
        }

        if (cb->apiid == 2 && cb->errcode == 0) {
            UnkWmCallbackFunc callback = p->callbackTable[cb->apiid];
            func_020120e0();
            if (callback) {
                callback(cb);
            }
            return;
        }

        if (p->callbackTable[cb->apiid]) {
            p->callbackTable[cb->apiid](cb);
            if (!data_020a5c80) {
                return;
            }
        }

        if (cb->apiid == 8 || cb->apiid == 0xc) {
            u16 state;
            u16 aid;
            u16 myAid;
            u16 reason;
            u8* macAddress;
            u8* ssid;
            u16 parentSize;
            u16 childSize;

            if (cb->apiid == 8) {
                UnkWmStartParentCallback* cbParent = (UnkWmStartParentCallback*)cb;
                state = cbParent->state;
                aid = cbParent->aid;
                myAid = 0;
                macAddress = cbParent->macAddress;
                ssid = cbParent->ssid;
                reason = cbParent->reason;
                parentSize = cbParent->parentSize;
                childSize = cbParent->childSize;
            } else if (cb->apiid == 0xc) {
                UnkWmStartConnectCallback* cbConnect = (UnkWmStartConnectCallback*)cb;
                state = cbConnect->state;
                aid = 0;
                macAddress = cbConnect->macAddress;
                ssid = NULL;
                myAid = cbConnect->aid;
                reason = cbConnect->reason;
                parentSize = cbConnect->parentSize;
                childSize = cbConnect->childSize;
            }

            if (state == 7 || state == 9 || state == 0x1a) {
                u16 i;

                if (state == 7) {
                    p->connectedAidBitmap |= (1 << aid);
                } else {
                    p->connectedAidBitmap &= ~(1 << aid);
                }
                p->myAid = myAid;

                MI_CpuSet(&data_020a5cd0, 0, sizeof(UnkWmPortRecvCallback));
                data_020a5cd0.apiid = 0x82;
                data_020a5cd0.errcode = 0;
                data_020a5cd0.state = state;
                data_020a5cd0.recvBuf = NULL;
                data_020a5cd0.data = NULL;
                data_020a5cd0.length = 0;
                data_020a5cd0.aid = aid;
                data_020a5cd0.myAid = myAid;
                data_020a5cd0.connectedAidBitmap = (u16)p->connectedAidBitmap;
                data_020a5cd0.seqNo = 0xffff;
                data_020a5cd0.reason = reason;
                MI_CpuCopyU8(macAddress, data_020a5cd0.macAddress, 6);
                if (ssid) {
                    MI_CpuCopyU16(ssid, data_020a5cd0.ssid, 24);
                } else {
                    MI_CpuFillU16(0, data_020a5cd0.ssid, 24);
                }
                data_020a5cd0.maxSendDataSize = (myAid == 0) ? parentSize : childSize;
                data_020a5cd0.maxRecvDataSize = (myAid == 0) ? childSize : parentSize;

                for (i = 0; i < 16; i++) {
                    data_020a5cd0.port = i;
                    if (p->portCallbackTable[i]) {
                        data_020a5cd0.arg = p->portCallbackArgument[i];
                        p->portCallbackTable[i](&data_020a5cd0);
                    }
                }
            }
        }
    }

    DC_InvalidateRange(p->unk_010, 0x100);
    func_02012568();
    if ((void*)cb != p->unk_010) {
        cb->apiid |= 0x8000;
        DC_CleanRange(cb, 0x100);
    }
}

void func_02012568(void) {
    u16* flag = &WM_FIFO_FLAG;

    if (*flag & 1) {
        *flag &= ~1;
    }
}

u16 func_02012580(void) {
    u16 aid;
    u32 enabled = OS_DisableIRQ();

    if (data_020a5c84 != NULL) {
        aid = data_020a5c84->myAid;
    } else {
        aid = 0;
    }
    OS_RestoreIRQ(enabled);
    return aid;
}

u16 func_020125a4(void) {
    u32 bitmap;
    u32 enabled = OS_DisableIRQ();

    if (data_020a5c84 != NULL) {
        bitmap = data_020a5c84->connectedAidBitmap;
    } else {
        bitmap = 0;
    }
    OS_RestoreIRQ(enabled);
    return (u16)bitmap;
}

u32 func_020125cc(UnkWmCallbackFunc callback) {
    u32 result;
    u32 enabled = OS_DisableIRQ();

    result = func_02012248();
    if (result != 0) {
        OS_RestoreIRQ(enabled);
        return result;
    }
    func_0201223c()->indCallback = callback;
    OS_RestoreIRQ(enabled);
    return 0;
}

u32 func_020125fc(u16 port, UnkWmCallbackFunc callback, void* arg) {
    u32 enabled;
    u32 result;
    UnkWmArm9Buf* p;
    UnkWmPortRecvCallback cbParam;

    if (callback) {
        MI_CpuSet(&cbParam, 0, sizeof(UnkWmPortRecvCallback));
        cbParam.apiid = 0x82;
        cbParam.errcode = 0;
        cbParam.state = 0x19;
        cbParam.port = port;
        cbParam.recvBuf = NULL;
        cbParam.data = NULL;
        cbParam.length = 0;
        cbParam.seqNo = 0xffff;
        cbParam.arg = arg;
        cbParam.aid = 0;
        OS_GetMacAddress(cbParam.macAddress);
    }

    enabled = OS_DisableIRQ();
    result = func_02012248();
    if (result != 0) {
        OS_RestoreIRQ(enabled);
        return result;
    }
    p = func_0201223c();
    p->portCallbackTable[port] = callback;
    p->portCallbackArgument[port] = arg;
    if (callback) {
        cbParam.connectedAidBitmap = func_020125a4();
        cbParam.myAid = func_02012580();
        callback(&cbParam);
    }
    OS_RestoreIRQ(enabled);
    return 0;
}

s32 func_02012690(void) {
    UnkWmArm9Buf* p = func_0201223c();

    if (func_0201228c(2, 7, 8) != 0) {
        return 0;
    }
    DC_InvalidateRange(&p->status->unk_00c, 4);
    if (p->status->unk_00c == 1) {
        return 0;
    }
    DC_InvalidateRange(&p->status->unk_03c, 4);
    return (p->status->unk_03c + 0x1f) & ~0x1f;
}

s32 func_020126d4(void) {
    u32 maxSize;
    UnkWmArm9Buf* p = func_0201223c();
    BOOL isParent;

    if (func_0201228c(2, 7, 8) != 0) {
        return 0;
    }
    DC_InvalidateRange(&p->status->unk_00c, 4);
    if (p->status->unk_00c == 1) {
        return 0;
    }
    DC_InvalidateRange(&p->status->unk_188, 2);
    if (p->status->unk_188 == 0) {
        isParent = TRUE;
    } else {
        isParent = FALSE;
    }
    DC_InvalidateRange(&p->status->unk_03e, 2);
    maxSize = p->status->unk_03e;
    if (isParent == TRUE) {
        DC_InvalidateRange(&p->status->unk_0f8, 2);
        return (((maxSize + 0xc) * p->status->unk_0f8 + 0x29) & ~0x1f) << 1;
    }
    return ((maxSize + 0x51) & ~0x1f) << 1;
}

u16 func_0201275c(void) {
    if (func_02012248() != 0) {
        return 0x8000;
    }
    return *(u16*)0x027ffcfa;
}

u16 func_02012778(void) {
    UnkWmArm9Buf* p = func_0201223c();

    if (func_02012248() != 0) {
        return 0;
    }
    DC_InvalidateRange(&p->status->state, 2);
    switch (p->status->state) {
    case 9:
        DC_InvalidateRange(&p->status->unk_182, 2);
        if (p->status->unk_182 == 0) {
            return 0;
        }
    case 10:
    case 11:
        DC_InvalidateRange(&p->status->unk_0bc, 2);
        return p->status->unk_0bc;
    }
    return 0;
}

u16 func_020127d8(void) {
    u8 mac[6];
    u16 sum;
    s32 i;

    OS_GetMacAddress(mac);
    for (i = 0, sum = 0; i < 6; i++) {
        sum += mac[i];
    }
    sum += *(vu32*)0x027ffc3c;
    sum *= 7;
    return (u16)(200 + (sum % 20));
}

u16 func_02012820(void) {
    u8 mac[6];
    u16 sum;
    s32 i;

    OS_GetMacAddress(mac);
    for (i = 0, sum = 0; i < 6; i++) {
        sum += mac[i];
    }
    sum += *(vu32*)0x027ffc3c;
    sum *= 13;
    return (u16)(30 + (sum % 10));
}

/* Next transfer group id, seeded once from the RTC clock */
u16 func_02012868(void) {
    if (data_0209b318 == 0x10000) {
        UnkRtcTime time;

        func_0200ffb8();
        if (func_02010040(&time) == 0) {
            data_0209b318 = (u16)(time.second + (time.minute << 8));
        }
    }
    data_0209b318 = (u16)(data_0209b318 + 1);
    return (u16)data_0209b318;
}
