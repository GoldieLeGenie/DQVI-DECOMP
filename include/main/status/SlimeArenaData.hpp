#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

namespace status
{
    // DQ VI (iOS status::SlimeArenaData): the slime arena (one slime of the party fights the ranks)
    struct SlimeArenaData {
        static const int PARTY_MAX = 10;

        unsigned short winningFlag_;                    // 0x00 two bits per rank (won, won again)
        unsigned short championIndex_;                  // 0x02 the player index of the first champion
        int playerIndex_;                               // 0x04 the slime that fights
        short hpMax_;                                   // 0x08 its hp max before the battle
        short mpMax_;                                   // 0x0A
        int arenaBattle_;                               // 0x0C set during an arena battle (no Gadabout effect)
        int command_;                                   // 0x10 its HaveStatus::command_ before the battle
        int partyArray_[PARTY_MAX];                     // 0x14 the party before the battle (-1: none)
        int partyDraw_[4];                              // 0x3C

        SlimeArenaData();
        void initialize();
        void setHandicap();
        void setWinningFlag(int rank);
        bool isWinningFlag(int rank);
        void checkArenaVictory();
        int getWinningCount();
        void setBattleSlime();
        void savePartyArray();
        void loadPartyArray();
        void setPartyDraw(int index, int draw);
        int getPartyDraw(int index);
        int getMoreThanRank();
    };

    extern SlimeArenaData g_SlimeArenaData;
} // namespace status
