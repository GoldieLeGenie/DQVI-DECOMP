#include "snd_internal.h"

#pragma thumb on

void func_02010484(u32 arg0) {
    func_020106ac(1, arg0, 0, 0, 0);
}

void func_02010498(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    func_020106ac(2, arg0, arg1, arg2, arg3);
}

void func_020104b4(u32 arg0) {
    func_020106ac(3, arg0, 0, 0, 0);
}

void func_020104c8(u32 arg0, u32 arg1) {
    func_020106ac(4, arg0, arg1, 0, 0);
}

void func_020104e0(u32 arg0, u32 arg1) {
    func_02010690(arg0, 6, arg1, 2);
}

void func_020104f0(u32 arg0, u32 arg1) {
    func_02010690(arg0, 4, arg1, 1);
}

void func_02010500(u32 arg0, u32 arg1, u32 arg2) {
    func_020106ac(9, arg0, arg1, arg2, 0);
}

void func_02010518(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    func_020106ac(12, arg0, arg1, arg2, arg3);
}

void func_02010534(u32 arg0, u32 arg1, u32 alarmMask, u32 arg3) {
    s32 i;
    u32 mask = alarmMask;

    for (i = 0; i < 8 && mask != 0; i++, mask >>= 1) {
        if (mask & 1) {
            func_02010bd0(i);
        }
    }
    func_020106ac(13, arg0, arg1, alarmMask, arg3);
}

void SND_SetupAlarm(s32 alarmNo, u32 tick, u32 period, UnkSndAlarmHandler func, void* arg) {
    func_020106ac(18, alarmNo, tick, period, func_02010be4(alarmNo, func, arg));
}

void SND_LockChannel(u32 chMask, u32 flags) {
    func_020106ac(26, chMask, flags, 0, 0);
}

void func_020105b0(u32 chMask, u32 flags) {
    func_020106ac(27, chMask, flags, 0, 0);
}

void SND_SetChannelVolume(u32 chMask, s32 volume, s32 shift) {
    func_020106ac(20, chMask, volume, shift, 0);
}

void SND_SetChannelPan(u32 chMask, s32 pan) {
    func_020106ac(21, chMask, pan, 0, 0);
}

void SND_SetupChannelPcm(s32 chNo, s32 format, const void* dataAddr, s32 loop, s32 loopStart, s32 loopLen,
                         s32 volume, s32 shift, s32 timer, s32 pan) {
    func_020106ac(14, chNo | (timer << 16), (u32)dataAddr, loopLen | ((volume << 24) | (shift << 22)),
                  loopStart | ((loop << 26) | (format << 24) | (pan << 16)));
}

void func_0201062c(u32 arg0, u32 arg1) {
    func_020106ac(30, arg0, arg1, 0, 0);
}

void func_02010644(u32 arg0, u32 arg1) {
    func_020106ac(31, arg0, arg1, 0, 0);
}

void func_0201065c(u32 arg0, u32 arg1) {
    func_020106ac(32, arg0, arg1, 0, 0);
}

void func_02010674(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    func_020106ac(25, arg0, arg1, arg2, arg3);
}

void func_02010690(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    func_020106ac(6, arg0, arg1, arg2, arg3);
}

void func_020106ac(s32 id, u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    UnkSndCommand* cmd = func_0201084c(1);
    if (cmd == NULL) {
        return;
    }
    cmd->id = id;
    cmd->arg[0] = arg0;
    cmd->arg[1] = arg1;
    cmd->arg[2] = arg2;
    cmd->arg[3] = arg3;
    func_020108a8(cmd);
}
