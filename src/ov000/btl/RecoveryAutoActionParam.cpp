#pragma thumb on
#include "ov000/btl/AutoAction.hpp"
#include "ov000/btl/BattleSelectTarget.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/ActionExecItem.hpp"
#include "main/status/UseAction.hpp"

inline int btl::BattleSelectTargetParam::getSourceCount() { return sourceCount_; }

void btl::RecoveryAutoActionParam::setupTarget()
{
    battleSelectTargetParam_.clear();
    if (player_->characterType_ == PLAYER) {
        BattleSelectTarget::setTargetPlayerWithDeath(&battleSelectTargetParam_, BattleSelectTarget::CONTAIN_CALLBACKMONSTER_);
    }
    if (player_->characterType_ == MONSTER) {
        BattleSelectTarget::setTargetMonster(&battleSelectTargetParam_);
    }
}

void btl::RecoveryAutoActionParam::calcEffectValue()
{
    targetCount_ = battleSelectTargetParam_.getSourceCount();
    for (int i = 0; i < targetCount_; i++) {
        if (battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.isDeath()) {
            targetEffectValue_[i] = 0;
        }
        else {
            targetEffectValue_[i] = status::UseAction::getEffectValueToPlayerMin(actionIndex_);
        }
    }
    if (status::ActionExecItem::isYamabikoHatEnable(actionIndex_, player_)) {
        for (int i = 0; i < targetCount_; i++) {
            targetEffectValue_[i] = targetEffectValue_[i] * 2;
        }
    }
}

void btl::RecoveryAutoActionParam::calcEffectValueException()
{
    int ratio = getDamageValue();
    for (int i = 0; i < targetCount_; i++) {
        targetEffectValue_[i] = targetEffectValue_[i] * ratio / 100;
    }
    if (actionIndex_ == 0x11B) {
        targetCount_ = battleSelectTargetParam_.getSourceCount();
        for (int i = 0; i < targetCount_; i++) {
            status::CharacterStatus* target = battleSelectTargetParam_.getSourceCharacterStatus(i);
            if (target->haveStatusInfo_.isDeath()) {
                int hpMax = target->haveStatusInfo_.getHpMax();
                targetEffectValue_[i] = (hpMax - target->haveStatusInfo_.getHp()) / 2;
            }
        }
    }
    if (actionIndex_ == 0x38) {
        targetCount_ = battleSelectTargetParam_.getSourceCount();
        for (int i = 0; i < targetCount_; i++) {
            status::CharacterStatus* target = battleSelectTargetParam_.getSourceCharacterStatus(i);
            if (target->haveStatusInfo_.isDeath()) {
                int hpMax = target->haveStatusInfo_.getHpMax();
                targetEffectValue_[i] = (hpMax - target->haveStatusInfo_.getHp()) / 2;
            }
        }
    }
    if (actionIndex_ == 0x39) {
        targetCount_ = battleSelectTargetParam_.getSourceCount();
        for (int i = 0; i < targetCount_; i++) {
            status::CharacterStatus* target = battleSelectTargetParam_.getSourceCharacterStatus(i);
            if (target->haveStatusInfo_.isDeath()) {
                int hpMax = target->haveStatusInfo_.getHpMax();
                targetEffectValue_[i] = hpMax - target->haveStatusInfo_.getHp();
            }
        }
    }
    if (actionIndex_ == 0x3B) {
        targetCount_ = battleSelectTargetParam_.getSourceCount();
        int minRate = 100;
        int minIndex = 100;
        minIndex = -1;
        for (int i = 0; i < targetCount_; i++) {
            status::CharacterStatus* target = battleSelectTargetParam_.getSourceCharacterStatus(i);
            if (!target->haveStatusInfo_.isDeath()) {
                int venom = false;
                if (target->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MOUDOKU)) {
                    venom = true;
                }
                int hpMax = target->haveStatusInfo_.getHpMax();
                int rate = target->haveStatusInfo_.getHp() * 100 / hpMax;
                if (venom) {
                    if (minRate > rate) {
                        minRate = rate;
                        minIndex = i;
                    }
                    targetEffectValue_[i] = 1000;
                }
            }
        }
        if (minIndex != -1) {
            targetEffectValue_[minIndex]++;
        }
    }
    if (actionIndex_ == 0x3C) {
        targetCount_ = battleSelectTargetParam_.getSourceCount();
        for (int i = 0; i < targetCount_; i++) {
            status::CharacterStatus* target = battleSelectTargetParam_.getSourceCharacterStatus(i);
            if (!target->haveStatusInfo_.isDeath()) {
                int spazz = false;
                if (target->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHI)) {
                    spazz = true;
                }
                if (spazz) {
                    targetEffectValue_[i] = 0;
                }
            }
        }
    }
}

void btl::RecoveryAutoActionParam::calcCorrectEffectValue()
{
    if (actionIndex_ == 0x38 || actionIndex_ == 0x39 || actionIndex_ == 0x11B) {
        return;
    }
    if (actionIndex_ == 0x3B) {
        return;
    }
    if (actionIndex_ == 0x3C) {
        return;
    }
    if (actionIndex_ == 0x121 || actionIndex_ == 0x4B) {
        for (int i = 0; i < targetCount_; i++) {
            if (player_ != battleSelectTargetParam_.getSourceCharacterStatus(i)) {
                lastEffectValue_[i] = 0;
            }
        }
    }
    int limit;
    if (bossFlag_ == 0) {
        limit = 30;
    }
    else if (bossFlag_ == 4) {
        limit = 70;
    }
    else {
        limit = 40;
    }
    for (int i = 0; i < targetCount_; i++) {
        if (battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.isDeath()) {
            lastEffectValue_[i] = 0;
        }
        else {
            int hpMax = battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.getHpMax();
            int hp = battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.getHp();
            lastEffectValue_[i] = dss::clamp<int>(lastEffectValue_[i], 0, hpMax - hp);
            if (limit < hp * 100 / hpMax) {
                lastEffectValue_[i] = 0;
            }
        }
    }
    int need = 0;
    if (actionIndex_ == 0x36) {
        need = 2;
    }
    if (actionIndex_ == 0x37) {
        need = 4;
    }
    int count = 0;
    for (int i = 0; i < targetCount_; i++) {
        if (lastEffectValue_[i] != 0) {
            count++;
        }
    }
    if (count < need) {
        for (int i = 0; i < targetCount_; i++) {
            lastEffectValue_[i] = 0;
        }
    }
    targetCount_ = battleSelectTargetParam_.getSourceCount();
    int minRate = 100;
    int minIndex = 100;
    minIndex = -1;
    for (int i = 0; i < targetCount_; i++) {
        if (battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.isDeath()) {
            lastEffectValue_[i] = 0;
        }
        else if (lastEffectValue_[i] != 0) {
            int hpMax = battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.getHpMax();
            int hp = battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.getHp();
            lastEffectValue_[i] = dss::clamp<int>(lastEffectValue_[i], 0, hpMax - hp);
            lastDamageRate_[i] = hp * 100 / hpMax;
            if (lastDamageRate_[i] < minRate) {
                minRate = lastDamageRate_[i];
                minIndex = i;
            }
        }
    }
    if (minIndex != -1) {
        for (int i = 0; i < targetCount_; i++) {
            if (i != minIndex && lastEffectValue_[i] != 0 && lastDamageRate_[i] != lastDamageRate_[minIndex]) {
                lastEffectValue_[i] = lastEffectValue_[minIndex] - 1;
            }
        }
    }
}

void btl::RecoveryAutoActionParam::calcTargetCount()
{
    switch (status::UseAction::getUseArea(actionIndex_)) {
    case status::UseAction::Zero:
        break;
    case status::UseAction::One:
        for (int i = 0; i < 4; i++) {
            if (battleSelectTargetParam_.getSourceCountForGroup(i) != 0 && targetGroupEffectValueCount_[i] != 0) {
                targetGroupEffectValue_[i] = targetGroupEffectValue_[i] / targetGroupEffectValueCount_[i];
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

bool btl::RecoveryAutoActionParam::isMemberHpDown(int persent)
{
    targetCount_ = battleSelectTargetParam_.getSourceCount();
    for (int i = 0; i < targetCount_; i++) {
        if (!battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.isDeath()) {
            int hpMax = battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.getHpMax();
            int hp = battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.getHp();
            if (hp <= hpMax * (100 - persent) / 100) {
                return true;
            }
        }
    }
    return false;
}

bool btl::RecoveryAutoActionParam::isMemberDeath()
{
    targetCount_ = battleSelectTargetParam_.getSourceCount();
    for (int i = 0; i < targetCount_; i++) {
        if (battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.isDeath()) {
            return true;
        }
    }
    return false;
}

int btl::RecoveryAutoActionParam::getMemberSpazz()
{
    int count = 0;
    targetCount_ = battleSelectTargetParam_.getSourceCount();
    for (int i = 0; i < targetCount_; i++) {
        if (battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHI)) {
            count++;
        }
    }
    return count;
}

int btl::RecoveryAutoActionParam::getMemberVenom()
{
    int count = 0;
    targetCount_ = battleSelectTargetParam_.getSourceCount();
    for (int i = 0; i < targetCount_; i++) {
        if (battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MOUDOKU)) {
            count++;
        }
    }
    return count;
}

int btl::RecoveryAutoActionParam::getMemberSleep()
{
    int count = 0;
    targetCount_ = battleSelectTargetParam_.getSourceCount();
    for (int i = 0; i < targetCount_; i++) {
        if (battleSelectTargetParam_.getSourceCharacterStatus(i)->haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_NEMURI)) {
            count++;
        }
    }
    return count;
}
