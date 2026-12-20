#pragma once
#include <globaldefs.h>

namespace status
{
    // DQ VI (iOS status::CoffinStatus): a dead monster that can be revived (call / revive actions)
    struct CoffinStatus {
        int monsterIndex_;                              // 0x00 (-1: empty)
        int group_;                                     // 0x04
        int sortIndex_;                                 // 0x08
        int positionGround_;                            // 0x0C
        short mp_;                                      // 0x10

        CoffinStatus();
        ~CoffinStatus();
        void setup(int monsterIndex, int group, int sortIndex, int positionGround, short mp);
        void cleanup();
    };

    // DQ VI (iOS status::DeadMonsterCollection): the monsters beaten in battle
    struct DeadMonsterCollection {
        static const int COFFIN_MAX = 10;

        int beatCount_;                                 // 0x00
        int escapeCount_;                               // 0x04
        int takeUpCount_;                               // 0x08 disappeared, their drop taken
        int callMonsterInfo_;                           // 0x0C monster index | 0x10000 one kind, 0x20000 several, 0x40000 first
        CoffinStatus coffin_[COFFIN_MAX];               // 0x10
        int coffinCount_;                               // 0xD8 (9 at most)

        DeadMonsterCollection();
        ~DeadMonsterCollection();
        static DeadMonsterCollection* getSingleton();
        void initialize();
        void clearBeatMonsterData();
        void retireActor();
        void checkDeathMonster();
        void clearDeadMonster();
        int searchCoffinGroup(int monsterIndex);
        void addCoffinCount();
        void subCoffinCount();
        void addCoffin(int index);
        int reviveDeadMonster(int coffinIndex);
        int searchFreeGroup(int group, int monsterIndex);
        void execMonsterDeath(int index);
    };
} // namespace status
