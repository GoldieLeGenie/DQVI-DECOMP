// IRQ wait helper and the DMA/timer interrupt callback dispatchers.
#include <nitro/types.h>
#include <nitro/os/cpustat.h>
#include <nitro/os/thread.h>

typedef struct UnkIrqCallbackInfo {
    /* 0x00 */ void (*func)(void*);
    /* 0x04 */ u32 enable;
    /* 0x08 */ void* arg;
} UnkIrqCallbackInfo;

extern u8 data_027e0000[];                  // DTCM start (interrupt check flag at +0x3FF8)
extern OSThreadQueue data_027e0060;         // threads waiting for an interrupt
extern UnkIrqCallbackInfo data_0212cdc0[8]; // DMA 0-3 / timer 0-3 callbacks
u16 data_020a2af0[8] = {8, 9, 10, 11, 3, 4, 5, 6}; // interrupt bit of each callback slot

#define UNK_IRQ_CHECK (*(vu32*)((u32)data_027e0000 + 0x3FF8))

u32 func_02090990(u32 mask);

void func_020906f0(BOOL clear, u32 irqFlags) {
    u32 irq = OS_DisableIRQ();
    if (clear) {
        UNK_IRQ_CHECK &= ~irqFlags;
    }
    OS_RestoreIRQ(irq);

    if (irqFlags & UNK_IRQ_CHECK) {
        return;
    }

    do {
        OS_PauseThread(&data_027e0060);
    } while (!(irqFlags & UNK_IRQ_CHECK));
}

#pragma thumb on

void func_02090764(void) {
}

void func_02090768(int index) {
    u32 mask = 1 << data_020a2af0[index];
    void (*func)(void*) = data_0212cdc0[index].func;

    data_0212cdc0[index].func = NULL;
    if (func != NULL) {
        func(data_0212cdc0[index].arg);
    }

    UNK_IRQ_CHECK |= mask;

    if (!data_0212cdc0[index].enable) {
        func_02090990(mask);
    }
}

void func_020907c0(void) {
    func_02090768(0);
}

void func_020907cc(void) {
    func_02090768(1);
}

void func_020907d8(void) {
    func_02090768(2);
}

void func_020907e4(void) {
    func_02090768(3);
}

void func_020907f0(void) {
    func_02090768(4);
}

void func_020907fc(void) {
    func_02090768(5);
}

void func_02090808(void) {
    func_02090768(6);
}

void func_02090814(void) {
    func_02090768(7);
}

#pragma thumb off
