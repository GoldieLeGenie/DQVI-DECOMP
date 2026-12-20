#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/leveldata/ActionParam.hpp"

namespace status{
    struct ActionDefence {
        int changeUp_;                      // 0x00 resistances raised (getChangeUpValue)
        int changeDown_;                    // 0x04 resistances lowered (getChangeDownValue)
        int hagureMetal_;                   // 0x08 the Liquid Metal Slime job is mastered: its resistances apply
        CharacterType characterType_;       // 0x0C
        unsigned char mera_;                // 0x10
        unsigned char gira_;                // 0x11
        unsigned char io_;                  // 0x12
        unsigned char hyado_;               // 0x13
        unsigned char bagi_;                // 0x14
        unsigned char dein_;                // 0x15
        unsigned char manusa_;              // 0x16
        unsigned char rariho_;              // 0x17
        unsigned char rarihoma_;            // 0x18
        unsigned char zaki_;                // 0x19
        unsigned char nifram_;              // 0x1A
        unsigned char mahotora_;            // 0x1B
        unsigned char mahotone_;            // 0x1C
        unsigned char medapani_;            // 0x1D
        unsigned char rukani_;              // 0x1E
        unsigned char rukanan_;             // 0x1F
        unsigned char megante_;             // 0x20
        unsigned char sukara_;              // 0x21
        unsigned char poison_;              // 0x22
        unsigned char venom_;               // 0x23
        unsigned char rest_;                // 0x24
        unsigned char defence33_;           // 0x25 ActionParam::DEFENCE 33 (DQ VI)
        unsigned char defence34_;           // 0x26 ActionParam::DEFENCE 34 (DQ VI)
        unsigned char defence35_;           // 0x27 ActionParam::DEFENCE 35 (DQ VI)
        unsigned char fire_;                // 0x28
        unsigned char blizzard_;            // 0x29
        unsigned char spazz_;               // 0x2A
        unsigned char allHalfSuccess_[4];   // 0x2B cleared for a player
        unsigned char success_1_8_;      // 0x2F
        unsigned char successRatio_[3];   // 0x30 cleared for a player
        unsigned char embrace_;      // 0x33 MonsterData 0x2E bits 6-7

        static int actionIndex_;            // the action of the last getEffectValue(AI)

        ActionDefence();
        ~ActionDefence();
        void setup(unsigned short index, CharacterType type);
        void setupPlayer(unsigned short index);
        void setupMonster(unsigned short index);
        void execEndOfBattle();
        void setChangeUp(int value);                    // inline: clears changeDown_ when not 0
        void setChangeDown(int value);                  // inline: clears changeUp_ when not 0
        int getChangeDownValue(unsigned char value);
        dq6::level::ActionParam::DEFENCETYPE getChangeDownType(dq6::level::ActionParam::DEFENCETYPE type);
        int getChangeUpValue(unsigned char value);
        dq6::level::ActionParam::DEFENCETYPE getChangeUpType(dq6::level::ActionParam::DEFENCETYPE type);
        int getChangeHagureMetal(unsigned char value, dq6::level::ActionParam::DEFENCE kind);
        int getEffect(dq6::level::ActionParam::DEFENCETYPE type, unsigned char value, dq6::level::ActionParam::DEFENCE kind);
        int getEffectAI(dq6::level::ActionParam::DEFENCETYPE type, unsigned char value);
        int calc(dq6::level::ActionParam::DEFENCE kind, dq6::level::ActionParam::DEFENCETYPE type, int actionIndex);
        int calcAI(dq6::level::ActionParam::DEFENCE kind, dq6::level::ActionParam::DEFENCETYPE type, int actionIndex);
        int getEffectValue(int actionIndex);
        int getEffectValueAI(int actionIndex);
        bool isHagureEnable(dq6::level::ActionParam::DEFENCE kind);
    };
}
