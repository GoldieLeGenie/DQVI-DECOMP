#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/status/BaseStatus.hpp"

namespace status
{
    struct HaveStatusInfo;

    struct HaveBattleStatus
    {
        int index_;                             // 0x00
        int originalIndex_;                     // 0x04
        CharacterType originalType_;            // 0x08
        CharacterType type_;                    // 0x0C
        HaveStatusInfo* haveStatusInfo_;        // 0x10
        BaseStatus baseStatus_;                 // 0x14
        int change_;                            // 0x30 changed into a monster by Dragoram
        unsigned char brains_;                  // 0x34
        unsigned char group_[6];                // 0x35
        unsigned char crossFire_;               // 0x3B
        int crossFireTarget_;                   // 0x3C
        unsigned char multi_;                   // 0x40
        char multiCount_;                       // 0x41
        char multiCount2_;                      // 0x42
        char multiTurnCount_;                   // 0x43
        char multiExecCount_;                   // 0x44
        unsigned char dragon_;                  // 0x45
        unsigned char metal_;                   // 0x46
        unsigned char zombi_;                   // 0x47
        unsigned char air_;                     // 0x48
        unsigned char slime_;                   // 0x49
        unsigned char jouk_;                    // 0x4A
        int monsterIndexForNpc_;                // 0x4C

        HaveBattleStatus();
        ~HaveBattleStatus();
        void setup(CharacterType type, int index);
        void setupPlayer();
        void setupMonster();
        void setStartStatus();
        void newBaseChangeMonster(int index);
        void newBaseChangeMonsterDragoram(int index);
        void newBaseChangeMonsterDragoramReverse();
        bool isJouk();
        void execStartOfRound();
        void setMultiAction();
        bool isMultiAction();
    };
}
