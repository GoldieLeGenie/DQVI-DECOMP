#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/StatusChangeOne.hpp"
#include "main/leveldata/ActionParam.hpp"

namespace status {
    struct StatusChange {
        // DQ VI: one per ActionParam::ACTIONTYPE; the types 0x28, 0x2B,
        // 0x30 and 0x31 use the shared statics instead
        StatusChangeOne status_[dq6::level::ActionParam::ACTIONTYPE_MAX];   // 0x000
        int setupAction_;                       // 0x2AC set by setup(actionIndex)
        int againAction_;                       // 0x2B0 that action was already in effect
        int againType_;                         // 0x2B4 the type of the status change it found

        static StatusChangeOne statusFizzleZone_;
        static StatusChangeOne statusCloseDoor_;
        static StatusChangeOne statusToherosu_;
        static StatusChangeOne statusSinobiasi_;
        static StatusChangeOne statusTimeStop_;

        StatusChange();
        ~StatusChange();
        StatusChangeOne& getStatusChangeOne(int rel);
        void restore(int index);
        void store(int index);
        bool setup(int actionIndex, bool flag);
        bool setup(dq6::level::ActionParam::ACTIONTYPE type, int actionIndex, bool flag);
        void cleanup(dq6::level::ActionParam::ACTIONTYPE rel);
        void setup(dq6::level::ActionParam::ACTIONTYPE re, bool flag);
        void clear();
        bool isValidBefore(int damageType, int actionIndex);
        void checkValidAfter(int damageType);
        int isEnable(dq6::level::ActionParam::ACTIONTYPE rel);
        void setTurn(dq6::level::ActionParam::ACTIONTYPE status, unsigned char turn);
        void setCount(dq6::level::ActionParam::ACTIONTYPE status, unsigned char count);
        void execStartOfTurn();
        void execEndOfTurn();
        void execEndOfRound();
        void execEndOfBattle();
        void execWalk();
        void execFloorChange();
        dq6::level::ActionParam::ACTIONTYPE isRelease();
        bool isRelease(dq6::level::ActionParam::ACTIONTYPE rel);
        void release(dq6::level::ActionParam::ACTIONTYPE rel);
        int getActionIndex(dq6::level::ActionParam::ACTIONTYPE rel);
        int getExecMessage(dq6::level::ActionParam::ACTIONTYPE rel);
        int getExecMessage2(dq6::level::ActionParam::ACTIONTYPE rel);
        int getResultMessage(dq6::level::ActionParam::ACTIONTYPE rel, CharacterType type);
        int getResultMessage2(dq6::level::ActionParam::ACTIONTYPE rel, CharacterType type);
        int getAgainEnableMessage(dq6::level::ActionParam::ACTIONTYPE rel);
        int getAgainDisableMessage(dq6::level::ActionParam::ACTIONTYPE rel);
        int getReleaseMessage();
        int getReleaseMessage(dq6::level::ActionParam::ACTIONTYPE rel);
        bool isDefenceEnable();
        bool isStrengthDefenceEnable();
        bool isStrawAll();
        bool isUkenagashi();
        bool isSutemi();
        bool isDefenceRelease();
        static void setupCloseDoor();
        static void cleanupCloseDoor();
        static void setToherosInfo(unsigned short info);
        static unsigned short getToherosInfo();
        static void setSinobiasiInfo(unsigned short info);
        static unsigned short getSinobiasiInfo();
        static void StaticClear();
        void printAll();
    };
}
