#include "../nns_internal.h"

#pragma thumb on

typedef struct {
    u32 unk_00;                     /* 0x00 */
    u32 allocatedBits;              /* 0x04 */
    u32 lockedChannels;             /* 0x08 */
} UnkSndResourceState;

UnkSndResourceState data_020abb60;

void SND_LockChannel(u32 chBitMask, u32 flags);
void func_020105b0(u32 chBitMask, u32 flags);

BOOL func_0201a904(u32 chBitMask)
{
    if (chBitMask == 0) {
        return TRUE;
    }
    if (chBitMask & data_020abb60.lockedChannels) {
        return FALSE;
    }
    SND_LockChannel(chBitMask, 0);
    data_020abb60.lockedChannels |= chBitMask;
    return TRUE;
}

void func_0201a930(u32 chBitMask)
{
    if (chBitMask == 0) {
        return;
    }
    func_020105b0(chBitMask, 0);
    data_020abb60.lockedChannels &= ~chBitMask;
}

void func_0201a94c(u32 bitMask)
{
    data_020abb60.unk_00 &= ~bitMask;
}

int func_0201a95c(void)
{
    int i;
    u32 bit = 1;

    for (i = 0; i < 8; i++) {
        if ((data_020abb60.allocatedBits & bit) == 0) {
            data_020abb60.allocatedBits |= bit;
            return i;
        }
        bit <<= 1;
    }
    return -1;
}

void func_0201a988(int no)
{
    data_020abb60.allocatedBits &= ~(1 << no);
}

void func_0201a99c(void)
{
    data_020abb60.lockedChannels = 0;
    data_020abb60.unk_00 = 0;
    data_020abb60.allocatedBits = 0;
}
