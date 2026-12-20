#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/dss/DssUtils.hpp"

namespace status
{
    struct HaveStatusInfo;

    // DQ VI (iOS status::HaveMonsterAction): how a monster picks its action among the 6 of its MonsterData record
    struct HaveMonsterAction
    {
        enum CallStart
        {
            StartRound = 0,
            StartTurn = 1
        };

        static const int PATTERN_MAX = 6;
        static const int PATTERN_NONE = 7;              // no usable pattern: actionIndex_ 0x211

        int index_;                                     // 0x00 the monster index
        int groupIndex_;                                // 0x04
        CharacterType type_;                            // 0x08
        HaveStatusInfo* haveStatusInfo_;                // 0x0C
        int actionIndex_;                               // 0x10
        int actionCount_;                               // 0x14 the turn of the pattern loops (setLoopCount)
        int patternIndex_;                              // 0x18 0-5, or PATTERN_NONE
        int loopCount_;                                 // 0x1C when not 0, the pattern is loopCount_ - 1
        dss::BitFlag<unsigned int> patternFailedFlag_;  // 0x20
        dss::BitFlag<unsigned int> disablePattern_;     // 0x24 patterns that cannot be used (mp, Mahoton...)
        dss::BitFlag<unsigned int> disablePattern2nd_;  // 0x28 patterns already used this round
        unsigned char brains_;                          // 0x2C 0-3
        unsigned char group_[PATTERN_MAX];              // 0x2D patterns shared with the group (setGroupControl)
        int unused_34;                            // 0x34
        int roundActionIndex_;                          // 0x38 the action picked at the start of the round

        static int groupLoop_[4];                       // pattern loop of each group (pattern type 7)
        static dss::BitFlag<unsigned int> groupControl_[4];  // patterns already taken by the group
        static int patternRate_[5][PATTERN_MAX];        // pattern types 0-3: the chance of each pattern (out of 256)

        HaveMonsterAction();
        ~HaveMonsterAction();
        void setup(CharacterType type, int group, int index);
        void setupMonster();
        void setActionIndex(int actionIndex);
        void setActionSelect(CallStart callStart, bool flag);
        void setActionSelectForMosyas(CallStart callStart, bool flag);
        void setActionSelectForMonster(CallStart callStart, bool flag);
        void setActionPatternForMonster(CallStart callStart);
        void setActionIndexForMonster();
        int getActionIndexForPattern();
        int getActionIndex(int pattern);
        int getActionAnimation();
        void setActionFailed(int actionIndex);
        void setActionDisable(bool flag);
        bool isActionDisable();
        bool isActionAllDisable();
        void setActionDisable2nd();
        bool isActionDisable2nd();
        bool isActionAllDisable2nd();
        bool isRestOneAction2nd();
        void setRestOne();
        int getRestNum();
        bool isUseMp();
        int isMahoton();
        int isFizzleZone();
        int isNoDance();
        bool checkRestMP_Mahoton();
        void setLoopCount(bool flag);
        static void clearGroupControl();
        void setGroupControl();
        void removeGroupControl();
        bool checkGroupControl();
        void startBattle();
        void execStartOfRound();
        void setupPlayer();
    };
}
