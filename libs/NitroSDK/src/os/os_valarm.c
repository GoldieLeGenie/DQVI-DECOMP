#include "os_internal.h"

#pragma thumb on

typedef struct UnkVAlarmState {
    /* 0x00 */ u16   active;
    /* 0x04 */ s32   unk_04;
    /* 0x08 */ s32   unk_08;
    /* 0x0c */ void* head;
    /* 0x10 */ void* tail;
} UnkVAlarmState;

UnkVAlarmState data_0212d18c;

#define IRQ_VCOUNT (1 << 2)

void OS_VAlarmSystemInit(void) {
    if (data_0212d18c.active == FALSE) {
        data_0212d18c.active = TRUE;

        data_0212d18c.head = NULL;
        data_0212d18c.tail = NULL;

        func_02090990(IRQ_VCOUNT);

        data_0212d18c.unk_08 = 0;
        data_0212d18c.unk_04 = 0;
    }
}
