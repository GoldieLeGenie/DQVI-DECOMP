#pragma thumb on
#include "ov000/btl/AutoAction.hpp"
#include "ov000/btl/BattleSelectTarget.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/ActionEffectValue.hpp"
#include "main/status/ActionExecItem.hpp"
#include "main/status/ExtraAction.hpp"
#include "main/status/UseAction.hpp"

inline dq6::level::ActionParam* dq6::level::ActionParam::getRecord(int index) { return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
inline char dq6::level::ActionParam::getFubaha() { return (byte_48 & 0x4) >> 2; }
inline char dq6::level::ActionParam::getTikaratame() { return (byte_48 & 0x40) >> 6; }
inline char dq6::level::ActionParam::getBaikiru() { return (byte_48 & 0x80) >> 7; }
inline int btl::BattleSelectTargetParam::getSourceCount() { return sourceCount_; }

void btl::AttackAutoActionParam::setupBefore()
{
    addActionIndex_ = status::ActionExecItem::getActionIndexAddAction(actionIndex_, player_);
}

void btl::AttackAutoActionParam::calcEffectValue()
{
    if (player_->characterType_ == PLAYER) {
        effectValue_ = dq6::level::ActionParam::getRecord(actionIndex_)->MonsterMin;
    }
    if (player_->characterType_ == MONSTER) {
        effectValue_ = dq6::level::ActionParam::getRecord(actionIndex_)->PlayerMin;
    }
    for (int i = 0; i < MONSTER_MAX; i++) {
        targetEffectValue_[i] = effectValue_;
    }
}

void btl::AttackAutoActionParam::calcEffectValueException()
{
    if (dq6::level::ActionParam::getRecord(actionIndex_)->magictype != 0) {
        for (int i = 0; i < targetCount_; i++) {
            if (checkActionDefence(i)) {
                status::CharacterStatus* target = battleSelectTargetParam_.getSourceCharacterStatus(i);
                int value = status::getUsuallyAttackEffectValueForAI(player_, target);
                targetEffectValue_[i] = status::ActionEffectValue::getTotalEffectValue(actionIndex_, player_, target, value, targetCount_, i);
            }
        }
    }
    if (actionIndex_ == 0x49 || actionIndex_ == 0x4A) {
        if (getEnemyType() != 2 && !player_->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_TAMEKEI)) {
            BattleSelectTargetParam param;
            BattleSelectTarget::setTargetMonster(&param);
            int count = param.getSourceCount();
            for (int i = 0; i < count; i++) {
                targetEffectValue_[i] = status::getUsuallyAttackEffectValueForAI(player_, param.getSourceCharacterStatus(i)) + 1;
            }
        }
    }
    for (int i = 0; i < targetCount_; i++) {
        if (!checkActionDefence(i)) {
            continue;
        }
        if (actionIndex_ == 0x84) {
            targetEffectValue_[i] = targetEffectValue_[i] * 4 / targetCount_;
        }
        if (player_->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_TAMEKEI)
            && dq6::level::ActionParam::getRecord(actionIndex_)->getTikaratame()) {
            targetEffectValue_[i] = targetEffectValue_[i] * 200 / 100;
        }
        if (actionIndex_ == 0x86 && status::isDoubleAction(player_, actionIndex_)) {
            targetEffectValue_[i] = targetEffectValue_[i] / 2;
            targetEffectValue_[i] = targetEffectValue_[i] * 75 / 100 * 4;
        }
        else if (status::isDoubleAction(player_, actionIndex_)) {
            targetEffectValue_[i] = targetEffectValue_[i] * 75 / 100 * 2;
        }
        if (status::isAllTargetEquipment(player_, actionIndex_) || status::isGroupTargetEquipment(player_, actionIndex_)) {
            switch (i) {
            case 0:
                break;
            case 1:
                targetEffectValue_[i] = targetEffectValue_[i] * 80 / 100;
                break;
            case 2:
                targetEffectValue_[i] = targetEffectValue_[i] * 70 / 100;
                break;
            case 3:
                targetEffectValue_[i] = targetEffectValue_[i] * 50 / 100;
                break;
            case 4:
                targetEffectValue_[i] = targetEffectValue_[i] * 30 / 100;
                break;
            default:
                targetEffectValue_[i] = targetEffectValue_[i] * 20 / 100;
                break;
            }
        }
        if (player_->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_BAIKIRUTO)
            && dq6::level::ActionParam::getRecord(actionIndex_)->getBaikiru()) {
            int flag = true;
            if (i != 0) {
                if (status::isAllTargetEquipment(player_, actionIndex_)) {
                    flag = false;
                }
                if (status::isGroupTargetEquipment(player_, actionIndex_)) {
                    flag = false;
                }
                if (actionIndex_ == 0x84) {
                    flag = false;
                }
                if (actionIndex_ == 0x87) {
                    flag = false;
                }
                if (actionIndex_ == 0x93) {
                    flag = false;
                }
            }
            if (status::isDoubleAction(player_, actionIndex_)) {
                flag = false;
            }
            if (actionIndex_ == 0x86) {
                flag = false;
            }
            if (flag) {
                targetEffectValue_[i] = targetEffectValue_[i] * 200 / 100;
            }
            if (actionIndex_ == 0x86 && status::isDoubleAction(player_, actionIndex_)) {
                int value = targetEffectValue_[i] / 4;
                targetEffectValue_[i] = value * 3 + value * 200 / 100;
            }
            else if (actionIndex_ == 0x86) {
                int value = targetEffectValue_[i] / 2;
                targetEffectValue_[i] = value + value * 200 / 100;
            }
            else if (status::isDoubleAction(player_, actionIndex_)) {
                int value = targetEffectValue_[i] / 2;
                targetEffectValue_[i] = value + value * 200 / 100;
            }
        }
        status::CharacterStatus* target = battleSelectTargetParam_.getSourceCharacterStatus(i);
        targetEffectValue_[i] = status::ActionEffectValue::getEffectValueWithEquipmentAttackAI(actionIndex_, player_, target, targetEffectValue_[i]);
        if (dq6::level::ActionParam::getRecord(actionIndex_)->getFubaha()
            && target->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_FUBAHA)) {
            targetEffectValue_[i] = targetEffectValue_[i] / 2;
        }
    }
    if (status::isGroupTargetEquipment(player_, actionIndex_)) {
        for (int j = 0; j < 4; j++) {
            int index = 0;
            for (int i = 0; i < targetCount_; i++) {
                if (j == battleSelectTargetParam_.getSourceGroup(i)) {
                    switch (index) {
                    case 0:
                        break;
                    case 1:
                        targetEffectValue_[i] = targetEffectValue_[i] * 80 / 100;
                        break;
                    case 2:
                        targetEffectValue_[i] = targetEffectValue_[i] * 70 / 100;
                        break;
                    case 3:
                        targetEffectValue_[i] = targetEffectValue_[i] * 50 / 100;
                        break;
                    case 4:
                        targetEffectValue_[i] = targetEffectValue_[i] * 30 / 100;
                        break;
                    default:
                        targetEffectValue_[i] = targetEffectValue_[i] * 20 / 100;
                        break;
                    }
                    index++;
                }
            }
        }
    }
    bool hpAttack = false;
    attackKind_ = 0;
    if (actionIndex_ == 0x13) {
        hpAttack = true;
        attackKind_ = 2;
    }
    if (actionIndex_ == 0x14) {
        hpAttack = true;
        attackKind_ = 1;
    }
    if (actionIndex_ == 0x15) {
        hpAttack = true;
        attackKind_ = 0;
    }
    if (actionIndex_ == 0x56) {
        hpAttack = true;
        attackKind_ = 3;
    }
    if (actionIndex_ == 0x83) {
        hpAttack = true;
        attackKind_ = 3;
    }
    if (hpAttack) {
        for (int i = 0; i < targetCount_; i++) {
            if (checkActionDefence(i)) {
                targetEffectValue_[i] = battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.getHp();
            }
        }
    }
    if (status::ActionExecItem::isYamabikoHatEnable(actionIndex_, player_)) {
        for (int i = 0; i < targetCount_; i++) {
            targetEffectValue_[i] = targetEffectValue_[i] * 2;
        }
    }
    for (int i = 0; i < targetCount_; i++) {
        if (checkActionDefence(i)
            && battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_ASTORON2)) {
            targetEffectValue_[i] = 0;
        }
    }
    if (addActionIndex_ != 0 && dq6::level::ActionParam::getRecord(addActionIndex_)->magictype == 0x16) {
        for (int i = 0; i < targetCount_; i++) {
            targetAddEffectValue_[i] = targetEffectValue_[i] / 2;
        }
    }
    int ratio = getDamageValue();
    for (int i = 0; i < targetCount_; i++) {
        targetEffectValue_[i] = targetEffectValue_[i] * ratio / 100;
    }
}

void btl::AttackAutoActionParam::calcActionDefenceException()
{
    if (addActionIndex_ == 0) {
        return;
    }
    status::UseAction::getActionDefenceKind(addActionIndex_);
    status::UseAction::getActionDefenceType(addActionIndex_);
    for (int i = 0; i < targetCount_; i++) {
        targetAddActionDefence_[i] = battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.actionDefence_.getEffectValueAI(addActionIndex_);
    }
}

void btl::AttackAutoActionParam::calcCorrectEffectValue()
{
    int max = 0;
    for (int i = 0; i < targetCount_; i++) {
        int hp = battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.getHp();
        if (lastEffectValue_[i] != 0) {
            lastDamageRate_[i] = lastEffectValue_[i] * 100 / hp;
        }
        else {
            lastDamageRate_[i] = 0;
        }
        if (max < lastDamageRate_[i]) {
            max = lastDamageRate_[i];
            maxDamageRateIndex_ = i;
        }
    }
    for (int i = 0; i < targetCount_; i++) {
        int hp = battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.getHp();
        int damage = lastEffectValue_[i];
        int rest = hp - damage;
        if (damage != 0) {
            if (rest <= 0) {
                lastEffectValue_[i] = 120000;
                if (!bossFlag_) {
                    lastEffectValue_[i] += damage;
                }
            }
            else {
                lastEffectValue_[i] = damage;
            }
        }
        if (targetActionDefence_[i] == 0) {
            lastEffectValue_[i] = 0;
        }
        if (lastEffectValue_[i] != 0) {
            lastEffectValue_[i] += attackKind_;
        }
    }
    if (actionIndex_ == 0x49 || actionIndex_ == 0x4A) {
        disableOnceUse(actionIndex_, battleSelectTargetParam_);
    }
}

void btl::AttackAutoActionParam::calcTargetCount()
{
    status::UseAction::UseArea useArea = status::UseAction::getUseArea(actionIndex_);
    if (status::UseAction::isErrorB(actionIndex_)) {
        if (status::isGroupTargetEquipment(player_, actionIndex_)) {
            useArea = status::UseAction::Group;
        }
        if (status::isAllTargetEquipment(player_, actionIndex_)) {
            useArea = status::UseAction::All;
        }
    }
    switch (useArea) {
    case status::UseAction::Zero:
        break;
    case status::UseAction::One:
        for (int i = 0; i < 4; i++) {
            int count = battleSelectTargetParam_.getSourceCountForGroup(i);
            if (count != 0) {
                targetGroupEffectValue_[i] = targetGroupEffectValue_[i] / count;
            }
        }
        break;
    case status::UseAction::Group:
        break;
    case status::UseAction::All:
        for (int i = 0; i < 4; i++) {
            targetGroupEffectValue_[4] += targetGroupEffectValue_[i];
        }
        for (int i = 0; i < 4; i++) {
            targetGroupEffectValue_[i] = 0;
        }
        break;
    case status::UseAction::Horse:
        break;
    case status::UseAction::UsuallyHorse:
        break;
    case status::UseAction::BattleHorse:
        break;
    }
}

void btl::AttackAutoActionParam::calcSelectGroupPreview()
{
}
