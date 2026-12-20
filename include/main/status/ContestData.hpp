#pragma once
#include <globaldefs.h>

namespace status
{
    // DQ VI (iOS status::ContestData): the best dresser contest (twn::TownContestManager)
    struct ContestData {
        struct Character {
            int messageNo_;                             // 0x00 gallery message (setupCharacterMessage)
            short cgNo_;                                // 0x04
            signed char nameNo_;                        // 0x06
        };

        Character character_[4];                        // 0x00 (setupCharacter)
        short bonusEquip_[4];                           // 0x20 equipment of the bonus set (checkEquipPoint writes up to 5)
        int playerWin_;                                 // 0x28 1: the player's character won
        short npcPoint_;                                // 0x2C points of the winning NPC
        signed char winnerNpc_;                         // 0x2E
        signed char contestPlayer_;                     // 0x2F player index of the contest character (0: none)
        signed char bonusEquipIndex_;                   // 0x30 record of DresserBonusEquipment (0: none)
        int adjudicator_;                               // 0x34 (setupJudge)
        int adjudicatorMessage_[5];                     // 0x38
        signed char adjudicatorMessageCount_;           // 0x4C
        int randomJudgeMessageNo_[2];                   // 0x50 (setupRandomJudge) [0]: flag true, [1]: false
        short randomJudgeCgNo_;                         // 0x58
        int entry_;                                     // 0x5C contest entry (1: other contest), 1 after initialize
        int otherContestMacro_;                         // 0x60 rank of the other contest (1-7)

        ContestData();
        ~ContestData();
        void initialize();
        void setupCharacter();
        void setupJudgement();
        void setupJudge();
        void setupRandomJudge();
        void setRandomJudgeMessageNo(bool flag, int no);
    };

    extern ContestData g_ContestData;
} // namespace status
