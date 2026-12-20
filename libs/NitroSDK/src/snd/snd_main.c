#include "snd_internal.h"

#pragma thumb on

BOOL data_020a40a4;
UnkMutex data_020a40a8;

void SND_Init(void) {
    if (data_020a40a4) {
        return;
    }
    data_020a40a4 = TRUE;
    OS_InitMutex(&data_020a40a8);
    func_0201071c();
    func_02010bb4();
}

void func_020106fc(void) {
    OS_LockMutex(&data_020a40a8);
}

void func_0201070c(void) {
    OS_UnlockMutex(&data_020a40a8);
}
