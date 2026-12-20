#pragma once
#include <globaldefs.h>
#include "main/task/BaseTask.hpp"
#include "main/status/UseActionParam.hpp"

namespace status
{
    // DQ VI (iOS status::PartyStatusMantanRecovery): heals the party with the spells of its members (Mantan)
    struct PartyStatusMantanRecovery : BaseTask {
        int enable_;                                    // 0x08
        UseActionParam useActionParam_;                 // 0x0C

        ~PartyStatusMantanRecovery() {}
        virtual void initialize();                      // iOS setup
        virtual int isEnd();
        bool isEnable();
        bool isRecoveryForMantan();
        bool recoveryForMantan();
        int calcRecoveryValue(int actionIndex, int* rate, int* mp);
        void calcRecoveryLocal(int actionIndex, int* damage, int* rate, int* mp);
        int calcRecoveryLocalMax(int count, int* damage, int* rate, int* mp, int* maxRate, int* maxMp);
        void getBehomalaTargetIndex(int* target);
    };

    // DQ VI (iOS status::PartyStatusMantanDestroy): cures the poison with Kiarii (action 0xb0)
    struct PartyStatusMantanDestroy : BaseTask {
        int enable_;                                    // 0x08
        UseActionParam useActionParam_;                 // 0x0C

        ~PartyStatusMantanDestroy() {}
        virtual void initialize();                      // iOS setup
        virtual int isEnd();
        bool isEnable();
        bool isPoisonForMantan();
        bool destroyPoisonForMantan();
    };

    // DQ VI (iOS status::PartyStatusMantanLinefeed): ends the Mantan messages
    struct PartyStatusMantanLinefeed : BaseTask {
        static char linefeedText_[2];                   // the line feed text (own unit: the ROM has it after the vtable)
        ~PartyStatusMantanLinefeed() {}
        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    // DQ VI (iOS status::PartyStatusMantan): the town menu "Mantan" (heal all)
    struct PartyStatusMantan : SequentialTaskManager {
        PartyStatusMantanDestroy destroy_;              // 0x08C
        PartyStatusMantanRecovery recovery_;            // 0x6F8
        PartyStatusMantanLinefeed linefeed_;            // 0xD64

        PartyStatusMantan();
        ~PartyStatusMantan();
        virtual void initialize_user();
        virtual void terminate_user();
        static PartyStatusMantan* getSingleton();
        bool isEnable();
        static bool isUpdate();
    };
} // namespace status
