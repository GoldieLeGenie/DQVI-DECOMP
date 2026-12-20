#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"

namespace status {
    struct HaveJob {
        static const int LEVEL_MAX = 8;                 // the job is mastered

        int playerIndex_;                               // 0x00
        DQ6_PLAYER_JOB job_;                            // 0x04
        signed char level_[JOB_MAX];                    // 0x08
        unsigned short battleCount_[JOB_MAX];           // 0x1C battles counted at the current level of each job (addJobExp)

        void setup(int index);
        void clear();
        void cleanup();
        void change(DQ6_PLAYER_JOB job);
        bool levelup(int level);
        bool isLevelup();
        int getNextLevelExp();
        int getBattleCountJobLevelup();
        int getExp(DQ6_PLAYER_JOB job, int level);
        void setJobLevel(DQ6_PLAYER_JOB job, int level);
        int getJobLevel(DQ6_PLAYER_JOB job);
        int getJobLevel(DQ6_PLAYER_JOB job) const;
        DQ6_PLAYER_JOB getJob() const;                
        short getEffectStrength(short value);
        short getEffectAgility(short value);
        short getEffectProtection(short value);
        short getEffectWisdom(short value);
        short getEffectCool(short value);
    };
}
