#include "snd_internal.h"

#pragma thumb on

UnkSndAlarm data_020a5ba0[8];

void func_02010bb4(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        data_020a5ba0[i].func = NULL;
        data_020a5ba0[i].arg = NULL;
        data_020a5ba0[i].id = 0;
    }
}

void func_02010bd0(s32 no) {
    UnkSndAlarm* alarm = &data_020a5ba0[no];
    alarm->id++;
}

u8 func_02010be4(s32 no, UnkSndAlarmHandler func, void* arg) {
    UnkSndAlarm* alarm = &data_020a5ba0[no];

    alarm->func = func;
    alarm->arg = arg;
    alarm->id++;
    return alarm->id;
}

void func_02010c04(s32 data) {
    s32 no = data & 0xff;
    u8 id = (u8)(data >> 8);
    UnkSndAlarm* alarm = &data_020a5ba0[no];

    if (id != alarm->id) {
        return;
    }
    if (alarm->func == NULL) {
        return;
    }
    alarm->func(alarm->arg);
}
