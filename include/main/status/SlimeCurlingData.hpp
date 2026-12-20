#pragma once
#include <globaldefs.h>

namespace status
{
    // DQ VI (iOS status::SlimeCurlingData): the slime curling mini game
    struct SlimeCurlingData {
        static const int STAGE_MAX = 6;

        int stage_;                                     // 0x00 the stage of setScore
        unsigned short score_;                          // 0x04 the last score
        unsigned short playFlag_;                       // 0x06 one bit per stage played
        unsigned short maxScore_[STAGE_MAX];            // 0x08
        unsigned char playCount_;                       // 0x14

        SlimeCurlingData();
        void initialize();
        void setPlayFlag(int stage);
        bool isPlayFlag(int stage);
        unsigned short getMaxScore(int stage);
        void setScore(unsigned short score);
        void setMaxScore(int stage, unsigned short score);
        void addPlayCount();
    };

    extern SlimeCurlingData g_SlimeCurlingData;
} // namespace status
