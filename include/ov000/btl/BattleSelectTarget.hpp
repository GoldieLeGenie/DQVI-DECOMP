#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/UseAction.hpp"
#include "ov000/btl/BattleSelectTargetParam.hpp"

namespace status {
    struct CharacterStatus;
    struct UseActionParam;
}

namespace btl {
    // DQ VI (iOS names)
    struct BattleSelectTarget {
        enum CONTAIN_CALLBACKMONSTER {
            NOT_CONTAIN_CALLBACKMONSTER = 0,
            CONTAIN_CALLBACKMONSTER_ = 1,
        };

        static status::CharacterStatus* specialTarget_[8];

        static void setTarget(status::UseActionParam* useActionParam, BattleSelectTargetParam::CallTargetSelect call);
        static bool setTargetSet(status::UseActionParam* useActionParam, BattleSelectTargetParam::CallTargetSelect call);
        static void setTargetPlayer(BattleSelectTargetParam* targetParam, CONTAIN_CALLBACKMONSTER contain);
        static void setTargetPlayerWithDeath(BattleSelectTargetParam* targetParam, CONTAIN_CALLBACKMONSTER contain);
        static void setTargetPlayerAll(BattleSelectTargetParam* targetParam);
        static void setTargetPlayerAllWithDeath(BattleSelectTargetParam* targetParam);
        static void setTargetMonster(BattleSelectTargetParam* targetParam);
        static void setTargetMonsterWithDeath(BattleSelectTargetParam* targetParam);
        static void setTargetPlayerAndMonster(BattleSelectTargetParam* targetParam, int playerMax, int monsterMax);
        static bool setTargetBoth(int actionIndex, BattleSelectTargetParam* targetParam);
        static bool setTargetNone(status::CharacterStatus* actor, BattleSelectTargetParam* targetParam);
        static bool setTargetMyself(status::CharacterStatus* actor, BattleSelectTargetParam* targetParam);
        static bool setTargetFriend(status::CharacterStatus* actor, int actionIndex, BattleSelectTargetParam* targetParam);
        static bool checkFriendTarget(BattleSelectTargetParam* targetParam);
        static status::UseAction::UseArea setWeaponArea(status::CharacterStatus* actor, int actionIndex);
        static bool setTargetEnemy(status::CharacterStatus* actor, int actionIndex, BattleSelectTargetParam* targetParam);
        static bool setTargetOne(BattleSelectTargetParam* targetParam);
        static bool checkTurnSelectOne(BattleSelectTargetParam* targetParam);
        static bool checkTurnSelectGroup(BattleSelectTargetParam* targetParam);
        static bool checkActorDisableAction(int actionIndex);
        static bool checkTurnSelectAll(BattleSelectTargetParam* targetParam);
        static bool checkStadiumAction(int actionIndex);
        static bool setPersonalTarget(BattleSelectTargetParam* targetParam);
        static bool setTargetGroup(BattleSelectTargetParam* targetParam);
        static bool setTargetAllWithCarriage(BattleSelectTargetParam* targetParam);
        static bool setTargetAll(BattleSelectTargetParam* targetParam);
        static void setNextAction(BattleSelectTargetParam* targetParam);
        static void setActorAction(status::UseActionParam* useActionParam, BattleSelectTargetParam::CallTargetSelect call);
        static bool setTargetCoffin(BattleSelectTargetParam* targetParam, bool result);
        static bool setTargetForce(BattleSelectTargetParam* targetParam, bool result);
        static bool reviveCoffin(BattleSelectTargetParam* targetParam);
        static bool reviveAllCoffin(BattleSelectTargetParam* targetParam);
    };
}
