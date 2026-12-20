#pragma ipa file
#pragma thumb on
#include "ov000/btl/AutoAction.hpp"
#include "ov000/btl/BattleSelectTarget.hpp"
#include "ov000/leveldata/AIParam.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/status/CharacterStatus.hpp"

inline dq6::level::ActionParam* dq6::level::ActionParam::getRecord(int index) { return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
inline int dq6::level::ActionParam::getDirect() { return (byte_4E & 0x38) >> 3; }
inline int dq6::level::ActionParam::getRange() { return byte_4F & 0x7; }
inline dq6::level::AIParam* dq6::level::AIParam::getRecord(int index) { return (AIParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
inline int btl::BattleSelectTargetParam::getSourceCount() { return sourceCount_; }

btl::BattleSelectTargetParam btl::AssistAutoActionParam::playerBattleSelectTargetParam_;
btl::BattleSelectTargetParam btl::AssistAutoActionParam::monsterBattleSelectTargetParam_;

void btl::AssistAutoActionParam::calcEffectValue()
{
    effectValue_ = getPriorityValue();
    for (int i = 0; i < MONSTER_MAX; i++) {
        targetEffectValue_[i] = effectValue_;
    }
}

void btl::AssistAutoActionParam::calcCorrectEffectValue()
{
    playerBattleSelectTargetParam_.clear();
    monsterBattleSelectTargetParam_.clear();
    BattleSelectTarget::setTargetPlayerWithDeath(&playerBattleSelectTargetParam_, BattleSelectTarget::CONTAIN_CALLBACKMONSTER_);
    BattleSelectTarget::setTargetMonster(&monsterBattleSelectTargetParam_);
    int aiIndex = dq6::level::g_LevelDataUtility.getAIParamIndex(actionIndex_);
    if (dq6::level::AIParam::getRecord(aiIndex)->getMpZero()) {
        if (dq6::level::ActionParam::getRecord(actionIndex_)->getDirect() == 3) {
            enableMpZeroTargetEnable(actionIndex_, monsterBattleSelectTargetParam_);
        }
        else {
            enableMpZeroTargetEnable(actionIndex_, playerBattleSelectTargetParam_);
        }
    }
    if (dq6::level::AIParam::getRecord(aiIndex)->getBaseConditionOnly() && baseCondition_ == 0) {
        for (int i = 0; i < targetCount_; i++) {
            lastEffectValue_[i] = 0;
        }
    }
    if (dq6::level::AIParam::getRecord(aiIndex)->getNoMpZero()) {
        enableNoMpZeroTargetEnable(monsterBattleSelectTargetParam_);
    }
    int condition1;
    int condition2;
    if (getEnemyType() == 0) {
        condition1 = dq6::level::AIParam::getRecord(aiIndex)->condition1Event;
        condition2 = dq6::level::AIParam::getRecord(aiIndex)->condition2Event;
    }
    else if (getEnemyType() == 1) {
        condition1 = dq6::level::AIParam::getRecord(aiIndex)->condition1Heavy;
        condition2 = dq6::level::AIParam::getRecord(aiIndex)->condition2Heavy;
    }
    else {
        condition1 = dq6::level::AIParam::getRecord(aiIndex)->condition1Normal;
        condition2 = dq6::level::AIParam::getRecord(aiIndex)->condition2Normal;
    }
    checkBaseCondition(condition1);
    checkBaseCondition(condition2);
}

void btl::AssistAutoActionParam::checkBaseCondition(int condition)
{
    if (condition == 0) {
        return;
    }
    switch (condition) {
    case 1:
        enableTargetMpUse(monsterBattleSelectTargetParam_);
        break;
    case 2:
        enableTargetMahokite(0x20, monsterBattleSelectTargetParam_, playerBattleSelectTargetParam_);
        break;
    case 3:
        enableTargetDance(monsterBattleSelectTargetParam_);
        break;
    case 4:
        if (dq6::level::ActionParam::getRecord(actionIndex_)->getDirect() == 3) {
            enableTargetMahotone(monsterBattleSelectTargetParam_);
        }
        else {
            enableTargetMahotoneForPlayer(monsterBattleSelectTargetParam_, playerBattleSelectTargetParam_);
        }
        break;
    case 5:
        enableTargetFubaha(playerBattleSelectTargetParam_, monsterBattleSelectTargetParam_);
        break;
    case 6:
        enableTargetMahotoneToEnemy(monsterBattleSelectTargetParam_, playerBattleSelectTargetParam_);
        break;
    case 7:
        enableTargetInstantDeath(actionIndex_, monsterBattleSelectTargetParam_, playerBattleSelectTargetParam_);
        break;
    case 8:
        enableTargetDefenceDown(playerBattleSelectTargetParam_);
        break;
    case 9:
        if (dq6::level::ActionParam::getRecord(actionIndex_)->getDirect() == 3) {
            disableDoubleAction(actionIndex_, monsterBattleSelectTargetParam_);
        }
        else {
            disableDoubleAction(actionIndex_, playerBattleSelectTargetParam_);
        }
        break;
    case 10:
        if (dq6::level::ActionParam::getRecord(actionIndex_)->getDirect() == 3) {
            disableOnceUse(actionIndex_, monsterBattleSelectTargetParam_);
        }
        else {
            disableOnceUse(actionIndex_, playerBattleSelectTargetParam_);
        }
        break;
    case 11:
        if (dq6::level::ActionParam::getRecord(actionIndex_)->getRange() == 2) {
            disableTarget2Count(actionIndex_, monsterBattleSelectTargetParam_);
        }
        else {
            dq6::level::ActionParam::getRecord(actionIndex_);
            disableTargetCountTwoOver(monsterBattleSelectTargetParam_);
        }
        break;
    case 12:
        disableTargetCountTwoUnder(monsterBattleSelectTargetParam_);
        break;
    case 13:
        enableTargetFollowWind(playerBattleSelectTargetParam_, monsterBattleSelectTargetParam_);
        break;
    case 99:
        for (int i = 0; i < MONSTER_MAX; i++) {
            lastEffectValue_[i] = 0;
        }
        break;
    }
    if (actionIndex_ == 0x28 || actionIndex_ == 0x120) {
        setAttackValuePriority(playerBattleSelectTargetParam_);
    }
    if (actionIndex_ == 0x20 || actionIndex_ == 0x1F || actionIndex_ == 0x3E || actionIndex_ == 0x123) {
        int count = playerBattleSelectTargetParam_.getSourceCount();
        for (int i = 0; i < count; i++) {
            if (player_->characterIndex_ != playerBattleSelectTargetParam_.getSourceCharacterStatus(i)->characterIndex_) {
                lastEffectValue_[i] = 0;
            }
        }
    }
}

void btl::AssistAutoActionParam::calcSelectGroupPreview()
{
    for (int i = 0; i < 5; i++) {
        if (targetGroupEffectValue_[i] != 0) {
            targetGroupEffectValue_[i] += DssRand::rand(8);
        }
    }
}
