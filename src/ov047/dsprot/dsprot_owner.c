// DS Protect runtime (ov047): emulator checks on the MAC address and the owner info.
#include "nitro/os/os_owner.h"

void func_02092064(OSOwnerInfo* info); // OS_GetOwnerInfo

/* MAC address of the emulators, bytes xored with 0xff */
const u8 DSProt_EmulatorMacAddress[8] = {0xff, 0xf6, 0x40, 0xff, 0xff, 0xce};

static void DSProt_GetMacAddress0(u8* mac);
static void DSProt_GetOwnerInfo0(OSOwnerInfo* info);
static void DSProt_GetMacAddress1(u8* mac);
static void DSProt_GetOwnerInfo1(OSOwnerInfo* info);

u32 DSProt_CheckEmulator0(void) {
    u8 mac[6];
    OSOwnerInfo info;
    int i;
    u32 result;

    DSProt_GetMacAddress0(mac);
    for (i = 0; i < 6; i++) {
        if (DSProt_EmulatorMacAddress[i] != (mac[i] ^ 0xff)) {
            break;
        }
    }
    DSProt_GetOwnerInfo0(&info);
    if (i == 6 && info.birthday.month == 1 && info.birthday.day == 1 && info.nickNameLength == 0) {
        result = 0xfb;
    } else {
        for (i = 0; i < 6; i++) {
            if (mac[i] != 0) {
                result = 0xf1;
                goto end;
            }
        }
        result = 0xfb;
    }
end:
    return result * 0xc5;
}

static void DSProt_GetMacAddress0(u8* mac) {
    void (*get)(u8*) = OS_GetMacAddress;
    get(mac);
}

static void DSProt_GetOwnerInfo0(OSOwnerInfo* info) {
    void (*get)(OSOwnerInfo*) = func_02092064;
    get(info);
}

u32 DSProt_CheckEmulator1(void) {
    u8 mac[6];
    OSOwnerInfo info;
    int i;
    u32 result;

    DSProt_GetMacAddress1(mac);
    for (i = 0; i < 6; i++) {
        if (DSProt_EmulatorMacAddress[i] != (mac[i] ^ 0xff)) {
            break;
        }
    }
    DSProt_GetOwnerInfo1(&info);
    if (i == 6 && info.birthday.month == 1 && info.birthday.day == 1 && info.nickNameLength == 0) {
        result = 0xf1;
    } else {
        for (i = 0; i < 6; i++) {
            if (mac[i] != 0) {
                result = 0xfb;
                goto end;
            }
        }
        result = 0xf1;
    }
end:
    return result * 0xc1;
}

static void DSProt_GetMacAddress1(u8* mac) {
    void (*get)(u8*) = OS_GetMacAddress;
    get(mac);
}

static void DSProt_GetOwnerInfo1(OSOwnerInfo* info) {
    void (*get)(OSOwnerInfo*) = func_02092064;
    get(info);
}
