// Card wait / result / lock helpers. A unit of its own: these functions address data_020a3100 through its own
// symbol, while card_common.c (which defines it) reaches it through its pooled .bss base.
#include "card_internal.h"

#pragma thumb on

/* This unit is built without loop rotation (while loops keep their test at the bottom, entered by a branch). */
#pragma opt_rotateloops off
#pragma opt_propagation off

BOOL func_02007e38(void) {
    UnkCardCommon* const p = &data_020a3100;
    ENTER_CRITICAL_SECTION();
    while (p->unk_114 & 4) {
        OS_PauseThread(&p->unk_10c);
    }
    LEAVE_CRITICAL_SECTION();
    return p->unk_000->unk_00 == 0;
}

BOOL func_02007e74(void) {
    UnkCardCommon* const p = &data_020a3100;
    return (p->unk_114 & 4) == 0;
}

u32 CARD_GetResultCode(void) {
    return data_020a3100.unk_000->unk_00;
}

void CARD_LockRom(u16 lockId) {
    func_02007c90(lockId, 1);
    func_02090bb0(lockId);
}

void CARD_UnlockRom(u16 lockId) {
    func_02090bc4(lockId);
    func_02007cec(lockId, 1);
}

void CARD_LockBackup(u16 lockId) {
    func_02007c90(lockId, 2);
}

void CARD_UnlockBackup(u16 lockId) {
    if (!CARD_TryWaitBackupAsync()) {
        func_020084c4();
    }
    func_02007cec(lockId, 2);
}

