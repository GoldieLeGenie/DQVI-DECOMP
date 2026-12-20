#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/CharacterStatus.hpp"

namespace status {
    // DQ VI layout (0x5AC)
    struct PlayerStatus : CharacterStatus {
        static const int WALK_COUNT = 16;

        short walkCount_;                               // 0x59C
        short walkCountBarrier_;                        // 0x59E
        short walkCountPoison_;                         // 0x5A0
        short walkCountVenom_;                          // 0x5A2
        short walkCountSleep_;                          // 0x5A4
        short walkCountLuckHat_;                        // 0x5A6
        short walkCountOrgoMail_;                       // 0x5A8

        PlayerStatus();
        int getPlayerKindIndex();
        unsigned short getIndex();                      // inline
        ~PlayerStatus();
        void setup(int index);
        void cleanup();
        void levelup(int level);
        void setBestCondition();
        bool isEnableRecoveryRoundEnd();
        void recoveryRoundEnd();
        bool walkDamage(StageDamage damage);
        bool walkNormal();
        void walkEnvioronment();
        bool setWalkEffectPoison();
        bool setWalkEffectVenom();
        void setWalkEffectSleep();
        void setWalkEffectLuckHat();
        void setWalkEffectOrgoMail();
        void clearWalkDamage(bool flag);
        void setWalkDamage(int dmg);
        void execStartOfRound();
        void execOfRound();
        void execFloorChange();
        virtual void print();
        virtual void printAction();
    };
}
