#pragma thumb on
#include "../gx/gx_internal.h"

#define REG_GXSTAT_V (*(vu32 *)0x04000600)
#define UNK_GXFIFO   ((void *)0x04000400)
#define UNK_IE_GXFIFO 0x200000

typedef void (*UnkDmaCallback)(void *arg);
typedef void (*UnkIrqHandler)(void);

/* data_020a4054 (0x20 bytes): geometry command DMA transfer state */
typedef struct {
    /* 0x00 */ volatile BOOL isBusy;
    /* 0x04 */ u32 dmaNo;
    /* 0x08 */ u32 src;
    /* 0x0c */ u32 size;
    /* 0x10 */ UnkDmaCallback callback;
    /* 0x14 */ void *arg;
    /* 0x18 */ volatile u32 fifoCond;
    /* 0x1c */ UnkIrqHandler fifoIntrHandler;
} UnkGxCmdDmaState;
UnkGxCmdDmaState data_020a4054;

void func_01ff8000(u32 dmaNo, const void *src, void *dest, u32 ctrl);
void func_020908e8(u32 dmaNo, UnkDmaCallback callback, void *arg);
void func_02090830(u32 mask, UnkIrqHandler handler);
UnkIrqHandler func_0209088c(u32 mask);
void func_0209096c(u32 mask);
void func_02090990(u32 mask);
void func_020909b4(u32 mask);
void func_0200f428(u32 dmaNo, u32 dmaType);
void func_0200f4b0(u32 dmaNo, u32 src, u32 size, u32 dir);
void func_0200f5a8(void);
void func_0200f620(void *arg);
void func_0200f6d8(void *arg);

static inline u32 UnkGetFifoStat(void) {
    return (REG_GXSTAT_V & 0x7000000) >> 24;
}

static inline void UnkSetFifoIntrCond(s32 cond) {
    REG_GXSTAT_V = (REG_GXSTAT_V & ~0xc0000000) | (cond << 30);
}

static inline void UnkCallCallback(UnkDmaCallback callback, void *arg) {
    if (callback) {
        callback(arg);
    }
}

/* Send geometry commands to the FIFO with DMA, refilled from the FIFO interrupt */
void func_0200f4f8(u32 dmaNo, const void *src, u32 size, UnkDmaCallback callback, void *arg) {
    u32 e;

    if (size == 0) {
        UnkCallCallback(callback, arg);
        return;
    }
    while (data_020a4054.isBusy) {
    }
    while (!(UnkGetFifoStat() & 2)) {
    }
    data_020a4054.isBusy   = TRUE;
    data_020a4054.dmaNo    = dmaNo;
    data_020a4054.src      = (u32)src;
    data_020a4054.size     = size;
    data_020a4054.callback = callback;
    data_020a4054.arg      = arg;
    func_0200f4b0(dmaNo, (u32)src, size, 0);
    func_0200f378(dmaNo);

    e = OS_DisableIRQ();
    data_020a4054.fifoCond        = (REG_GXSTAT_V & 0xc0000000) >> 30;
    data_020a4054.fifoIntrHandler = func_0209088c(UNK_IE_GXFIFO);
    REG_GXSTAT_V = (REG_GXSTAT_V & ~0xc0000000) | 0x40000000;
    func_02090830(UNK_IE_GXFIFO, func_0200f5a8);
    func_0209096c(UNK_IE_GXFIFO);
    func_0200f5a8();
    OS_RestoreIRQ(e);
}

void func_0200f5a8(void) {
    u32 src;
    u32 size;

    if (data_020a4054.size == 0) {
        return;
    }
    size = data_020a4054.size;
    if (size >= 0x1d8) {
        size = 0x1d8;
    }
    src = data_020a4054.src;
    data_020a4054.size -= size;
    data_020a4054.src += size;
    if (data_020a4054.size == 0) {
        func_020908e8(data_020a4054.dmaNo, func_0200f620, NULL);
        func_01ff8000(data_020a4054.dmaNo, (const void *)src, UNK_GXFIFO, 0xc4400000 | (size >> 2));
        func_020909b4(UNK_IE_GXFIFO);
    } else {
        func_01ff8000(data_020a4054.dmaNo, (const void *)src, UNK_GXFIFO, 0x84400000 | (size >> 2));
        func_020909b4(UNK_IE_GXFIFO);
    }
}

void func_0200f620(void *arg) {
    func_02090990(UNK_IE_GXFIFO);
    UnkSetFifoIntrCond(data_020a4054.fifoCond);
    func_02090830(UNK_IE_GXFIFO, data_020a4054.fifoIntrHandler);
    data_020a4054.isBusy = FALSE;
    UnkCallCallback(data_020a4054.callback, data_020a4054.arg);
}

/* Send geometry commands to the FIFO with a geometry-FIFO-timed DMA */
void func_0200f664(u32 dmaNo, const void *src, u32 size, UnkDmaCallback callback, void *arg) {
    if (size == 0) {
        UnkCallCallback(callback, arg);
        return;
    }
    while (data_020a4054.isBusy) {
    }
    data_020a4054.isBusy   = TRUE;
    data_020a4054.dmaNo    = dmaNo;
    data_020a4054.callback = callback;
    data_020a4054.arg      = arg;
    func_0200f428(dmaNo, 0x38000000);
    func_0200f4b0(dmaNo, (u32)src, size, 0);
    func_0200f378(dmaNo);
    func_020908e8(dmaNo, func_0200f6d8, NULL);
    func_01ff8000(dmaNo, src, UNK_GXFIFO, 0xfc400000 | (size >> 2));
}

void func_0200f6d8(void *arg) {
    data_020a4054.isBusy = FALSE;
    UnkCallCallback(data_020a4054.callback, data_020a4054.arg);
}
