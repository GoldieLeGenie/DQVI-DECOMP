#include "ov000/btl/BattleSelectSpecialTarget.hpp"
#include "ov000/btl/BattleSelectTarget.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/status/ActionEffectValue.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/UseActionParam.hpp"

#pragma thumb on

#define ACTION(type) ((dq6::level::ActionParam::ACTIONTYPE)(type))

inline void status::ActionEffectValue::clearEffectValue() { specialTargetEffectValue_ = 0; }

status::CharacterStatus* btl::BattleSelectTarget::specialTarget_[8];

void btl::BattleSelectSpecialTarget::setTargetSpecial(status::UseActionParam* useActionParam)
{
    if (useActionParam->actorCharacterStatus_->characterType_ == PLAYER) {
        setTargetSpecialToMonster(useActionParam);
    }
    if (useActionParam->actorCharacterStatus_->characterType_ == MONSTER) {
        setTargetSpecialToPlayer(useActionParam);
        useActionParam->targetCharacterStatus_[0]->haveStatusInfo_.addSpecialTargetCount();
    }
}

void btl::BattleSelectSpecialTarget::setTargetSpecialToPlayer(status::UseActionParam* useActionParam)
{
    int i;
    status::CharacterStatus* callBack;
    int aliveCount;
    int count;
    int index;
    status::g_Party.setBattleModeCarriageOutside();
    count = status::g_Party.getCount();
    aliveCount = 0;
    for (int i = 0; i < count; i++) {
        if (!status::g_Party.isInsideCarriage(i) && !status::g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()) {
            aliveCount++;
        }
    }

    switch (aliveCount) {
    case 1:
        index = 0;
        break;
    case 2: {
        int ratio[2] = { 60, 40 };
        index = dss::arrayToIndex(ratio, DssRand::rand(100), 2);
        break;
    }
    case 3: {
        int ratio[3] = { 50, 30, 20 };
        index = dss::arrayToIndex(ratio, DssRand::rand(100), 3);
        break;
    }
    case 4: {
        int ratio[4] = { 40, 30, 20, 10 };
        index = dss::arrayToIndex(ratio, DssRand::rand(100), 4);
        break;
    }
    default: {
        int ratio[5] = { 30, 30, 20, 10, 10 };
        index = dss::arrayToIndex(ratio, DssRand::rand(100), 5);
        break;
    }
    }

    status::CharacterStatus* target[5] = { 0, 0, 0, 0, 0 };
    for (int i = 0; i < 5; i++) {
        target[i] = NULL;
    }
    callBack = NULL;
    aliveCount = 0;
    for (int i = 0; i < count; i++) {
        if (!status::g_Party.isInsideCarriage(i) && !status::g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()) {
            if (status::g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.playerType_ == status::HaveStatus::TYPE_CALLBACKMONSTER) {
                callBack = &status::g_Party.getPlayerStatus(i);
            }
            target[aliveCount] = &status::g_Party.getPlayerStatus(i);
            aliveCount++;
        }
    }
    if (callBack != NULL) {
        status::CharacterStatus* temp[5] = { 0, 0, 0, 0, 0 };
        for (int i = 0; i < 5; i++) {
            temp[i] = NULL;
        }
        temp[0] = target[0];
        temp[1] = callBack;
        for (int i = 1; i < 4; i++) {
            temp[i + 1] = target[i];
        }
        for (i = 0; i < 5; i++) {
            target[i] = temp[i];
        }
    }

    useActionParam->setTargetCharacterStatus(0, target[index]);
    useActionParam->targetCount_ = 1;
    status::ActionEffectValue::clearEffectValue();
    status::ActionEffectValue::setEffectValue(useActionParam, true);
}

void btl::BattleSelectSpecialTarget::setTargetSpecialToMonster(status::UseActionParam* useActionParam)
{
    BattleSelectTargetParam targetParam;
    targetParam.clear();
    BattleSelectTarget::setTargetMonster(&targetParam);

    int selectGroup = useActionParam->actorCharacterStatus_->selectedGroup_;
    targetParam.targetGroup_ = selectGroup;
    int targetGroup = selectGroup;
    int targetCount = targetParam.getSourceCountForGroup(targetGroup);
    for (int i = 0; i < targetCount; i++) {
        BattleSelectTarget::specialTarget_[i] = targetParam.getSourceCharacterStatusForGroup(targetGroup, i);
    }
    for (int j = 0; j < 4; j++) {
        if (j != targetGroup && targetCount == 0) {
            targetCount = targetParam.getSourceCountForGroup(j);
            for (int i = 0; i < targetCount; i++) {
                targetGroup = j;
                BattleSelectTarget::specialTarget_[i] = targetParam.getSourceCharacterStatusForGroup(j, i);
            }
        }
    }

    int damage[8];
    for (int i = 0; i < 8; i++) {
        damage[i] = 0;
    }
    for (int i = 0; i < targetCount; i++) {
        if (!BattleSelectTarget::specialTarget_[i]->haveStatusInfo_.statusChange_.isEnable(ACTION(0x37))) {
            BattleSelectTarget::specialTarget_[i]->haveStatusInfo_.statusChange_.isEnable(ACTION(0x38));
        }
    }
    for (int i = 0; i < targetCount; i++) {
        if (!BattleSelectTarget::specialTarget_[i]->haveStatusInfo_.statusChange_.isEnable(ACTION(0x37))
            && !BattleSelectTarget::specialTarget_[i]->haveStatusInfo_.statusChange_.isEnable(ACTION(0x38))) {
            useActionParam->setTargetCharacterStatus(0, BattleSelectTarget::specialTarget_[i]);
            status::ActionEffectValue::clearEffectValue();
            status::ActionEffectValue::setEffectValue(useActionParam, true);
            useActionParam->unknown114_ = useActionParam->effectValue_;
            break;
        }
    }
    for (int i = 0; i < targetCount; i++) {
        damage[i] = useActionParam->playerEffectValue_;
        if (BattleSelectTarget::specialTarget_[i]->haveStatusInfo_.statusChange_.isDefenceEnable()) {
            damage[i] /= 2;
        }
        BattleSelectTarget::specialTarget_[i]->haveStatusInfo_.setSpecialTargetDamage(damage[i]);
    }

    int count = targetCount;
    count = setTargetSpecialToMonsterNoAstoron(count);
    if (count == 1) {
        setTargetSpecialToParam2(useActionParam);
        return;
    }
    count = setTargetSpecialToMonsterNoSleep(count);
    if (count == 1) {
        setTargetSpecialToParam2(useActionParam);
        return;
    }
    count = setTargetSpecialToMonsterNoSpazz2(count);
    if (count == 1) {
        setTargetSpecialToParam2(useActionParam);
        return;
    }
    count = setTargetSpecialToMonsterNoConfusion2(count);
    if (count == 1) {
        setTargetSpecialToParam2(useActionParam);
        return;
    }
    count = setTargetSpecialToMonsterNearDeath2(count);
    if (count == 1) {
        setTargetSpecialToParam2(useActionParam);
        return;
    }
    count = setTargetSpecialToMonsterHpMin2(count);
    if (count == 1) {
        setTargetSpecialToParam2(useActionParam);
        return;
    }
}

int btl::BattleSelectSpecialTarget::setTargetSpecialToMonsterNoAstoron(int targetCount)
{
    int tempCount = 0;
    status::CharacterStatus* tempTarget[8] = { 0 };
    for (int i = 0; i < 8; i++) {
        tempTarget[i] = NULL;
    }
    for (int i = 0; i < targetCount; i++) {
        if (!BattleSelectTarget::specialTarget_[i]->haveStatusInfo_.statusChange_.isEnable(ACTION(0x14))) {
            tempTarget[tempCount++] = BattleSelectTarget::specialTarget_[i];
        }
    }
    if (tempCount != 0) {
        for (int i = 0; i < 8; i++) {
            BattleSelectTarget::specialTarget_[i] = NULL;
        }
        for (int i = 0; i < tempCount; i++) {
            BattleSelectTarget::specialTarget_[i] = tempTarget[i];
        }
    }
    else {
        tempCount = targetCount;
    }
    return tempCount;
}

int btl::BattleSelectSpecialTarget::setTargetSpecialToMonsterNoSleep(int targetCount)
{
    int tempCount = 0;
    status::CharacterStatus* tempTarget[8] = { 0 };
    for (int i = 0; i < 8; i++) {
        tempTarget[i] = NULL;
    }
    for (int i = 0; i < targetCount; i++) {
        if (!BattleSelectTarget::specialTarget_[i]->haveStatusInfo_.statusChange_.isEnable(ACTION(0x16))) {
            tempTarget[tempCount++] = BattleSelectTarget::specialTarget_[i];
        }
    }
    if (tempCount != 0) {
        for (int i = 0; i < 8; i++) {
            BattleSelectTarget::specialTarget_[i] = NULL;
        }
        for (int i = 0; i < tempCount; i++) {
            BattleSelectTarget::specialTarget_[i] = tempTarget[i];
        }
    }
    else {
        tempCount = targetCount;
    }
    return tempCount;
}

int btl::BattleSelectSpecialTarget::setTargetSpecialToMonsterNoSpazz2(int targetCount)
{
    int tempCount = 0;
    status::CharacterStatus* tempTarget[8] = { 0 };
    for (int i = 0; i < 8; i++) {
        tempTarget[i] = NULL;
    }
    for (int i = 0; i < targetCount; i++) {
        if (!BattleSelectTarget::specialTarget_[i]->haveStatusInfo_.statusChange_.isEnable(ACTION(0x15))) {
            tempTarget[tempCount++] = BattleSelectTarget::specialTarget_[i];
        }
    }
    if (tempCount != 0) {
        for (int i = 0; i < 8; i++) {
            BattleSelectTarget::specialTarget_[i] = NULL;
        }
        for (int i = 0; i < tempCount; i++) {
            BattleSelectTarget::specialTarget_[i] = tempTarget[i];
        }
    }
    else {
        tempCount = targetCount;
    }
    return tempCount;
}

int btl::BattleSelectSpecialTarget::setTargetSpecialToMonsterNoConfusion2(int targetCount)
{
    int tempCount = 0;
    status::CharacterStatus* tempTarget[8] = { 0 };
    for (int i = 0; i < 8; i++) {
        tempTarget[i] = NULL;
    }
    for (int i = 0; i < targetCount; i++) {
        if (!BattleSelectTarget::specialTarget_[i]->haveStatusInfo_.statusChange_.isEnable(ACTION(0x24))) {
            tempTarget[tempCount++] = BattleSelectTarget::specialTarget_[i];
        }
    }
    if (tempCount != 0) {
        for (int i = 0; i < 8; i++) {
            BattleSelectTarget::specialTarget_[i] = NULL;
        }
        for (int i = 0; i < tempCount; i++) {
            BattleSelectTarget::specialTarget_[i] = tempTarget[i];
        }
    }
    else {
        tempCount = targetCount;
    }
    return tempCount;
}

int btl::BattleSelectSpecialTarget::setTargetSpecialToMonsterNearDeath2(int targetCount)
{
    int tempCount = 0;
    status::CharacterStatus* tempTarget[8] = { 0 };
    for (int i = 0; i < 8; i++) {
        tempTarget[i] = NULL;
    }
    for (int i = 0; i < targetCount; i++) {
        int damage = BattleSelectTarget::specialTarget_[i]->haveStatusInfo_.getSpecialTargetDamage();
        if (BattleSelectTarget::specialTarget_[i]->haveStatusInfo_.getHp() <= damage) {
            tempTarget[tempCount++] = BattleSelectTarget::specialTarget_[i];
        }
    }
    if (tempCount != 0) {
        for (int i = 0; i < 8; i++) {
            BattleSelectTarget::specialTarget_[i] = NULL;
        }
        for (int i = 0; i < tempCount; i++) {
            BattleSelectTarget::specialTarget_[i] = tempTarget[i];
        }

        int hpMax = 0;
        status::CharacterStatus* hpMaxTarget = NULL;
        for (int i = 0; i < tempCount; i++) {
            if (hpMax < BattleSelectTarget::specialTarget_[i]->haveStatusInfo_.getHp()) {
                hpMax = BattleSelectTarget::specialTarget_[i]->haveStatusInfo_.getHp();
                hpMaxTarget = BattleSelectTarget::specialTarget_[i];
            }
        }
        if (hpMaxTarget != NULL) {
            tempCount = 1;
            for (int i = 0; i < 8; i++) {
                BattleSelectTarget::specialTarget_[i] = NULL;
            }
            BattleSelectTarget::specialTarget_[0] = hpMaxTarget;
        }
    }
    else {
        tempCount = targetCount;
    }
    return tempCount;
}

int btl::BattleSelectSpecialTarget::setTargetSpecialToMonsterHpMin2(int targetCount)
{
    status::CharacterStatus* tempTarget;
    int rest[8];
    for (int i = 0; i < targetCount; i++) {
        rest[i] = 0;
    }
    for (int i = 0; i < targetCount; i++) {
        int damage = BattleSelectTarget::specialTarget_[i]->haveStatusInfo_.getSpecialTargetDamage();
        rest[i] = BattleSelectTarget::specialTarget_[i]->haveStatusInfo_.getHp() - damage;
    }
    int index = dss::arrayToMinIndex(rest, targetCount);
    tempTarget = BattleSelectTarget::specialTarget_[index];
    for (int i = 0; i < 8; i++) {
        BattleSelectTarget::specialTarget_[i] = NULL;
    }
    BattleSelectTarget::specialTarget_[0] = tempTarget;
    return 1;
}

void btl::BattleSelectSpecialTarget::setTargetSpecialToParam2(status::UseActionParam* useActionParam)
{
    if (BattleSelectTarget::specialTarget_[0] == NULL) {
        return;
    }
    if (BattleSelectTarget::specialTarget_[0]->haveStatusInfo_.statusChange_.isEnable(ACTION(0x37))
        || BattleSelectTarget::specialTarget_[0]->haveStatusInfo_.statusChange_.isEnable(ACTION(0x38))
        || BattleSelectTarget::specialTarget_[0]->haveStatusInfo_.statusChange_.isDefenceEnable()) {
        useActionParam->setTargetCharacterStatus(0, BattleSelectTarget::specialTarget_[0]);
        status::ActionEffectValue::clearEffectValue();
        status::ActionEffectValue::setEffectValue(useActionParam, true);
        BattleSelectTarget::specialTarget_[0]->haveStatusInfo_.setSpecialTargetDamage(useActionParam->effectValue_);
    }
    useActionParam->setTargetCharacterStatus(0, BattleSelectTarget::specialTarget_[0]);
    useActionParam->targetCount_ = 1;
    useActionParam->unknown114_ = BattleSelectTarget::specialTarget_[0]->haveStatusInfo_.getSpecialTargetDamage();
}

bool btl::BattleSelectSpecialTarget::setTargetCrossFire(status::UseActionParam* useActionParam)
{
    int selectIndex;
    BattleSelectTargetParam targetParam;
    targetParam.clear();
    targetParam.actorCharacterStatus_ = useActionParam->actorCharacterStatus_;
    if (useActionParam->actorCharacterStatus_->characterType_ == PLAYER) {
        BattleSelectTarget::setTargetMonster(&targetParam);
    }
    if (useActionParam->actorCharacterStatus_->characterType_ == MONSTER) {
        BattleSelectTarget::setTargetPlayer(&targetParam, BattleSelectTarget::NOT_CONTAIN_CALLBACKMONSTER);
    }

    int crossFire = useActionParam->actorCharacterStatus_->haveBattleStatus_.crossFire_;
    if (crossFire == 0) {
        return false;
    }
    if (crossFire == 1) {
        int i;
        selectIndex = -1;
        int crossFireTarget = useActionParam->actorCharacterStatus_->haveBattleStatus_.crossFireTarget_;
        if (crossFireTarget != -1) {
            int targetCount = targetParam.sourceCount_;
            for (i = 0; i < targetCount; i++) {
                if (crossFireTarget == targetParam.getSourceCharacterStatus(i)->arrayIndex_) {
                    selectIndex = i;
                    break;
                }
            }
        }
        if (selectIndex == -1) {
            crossFireTarget = -1;
        }
        if (crossFireTarget == -1) {
            selectIndex = DssRand::rand(targetParam.sourceCount_);
            targetParam.actorCharacterStatus_->haveBattleStatus_.crossFireTarget_ = targetParam.getSourceCharacterStatus(selectIndex)->arrayIndex_;
        }
        useActionParam->setTargetCharacterStatus(0, targetParam.getSourceCharacterStatus(selectIndex));
        useActionParam->targetCount_ = 1;
    }
    if (crossFire == 2) {
        int rest[8];
        for (int i = 0; i < 8; i++) {
            rest[i] = 0;
        }
        int targetCount = targetParam.targetCount_;
        for (int i = 0; i < targetCount; i++) {
            rest[i] = targetParam.getSourceCharacterStatus(i)->haveStatusInfo_.getHp();
        }
        int index = dss::arrayToMinIndex(rest, targetCount);
        useActionParam->setTargetCharacterStatus(0, targetParam.getSourceCharacterStatus(index));
        useActionParam->targetCount_ = 1;
    }
    if (crossFire == 3) {
        targetParam.setTargetCharacterStatus(0, targetParam.getSourceCharacterStatus(targetParam.targetCount_ - 1));
        targetParam.targetCount_ = 1;
        useActionParam->setTargetCharacterStatus(0, targetParam.getSourceCharacterStatus(0));
        useActionParam->targetCount_ = 1;
    }
    return true;
}
