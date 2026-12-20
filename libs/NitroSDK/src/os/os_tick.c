#include "os_internal.h"

#pragma thumb on

#define REG_TM0CNT_L (*(vu16*)0x04000100)
#define REG_TM0CNT_H (*(vu16*)0x04000102)

#define IRQ_TIMER0 (1 << 3)

u16  data_0212d17c; // initialized
BOOL data_0212d180; // timer needs a reset
vu64 data_0212d184; // tick counter

void func_02091dd0(u32 timerNo);
void func_02091e3c(void);

// Starts the system tick counter on timer 0
void func_02091de4(void) {
    if (data_0212d17c) {
        return;
    }
    data_0212d17c = TRUE;

    func_02091dd0(0);

    data_0212d184 = 0;

    REG_TM0CNT_H = 0;
    REG_TM0CNT_L = 0;
    REG_TM0CNT_H = 0xc1;

    func_02090830(IRQ_TIMER0, func_02091e3c);
    func_0209096c(IRQ_TIMER0);

    data_0212d180 = FALSE;
}

// Returns whether the tick counter has been started
u16 func_02091e30(void) {
    return data_0212d17c;
}

// Timer 0 interrupt handler
void func_02091e3c(void) {
    data_0212d184++;

    if (data_0212d180) {
        REG_TM0CNT_H = 0;
        REG_TM0CNT_L = 0;
        REG_TM0CNT_H = 0xc1;
        data_0212d180 = FALSE;
    }

    func_0209091c(0, (void (*)(void*))func_02091e3c, NULL);
}

// Returns the system tick
u64 func_02091e7c(void) {
    vu16 countL;
    vu64 countH;
    u32  prev = OS_DisableIRQ();

    countL = REG_TM0CNT_L;
    countH = data_0212d184 & 0x0000ffffffffffffULL;

    if ((REG_IF & IRQ_TIMER0) && !(countL & 0x8000)) {
        countH++;
    }

    OS_RestoreIRQ(prev);
    return (countH << 16) | countL;
}

// Returns the low 16 bits of the system tick
u16 func_02091ef0(void) {
    return REG_TM0CNT_L;
}
