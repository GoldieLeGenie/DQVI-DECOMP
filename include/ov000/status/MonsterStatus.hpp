#pragma once
#include <globaldefs.h>
#include "main/status/CharacterStatus.hpp"
#include "main/leveldata/MonsterData.hpp"

namespace status {
    struct MonsterStatus : CharacterStatus {
        static const unsigned int FLAG_TAKE_UP_MONSTER_DROP = 0x1;

        int ctrlId_;                                    // 0x59C
        int sortIndex_;                                 // 0x5A0
        dss::Flag eventFlag_;                           // 0x5A4
        int mosyasIndex_;                               // 0x5A8
        int mosyasMonsterIndex_;                        // 0x5AC
        CharacterStatus* mosyasTarget_;                 // 0x5B0
        int positionGround_;                            // 0x5B4 (kept in the coffin, BattleMonsterDraw2::getMonsterPositionGround)
        dss::Flag flag_;                                // 0x5B8

        MonsterStatus();
        ~MonsterStatus();
        void setup(int monsterGroup, int monsterIndex, int sortIndex);
        void cleanup();
        bool isEnable();
        bool isBattleEnable();
        bool isBeingEnable();
        int getMonsterIndex();
        void setMonsterIndex(int index);
        int getMonsterGroup();
        int getSortIndexInGroup();
        int getMosyasIndex();
        int getMosyasMonsterIndex();
        void setCtrlId(int ctrlId);
        int getCtrlId();
        int getDrawCtrlId();
        int getDropItem();
        static int getDropItem(int monsterIndex);
        static int getStealItem(int monsterIndex, int rate);   // rate 9 always steals
        int getHaveDropItem();
        void naturalRecovery();
        void execStartOfRound();
        void execMosyas(CharacterStatus* target);
        void setMosyasChange(CharacterStatus* target);
        void setMosyasRelease();
        void setTakeUpMonsterDrop(bool flag);
        bool isTakeUpMonsterDrop();
        void changeMonsterWithHPMP(int monsterIndex);
        virtual bool isDeathDisable();
        virtual void print();
        virtual void printAction();
    };

}
