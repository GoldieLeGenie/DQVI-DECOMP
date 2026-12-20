#pragma once
#include <globaldefs.h>
#include "ov000/status/MonsterStatus.hpp"

namespace status
{
    struct MonsterParty {
        static const int MONSTER_MAX = 12;
        static const int SORT_MAX = 8;

        // vtable                                       // 0x0000
        MonsterStatus monster_[MONSTER_MAX];            // 0x0004
        int monsterCount_;                              // 0x44D4
        int lastDeadMonster_;                           // 0x44D8 monster index of the last monster killed (BattleActionFlowExecOneTask)
        int dropItem_;                                  // 0x44DC
        int dropItemMonster_;                           // 0x44E0
        int dropFlag_;                                  // 0x44E4
        int partyMonster_;                              // 0x44E8

        static int sortCountEnable_;
        static int sortIndex_[SORT_MAX];
        static int sortCount_[SORT_MAX];

        MonsterParty();
        ~MonsterParty();
        virtual int add(int monsterGroup, int monsterIndex, bool flag);
        virtual void del(int ctrl);
        virtual void del(MonsterStatus* monster);
        virtual void clear();
        int getCount();
        int getBattleCount();
        int getAliveCount();
        int getMonsterCountDeadOrAlive(int monsterIndex);
        int getMonsterCountInGroup(int group);
        int getMonsterCountInGroupExist(int group);
        int getMonsterCountInGroupAlive(int group);
        MonsterStatus& getMonsterInGroup(int group, int index);
        int getMonsterIndexInGroup(int group);
        int getMonsterGroup(int index);
        int getBattleMonsterGroup(int index);   // group of the index-th monster still in the battle (-1: none)
        int getMonsterIndex(int index);
        MonsterStatus& getMonsterStatus(int index);
        int getGroupCount();
        int getMondeterIndexFromGroupIndex(int group);
        MonsterStatus* getMonsterStatusRandomForAlive();
        MonsterStatus* getMonsterStatusRandomForAliveWithout(CharacterStatus* without);
        bool isAlive(int monsterIndex);
        int isBossDeath(int monsterIndex);
        void setBossMonster(int monsterIndex);
        int getMonsterGroupForMonsterIndex(int monsterIndex);
        int getMonsterCallType();
        int getMonsterCallIndex();                      // DQ VI: a monster name for the macros
        bool isSameSortIndex(int monsterIndex, int sortIndex);
        void initializeSortIndex();
        int getSortIndex(int monsterIndex);
        int getSortCount(int monsterIndex);
        int getSortIndexInGroup(int index);
        void setActionStartAlive();
        MonsterStatus* getStrawAll();
        bool isDeathLesslyDeath();
        bool isSingled(int monsterIndex);               // one monster of that kind (no letter after the name)
        void checkDropItemMonster(int index);
        void checkDropItem(int ctrl);
        void setDropItem(int item);
        int getDropItem();
        void setDropItemMonster(int monster);
        int getDropItemMonster();
        bool isDemolition();
        void setNoDamageEnable(int flag);
    };

    struct MonsterPartyWithDraw : MonsterParty {
        MonsterPartyWithDraw();
        virtual int add(int monsterGroup, int monsterIndex, bool flag);
        int addNoDraw(int monsterGroup, int monsterIndex, int param);
        virtual void del(int ctrl);
        virtual void del(MonsterStatus* monster);
    };

    extern MonsterPartyWithDraw g_Monster;
} // namespace status
