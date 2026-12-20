#pragma once
#include <globaldefs.h>
#include "main/dss/RandomGenerator.hpp"
#include "GameInfo.hpp"


namespace status{
    struct GameStatus {
        Language language_;                     // 0x0
        unsigned int playTime_;                 // 0x4
        unsigned int uniqueID_;                 // 0x8
        unsigned int trialPlayTime_;            // 0xc
        unsigned int unknown10_;                // 0x10: reserved in the DS global storage
        GameStatus();
        ~GameStatus();
        void initialize();
        void setLanguage(Language language);
        Language getLanguage();
        void setPlayTime(unsigned int time);
        void addPlayTime(unsigned int time);
        unsigned int getPlayTime();
        void setTrialPlayTime(unsigned int time);
        void resetUniqueID();
        unsigned int getUniqueID();
        void setUniqueID(unsigned int id);
    };

    extern GameStatus g_Game;
}

