#pragma thumb on
#include "ov000/btl/AutoAction.hpp"
#include "ov000/leveldata/AIParam.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/SlimeArenaData.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/UseItem.hpp"

inline dq6::level::ActionParam* dq6::level::ActionParam::getRecord(int index) { return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
inline int dq6::level::ActionParam::getDirect() { return (byte_4E & 0x38) >> 3; }
inline unsigned char dq6::level::ActionParam::getType() { return type; }
inline unsigned char dq6::level::ActionParam::getUseMP() { return useMP; }
inline char dq6::level::ActionParam::getTikaratame() { return (byte_48 & 0x40) >> 6; }
inline char dq6::level::ActionParam::getSlimeArena() { return (byte_4B & 0x8) >> 3; }
inline char dq6::level::ActionParam::getDance() { return byte_4C & 0x1; }
inline dq6::level::AIParam* dq6::level::AIParam::getRecord(int index) { return (AIParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }

int btl::AutoAction::attackActionRatio_ = 30;

btl::AssistAutoActionParam::AssistAutoActionParam()
{
    baseCondition_ = 0;
}

btl::AutoAction::AutoAction()
{
    clear();
}

inline btl::AttackAutoActionParam::AttackAutoActionParam() {}
inline btl::AttackAutoActionParam::~AttackAutoActionParam() {}
inline btl::RecoveryAutoActionParam::RecoveryAutoActionParam() {}
inline btl::RecoveryAutoActionParam::~RecoveryAutoActionParam() {}
inline btl::AssistAutoActionParam::~AssistAutoActionParam() {}

btl::AutoAction::~AutoAction()
{
}

void btl::AutoAction::clear()
{
    attackCount_ = 0;
    defenceCount_ = 0;
    assistCount_ = 0;
    recoveryCount_ = 0;
    allDefeat_ = 0;
    for (int i = 0; i < ATTACK_MAX; i++) {
        attackActionParam_[i].clear();
    }
    for (int i = 0; i < RECOVERY_MAX; i++) {
        recoveryActionParam_[i].clear();
    }
    for (int i = 0; i < DEFENCE_MAX; i++) {
        defenceActionParam_[i].clear();
    }
    for (int i = 0; i < ASSIST_MAX; i++) {
        assistActionParam_[i].clear();
    }
    selectAction_ = 0;
    selectGroup_ = 0;
    selectTarget_ = 0;
}

void btl::AutoAction::setup(status::PlayerStatus* player, int count, int round)
{
    clear();
    turnCount_ = count;
    AutoActionParam::turnCount_ = count;
    player_ = player;
    int command = player_->haveStatusInfo_.haveStatus_.command_;
    if (command == 6) {
        setDebugAction();
        return;
    }
    AutoActionParam::bossFlag_ = command;
    AutoActionParam::setEnemyType();
    AutoActionParam::setDisableAction();
    fewMonsters_ = 1;
    if (AutoActionParam::bossFlag_ == 1 && status::g_Monster.getAliveCount() >= 6) {
        fewMonsters_ = 0;
    }
    selectAction();
    selectMaxAction();
    setSelectAction();
    setRandomAction();
    if (!round) {
        if (player_->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHI)
            || player_->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_NEMURI)
            || player_->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_PATH_1)
            || player_->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_ASTORON)) {
            return;
        }
        record(selectAction_);
        if (selectAction_ == 0x18) {
            record(0x19);
        }
        if (selectAction_ == 0x19) {
            record(0x18);
        }
        if (selectAction_ == 0x55) {
            record(0x64);
            record(0x68);
        }
        if (selectAction_ == 0x64) {
            record(0x55);
            record(0x68);
        }
        if (selectAction_ == 0x68) {
            record(0x55);
            record(0x64);
        }
        if (selectAction_ == 0x28) {
            record(0x120);
        }
        if (selectAction_ == 0x120) {
            record(0x28);
        }
        if (selectAction_ == 0x23) {
            record(0x114);
        }
        if (selectAction_ == 0x114) {
            record(0x23);
        }
        if (selectAction_ == 0x1A) {
            record(0x118);
        }
        if (selectAction_ == 0x118) {
            record(0x1A);
        }
        if (selectAction_ == 0x3E) {
            record(0x123);
        }
        if (selectAction_ == 0x123) {
            record(0x3E);
        }
    }
}

void btl::AutoAction::record(int actionIndex)
{
    switch (status::UseAction::getUseArea(actionIndex)) {
    case status::UseAction::Zero:
        break;
    case status::UseAction::One:
        if (selectGroup_ != -1) {
            AutoActionParam::actionFlag_[selectGroup_].set(actionIndex);
        }
        break;
    case status::UseAction::Group:
        if (selectGroup_ != -1) {
            AutoActionParam::actionFlag_[selectGroup_].set(actionIndex);
        }
        break;
    case status::UseAction::All:
        AutoActionParam::actionFlag_[0].set(actionIndex);
        AutoActionParam::actionFlag_[1].set(actionIndex);
        AutoActionParam::actionFlag_[2].set(actionIndex);
        AutoActionParam::actionFlag_[3].set(actionIndex);
        break;
    case status::UseAction::Horse:
        break;
    case status::UseAction::UsuallyHorse:
        break;
    case status::UseAction::BattleHorse:
        break;
    }
}

void btl::AutoAction::selectAction()
{
    add(0x46, 0);
    add(0x47, 0);
    {
        status::HaveItem& haveItem = player_->haveStatusInfo_.haveItem_;
        int count = haveItem.getCount();
        for (int i = 0; i < count; i++) {
            int itemIndex = haveItem.getItem(i);
            if (!status::UseItem::isLost(itemIndex)) {
                add(status::UseItem::getBattleUseAction(itemIndex), itemIndex);
            }
        }
    }
    {
        status::HaveAction& haveAction = player_->haveStatusInfo_.haveAction_;
        int count = haveAction.getCount();
        for (int i = 0; i < count; i++) {
            if (AutoActionParam::bossFlag_ == 0) {
                add(haveAction.getActionDown(i), 0);
            }
            else {
                add(haveAction.getAction(i), 0);
            }
        }
    }
}

void btl::AutoAction::selectMaxAction()
{
    selectMaxActionAttack();
    selectMaxActionRecovery();
    selectMaxActionAssist();
    selectMaxActionDefence();
}

void btl::AutoAction::setRandomAction()
{
    if (!player_->haveStatusInfo_.isCommandRandom()) {
        return;
    }
    AutoActionParam* autoActionParam[ACTION_MAX] = {};
    for (int i = 0; i < ACTION_MAX; i++) {
        autoActionParam[i] = NULL;
    }
    int idx = 0;
    for (int i = 0; i < attackCount_; i++) {
        autoActionParam[idx] = &attackActionParam_[i];
        idx++;
    }
    for (int i = 0; i < recoveryCount_; i++) {
        autoActionParam[idx] = &recoveryActionParam_[i];
        if ((recoveryActionParam_[i].actionIndex_ == 0x38 || recoveryActionParam_[i].actionIndex_ == 0x39) && player_->characterType_ == PLAYER) {
            int count = status::g_Party.getCarriageOutCount();
            recoveryActionParam_[i].maxGroup_ = 0;
            recoveryActionParam_[i].maxIndex_ = DssRand::rand(count);
        }
        idx++;
    }
    for (int i = 0; i < defenceCount_; i++) {
        autoActionParam[idx] = &defenceActionParam_[i];
        idx++;
    }
    for (int i = 0; i < assistCount_; i++) {
        autoActionParam[idx] = &assistActionParam_[i];
        idx++;
    }
    int index = DssRand::rand(idx);
    int actionIndex = autoActionParam[index]->actionIndex_;
    int itemIndex = autoActionParam[index]->itemIndex_;
    int groupIndex = autoActionParam[index]->maxGroup_;
    int targetIndex = autoActionParam[index]->maxIndex_;
    switch (status::UseAction::getUseArea(actionIndex)) {
    case status::UseAction::Zero:
    case status::UseAction::One:
        break;
    case status::UseAction::Group:
        targetIndex = -1;
        break;
    case status::UseAction::All:
        targetIndex = -1;
        break;
    case status::UseAction::Horse:
    case status::UseAction::UsuallyHorse:
    case status::UseAction::BattleHorse:
        targetIndex = -1;
        break;
    }
    setAction(actionIndex, itemIndex, groupIndex, targetIndex, NULL);
}

void btl::AutoAction::setSelectAction()
{
    setSelectAttackAction(false);
    setSelectAssistAction();
    setForceDefenceAction();
    setForceSelectNormalAttack();
    setSelectAttackAction(true);
    setSelectRecoveryAction();
}

void btl::AutoAction::add(int actionIndex, int itemIndex)
{
    if (!validAction(actionIndex)) {
        return;
    }
    switch (status::UseAction::getAIType(actionIndex)) {
    case status::UseAction::Attack:
        attackActionParam_[attackCount_].setup(actionIndex, itemIndex, player_, AutoActionParam::ENABLE_DAMAGE);
        if (attackActionParam_[attackCount_].allDefeat_) {
            allDefeat_ = 1;
        }
        attackCount_++;
        break;
    case status::UseAction::Defence:
    case status::UseAction::Assist:
        if (dq6::level::AIParam::getRecord(dq6::level::g_LevelDataUtility.getAIParamIndex(actionIndex))->getBaseConditionOnly()) {
            defenceActionParam_[defenceCount_].baseCondition_ = 1;
            defenceActionParam_[defenceCount_].setup(actionIndex, itemIndex, player_, AutoActionParam::ENABLE_PRIORITY);
            defenceCount_++;
        }
        else {
            assistActionParam_[assistCount_].baseCondition_ = 0;
            assistActionParam_[assistCount_].setup(actionIndex, itemIndex, player_, AutoActionParam::ENABLE_PRIORITY);
            assistCount_++;
        }
        break;
    case status::UseAction::Recovery:
        recoveryActionParam_[recoveryCount_].setup(actionIndex, itemIndex, player_, AutoActionParam::ENABLE_ALL);
        recoveryCount_++;
        break;
    case status::UseAction::Invalid:
        break;
    }
}

bool btl::AutoAction::validAction(int actionIndex)
{
    if (AutoActionParam::isDisableAction(actionIndex)) {
        return false;
    }
    if (status::g_SlimeArenaData.arenaBattle_ && !dq6::level::ActionParam::getRecord(actionIndex)->getSlimeArena()) {
        return false;
    }
    if (status::UseAction::getUseMp(actionIndex) != 0) {
        if (AutoActionParam::bossFlag_ == 3) {
            return false;
        }
        status::HaveStatusInfo& info = player_->haveStatusInfo_;
        if (status::UseAction::getUseMp(actionIndex) > info.getMp()) {
            return false;
        }
    }
    status::StatusChange& statusChange = player_->haveStatusInfo_.statusChange_;
    if (status::UseAction::isMahoton(actionIndex)) {
        if (statusChange.isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHOTON)) {
            return false;
        }
        if (statusChange.isEnable(dq6::level::ActionParam::ACTIONTYPE_FIZZLEZONE)) {
            return false;
        }
    }
    if (dq6::level::ActionParam::getRecord(actionIndex)->getDance() && statusChange.isEnable(dq6::level::ActionParam::ACTIONTYPE_ODORIFUJI)) {
        return false;
    }
    return true;
}

void btl::AutoAction::selectMaxActionAttack()
{
    if (AutoActionParam::bossFlag_ == 2) {
        return;
    }
    int max = -1;
    attackMaxIndex_ = -1;
    if (AutoActionParam::bossFlag_ == 0) {
        for (int i = 0; i < attackCount_; i++) {
            if (max < attackActionParam_[i].getSelectValue()) {
                max = attackActionParam_[i].getSelectValue();
                attackMaxIndex_ = i;
            }
        }
    }
    else if (allDefeat_) {
        int maxList[ATTACK_MAX] = {};
        for (int i = 0; i < ATTACK_MAX; i++) {
            maxList[i] = 0;
        }
        int maxCount = 0;
        for (int i = 0; i < attackCount_; i++) {
            attackActionParam_[i].print();
            if (max < attackActionParam_[i].getSelectValue()) {
                max = attackActionParam_[i].getSelectValue();
                maxCount = 1;
                maxList[0] = i;
            }
            else if (max == attackActionParam_[i].getSelectValue()) {
                maxList[maxCount] = i;
                maxCount++;
            }
        }
        int mpList[ATTACK_MAX] = {};
        for (int i = 0; i < ATTACK_MAX; i++) {
            mpList[i] = 0;
        }
        int mpCount = 0;
        int minMp = 1000;
        for (int i = 0; i < maxCount; i++) {
            int actionIndex = attackActionParam_[maxList[i]].actionIndex_;
            if (minMp > dq6::level::ActionParam::getRecord(actionIndex)->getUseMP()) {
                minMp = dq6::level::ActionParam::getRecord(actionIndex)->getUseMP();
                mpCount = 1;
                mpList[0] = i;
            }
            else if (minMp == dq6::level::ActionParam::getRecord(actionIndex)->getUseMP()) {
                mpList[mpCount] = i;
                mpCount++;
            }
        }
        if (mpCount != 0) {
            attackMaxIndex_ = maxList[mpList[DssRand::rand(mpCount)]];
        }
    }
    else {
        int maxList[ATTACK_MAX] = {};
        for (int i = 0; i < ATTACK_MAX; i++) {
            maxList[i] = 0;
        }
        int maxCount = 0;
        for (int i = 0; i < attackCount_; i++) {
            attackActionParam_[i].print();
            if (attackActionParam_[i].getSelectValue() != -1) {
                if (max < attackActionParam_[i].getSelectValue()) {
                    max = attackActionParam_[i].getSelectValue();
                    maxCount = 1;
                    maxList[0] = i;
                }
                else if (max == attackActionParam_[i].getSelectValue()) {
                    maxList[maxCount] = i;
                    maxCount++;
                }
            }
        }
        if (maxCount != 0) {
            attackMaxIndex_ = maxList[DssRand::rand(maxCount)];
        }
    }
    if (attackMaxIndex_ == -1) {
        for (int i = 0; i < attackCount_; i++) {
            if (attackActionParam_[i].actionIndex_ == 0x46) {
                attackMaxIndex_ = i;
                return;
            }
        }
    }
}

void btl::AutoAction::selectMaxActionAssist()
{
    int max = 0;
    assistMaxIndex_ = -1;
    for (int i = 0; i < assistCount_; i++) {
        if (max < assistActionParam_[i].getSelectValue()) {
            max = assistActionParam_[i].getSelectValue();
            assistMaxIndex_ = i;
        }
    }
}

void btl::AutoAction::selectMaxActionDefence()
{
    int max = -1;
    defenceMaxIndex_ = -1;
    for (int i = 0; i < defenceCount_; i++) {
        if (max < defenceActionParam_[i].getSelectValue()) {
            max = defenceActionParam_[i].getSelectValue();
            defenceMaxIndex_ = i;
        }
    }
}

void btl::AutoAction::selectMaxActionRecovery()
{
    int max = 0;
    recoveryMaxIndex_ = -1;
    for (int i = 0; i < recoveryCount_; i++) {
        if (max < recoveryActionParam_[i].getSelectValue()) {
            max = recoveryActionParam_[i].getSelectValue();
            recoveryMaxIndex_ = i;
        }
        else if (max == recoveryActionParam_[i].getSelectValue()) {
            if (recoveryActionParam_[recoveryMaxIndex_].getDamageValue() < recoveryActionParam_[i].getDamageValue()) {
                max = recoveryActionParam_[i].getSelectValue();
                recoveryMaxIndex_ = i;
            }
        }
    }
}

void btl::AutoAction::setSelectAttackAction(bool flag)
{
    if (selectAction_ != 0) {
        return;
    }
    if (attackMaxIndex_ == -1) {
        return;
    }
    if (AutoActionParam::bossFlag_ == 2) {
        if (flag && selectAction_ == 0) {
            setDefenceAction();
        }
        return;
    }
    AttackAutoActionParam& param = attackActionParam_[attackMaxIndex_];
    int actionIndex = param.actionIndex_;
    int itemIndex = param.itemIndex_;
    int groupIndex = param.maxGroup_;
    int targetIndex = param.maxIndex_;
    if (param.lastDamageRate_[param.maxDamageRateIndex_] > attackActionRatio_) {
        setAction(actionIndex, itemIndex, groupIndex, targetIndex, NULL);
        return;
    }
    if (flag && selectAction_ == 0) {
        setAction(actionIndex, itemIndex, groupIndex, targetIndex, NULL);
        if (actionIndex == 0x46) {
            if (attackActionParam_[attackMaxIndex_].getSelectValue() == -1) {
                if (status::g_Monster.getMonsterCountInGroupAlive(0)) {
                    groupIndex = 0;
                }
                else if (status::g_Monster.getMonsterCountInGroupAlive(1)) {
                    groupIndex = 1;
                }
                else if (status::g_Monster.getMonsterCountInGroupAlive(2)) {
                    groupIndex = 2;
                }
                else if (status::g_Monster.getMonsterCountInGroupAlive(3)) {
                    groupIndex = 3;
                }
                setAction(actionIndex, itemIndex, groupIndex, targetIndex, NULL);
            }
            if (groupIndex == -1) {
                setDefenceAction();
            }
        }
    }
}

void btl::AutoAction::setForceSelectNormalAttack()
{
    if (!player_->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_TAMEKEI)) {
        return;
    }
    int max = -1;
    int index = -1;
    for (int i = 0; i < attackCount_; i++) {
        if (dq6::level::ActionParam::getRecord(attackActionParam_[i].actionIndex_)->getTikaratame()) {
            if (max < attackActionParam_[i].getSelectValue()) {
                max = attackActionParam_[i].getSelectValue();
                index = i;
            }
        }
    }
    if (index != -1) {
        setAction(attackActionParam_[index].actionIndex_, attackActionParam_[index].itemIndex_, attackActionParam_[index].maxGroup_, attackActionParam_[index].maxIndex_, NULL);
    }
}

void btl::AutoAction::setSelectRecoveryAction()
{
    setAntiSleepAction();
    setRecoveryAction();
    setAntiSpazzAction();
    setAntiVenomAction();
    setRebirthAction();
}

void btl::AutoAction::setSelectAssistAction()
{
    if (selectAction_ == 0) {
        setAssistAction();
    }
}

void btl::AutoAction::setAssistAction()
{
    if (AutoActionParam::bossFlag_ == 0) {
        return;
    }
    if (assistMaxIndex_ == -1) {
        return;
    }
    AssistAutoActionParam* param = &assistActionParam_[assistMaxIndex_];
    int actionIndex = param->actionIndex_;
    int itemIndex = param->itemIndex_;
    int groupIndex = param->maxGroup_;
    int targetIndex = param->maxIndex_;
    if (status::UseAction::getUseArea(actionIndex) != status::UseAction::One) {
        targetIndex = -1;
    }
    setAction(actionIndex, itemIndex, groupIndex, targetIndex, NULL);
}

void btl::AutoAction::setForceDefenceAction()
{
    status::PlayerStatus* player = player_;
    int ratio = player->haveStatusInfo_.getHp() * 100 / player->haveStatusInfo_.getHpMax();
    if (AutoActionParam::bossFlag_ == 4 && ratio <= 30) {
        setDefenceAction();
    }
    if ((AutoActionParam::bossFlag_ == 1 || AutoActionParam::bossFlag_ == 2 || AutoActionParam::bossFlag_ == 3) && ratio <= 30 && selectAction_ == 0) {
        setDefenceAction();
    }
}

void btl::AutoAction::setDefenceAction()
{
    if (defenceMaxIndex_ == -1) {
        return;
    }
    AssistAutoActionParam* param = &defenceActionParam_[defenceMaxIndex_];
    int actionIndex = param->actionIndex_;
    int itemIndex = param->itemIndex_;
    int groupIndex = param->maxGroup_;
    int targetIndex = param->maxIndex_;
    if (status::UseAction::getUseArea(actionIndex) != status::UseAction::One) {
        targetIndex = -1;
    }
    setAction(actionIndex, itemIndex, groupIndex, targetIndex, NULL);
}

void btl::AutoAction::setRecoveryAction()
{
    if (recoveryMaxIndex_ == -1) {
        return;
    }
    int hp = 30;
    if (AutoActionParam::bossFlag_ == 4) {
        hp = 70;
    }
    if (AutoActionParam::bossFlag_ == 1) {
        hp = 40;
    }
    if (AutoActionParam::bossFlag_ == 3) {
        hp = 40;
    }
    if (AutoActionParam::bossFlag_ == 2) {
        hp = 40;
    }
    if (AutoActionParam::bossFlag_ == 0) {
        hp = 30;
    }
    if (recoveryActionParam_[recoveryMaxIndex_].isMemberHpDown(100 - hp)) {
        RecoveryAutoActionParam* param = &recoveryActionParam_[recoveryMaxIndex_];
        int actionIndex = param->actionIndex_;
        int itemIndex = param->itemIndex_;
        int groupIndex = param->maxGroup_;
        int targetIndex = param->maxIndex_;
        status::CharacterStatus* target = param->maxTarget_;
        if (status::UseAction::getUseArea(actionIndex) != status::UseAction::One) {
            targetIndex = -1;
        }
        setAction(actionIndex, itemIndex, groupIndex, targetIndex, target);
    }
}

void btl::AutoAction::setRebirthAction()
{
    if (recoveryMaxIndex_ == -1) {
        return;
    }
    if (!recoveryActionParam_[recoveryMaxIndex_].isMemberDeath()) {
        return;
    }
    int recoveryIndex = -1;
    for (int i = 0; i < recoveryCount_; i++) {
        if (recoveryActionParam_[i].actionIndex_ == 0x38) {
            recoveryIndex = i;
            break;
        }
    }
    for (int i = 0; i < recoveryCount_; i++) {
        if (recoveryActionParam_[i].actionIndex_ == 0x11B) {
            recoveryIndex = i;
            break;
        }
    }
    for (int i = 0; i < recoveryCount_; i++) {
        if (recoveryActionParam_[i].actionIndex_ == 0x39) {
            recoveryIndex = i;
            break;
        }
    }
    if (recoveryIndex != -1) {
        setAction(recoveryActionParam_[recoveryIndex].actionIndex_, 0, recoveryActionParam_[recoveryIndex].maxGroup_, recoveryActionParam_[recoveryIndex].maxIndex_, recoveryActionParam_[recoveryIndex].maxTarget_);
    }
}

void btl::AutoAction::setAntiSpazzAction()
{
    if (recoveryCount_ == 0) {
        return;
    }
    if (!recoveryActionParam_[0].getMemberSpazz()) {
        return;
    }
    int recoveryIndex = -1;
    for (int i = 0; i < recoveryCount_; i++) {
        if (recoveryActionParam_[i].actionIndex_ == 0x3C) {
            recoveryIndex = i;
            break;
        }
    }
    if (recoveryIndex != -1) {
        setAction(recoveryActionParam_[recoveryIndex].actionIndex_, -1, recoveryActionParam_[recoveryIndex].maxGroup_, recoveryActionParam_[recoveryIndex].maxIndex_, recoveryActionParam_[recoveryIndex].maxTarget_);
    }
}

void btl::AutoAction::setAntiVenomAction()
{
    if (recoveryCount_ == 0) {
        return;
    }
    if (!recoveryActionParam_[0].getMemberVenom()) {
        return;
    }
    int recoveryIndex = -1;
    for (int i = 0; i < recoveryCount_; i++) {
        if (recoveryActionParam_[i].actionIndex_ == 0x3B) {
            recoveryIndex = i;
            break;
        }
    }
    if (recoveryIndex != -1) {
        setAction(recoveryActionParam_[recoveryIndex].actionIndex_, -1, recoveryActionParam_[recoveryIndex].maxGroup_, recoveryActionParam_[recoveryIndex].maxIndex_, recoveryActionParam_[recoveryIndex].maxTarget_);
    }
}

void btl::AutoAction::setAntiSleepAction()
{
    if (recoveryCount_ == 0) {
        return;
    }
    if (!recoveryActionParam_[0].getMemberSleep()) {
        return;
    }
    int recoveryIndex = -1;
    for (int i = 0; i < recoveryCount_; i++) {
        if (recoveryActionParam_[i].actionIndex_ == 0x3C) {
            recoveryIndex = i;
            break;
        }
    }
    if (recoveryIndex != -1) {
        setAction(recoveryActionParam_[recoveryIndex].actionIndex_, -1, recoveryActionParam_[recoveryIndex].maxGroup_, recoveryActionParam_[recoveryIndex].maxIndex_, recoveryActionParam_[recoveryIndex].maxTarget_);
    }
}

void btl::AutoAction::setAction(int actionIndex, int itemIndex, int groupIndex, int targetIndex, status::CharacterStatus* target)
{
    if (actionIndex == 0x46) {
        player_->setActionCommand(SelectAttack, 0, actionIndex, 0);
    }
    else if (actionIndex == 0x47) {
        player_->setActionCommand(SelectDefence, 0, actionIndex, 0);
    }
    else if (dq6::level::ActionParam::getRecord(actionIndex)->getType() == 6) {
        status::HaveItem& haveItem = player_->haveStatusInfo_.haveItem_;
        int count = haveItem.getCount();
        for (int i = 0; i < count; i++) {
            if (itemIndex == haveItem.getItem(i)) {
                player_->setActionCommand(SelectUseItem, i, status::UseItem::getBattleUseAction(itemIndex), itemIndex);
                break;
            }
        }
    }
    else {
        player_->setSelectCommand(SelectUseAction, actionIndex);
    }
    player_->haveMonsterAction_.setActionIndex(actionIndex);
    player_->setActionCommandTarget(groupIndex, targetIndex);
    if (dq6::level::ActionParam::getRecord(actionIndex)->getDirect() == 2 && targetIndex != -1) {
        status::g_Party.setBattleMode();
        player_->setActionCommandTarget(groupIndex, &status::g_Party.getPlayerStatus(targetIndex));
    }
    selectAction_ = actionIndex;
    selectGroup_ = groupIndex;
}

void btl::AutoAction::setDebugAction()
{
    switch (player_->haveStatusInfo_.commandTypeDebug_.flag_) {
    case 0:
        setDebugDefenceAction();
        break;
    case 1:
        setDebugConfuseAction();
        break;
    case 2:
        setDebugNormalAttackAction(1);
        break;
    case 3:
        setDebugNormalAttackAction(2);
        break;
    case 4:
        setDebugNormalAttackAction(3);
        break;
    case 5:
        setDebugParupunteAction();
        break;
    case 6:
        setDebugMoreMemoryAction();
        break;
    }
    debugCount_++;
}

void btl::AutoAction::setDebugDefenceAction()
{
    setAction(0x47, 0, 0, -1, NULL);
}

void btl::AutoAction::setDebugConfuseAction()
{
    player_->haveStatusInfo_.statusChange_.setup(dq6::level::ActionParam::ACTIONTYPE_KONRAN, false);
}

void btl::AutoAction::setDebugNormalAttackAction(int count)
{
    switch (count) {
    case 1:
        setAction(0x46, 0, 0, -1, NULL);
        break;
    case 2:
        if (debugCount_ % 2 == 0) {
            setAction(0x46, 0, 0, -1, NULL);
        }
        else {
            setAction(0x47, 0, 0, -1, NULL);
        }
        break;
    case 3:
        if (debugCount_ % 5 == 0) {
            setAction(0x46, 0, 0, -1, NULL);
        }
        else {
            setAction(0x47, 0, 0, -1, NULL);
        }
        break;
    }
}

void btl::AutoAction::setDebugParupunteAction()
{
    setAction(0x3D, -1, -1, -1, NULL);
}

void btl::AutoAction::setDebugMoreMemoryAction()
{
    setAction(0x7A, 0, 0, -1, NULL);
}
