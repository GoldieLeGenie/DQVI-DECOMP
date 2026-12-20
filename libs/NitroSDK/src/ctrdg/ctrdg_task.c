#include "ctrdg_internal.h"

#pragma thumb on

UnkCtrdgThread* data_020a3b48;        /* task thread */
UnkCtrdgTask    data_020a3b4c;
static u8       data_020a3b70[0x400]; /* task thread stack */

/* Starts the cartridge task thread. */
void func_0200919c(UnkCtrdgThread* thread) {
    ENTER_CRITICAL_SECTION();
    if (data_020a3b48 == NULL) {
        data_020a3b48 = thread;
        func_02009200(&thread->unk_c4);
        func_02009200(&data_020a3b4c);
        thread->unk_c0 = NULL;
        func_02090f54(&thread->unk_00, func_0200920c, thread, data_020a3b70 + sizeof(data_020a3b70), sizeof(data_020a3b70), 20);
        OS_WakeupThreadDirect(&thread->unk_00);
    }
    LEAVE_CRITICAL_SECTION();
}

void func_02009200(UnkCtrdgTask* task) {
    MI_CpuSet(task, 0, sizeof(UnkCtrdgTask));
}

/* Cartridge task thread main loop. */
void func_0200920c(void* arg) {
    UnkCtrdgThread* const thread = (UnkCtrdgThread*)arg;
    UnkCtrdgTask          task;

    for (;;) {
        u32 prevIRQState;

        MI_CpuSet(&task, 0, sizeof(task));

        prevIRQState = OS_DisableIRQ();
        while (thread->unk_c0 == NULL) {
            OS_PauseThread(NULL);
        }
        task = *thread->unk_c0;
        OS_RestoreIRQ(prevIRQState);

        if (task.unk_00 != NULL) {
            task.unk_08 = task.unk_00(&task);
        }

        prevIRQState = OS_DisableIRQ();
        {
            const UnkCtrdgTaskCallback callback = task.unk_04;
            data_020a3b4c.unk_22         = 0;
            if (callback != NULL) {
                callback(&task);
            }
        }
        if (data_020a3b48 == NULL) {
            break;
        }
        thread->unk_c0 = NULL;
        OS_RestoreIRQ(prevIRQState);
    }
    func_0209102c();
}
