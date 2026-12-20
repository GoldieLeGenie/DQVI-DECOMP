#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

namespace btl {
    // DQ VI: hopping damage numbers shown over the monsters (menu::BattleMenu_setHoppingNumber)
    struct BattleHoppingNumber {
        static const int NUMBER_MAX = 12;
        static const int DIGIT_MAX = 5;

        struct Number {
            int digit_[DIGIT_MAX];                  // 0x00 hopping digit indexes, -1: unused
            int enable_;                            // 0x14
            int ctrl_;                              // 0x18 draw ctrl id of the monster
            int monster_;                           // 0x1C monster index (monster_tai.bin record)
            int value_;                             // 0x20
        };
        Number number_[NUMBER_MAX];                 // 0x000

        BattleHoppingNumber();
        ~BattleHoppingNumber();
        static BattleHoppingNumber* getSingleton();
        void initialize();
        void setNumber(int ctrl, int monster, int value);
        dss::Vector2<int> getPosition(int ctrl, int monster);
        void terminate();
        void execute();
    };
}
