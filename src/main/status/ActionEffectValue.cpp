#pragma ipa file
#include "main/status/ActionEffectValue.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/ExtraAction.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/leveldata/ItemData.hpp"
#include "main/dss/RandomGenerator.hpp"


using dq6::level::ActionParam;

inline ActionParam* ActionParam::getRecord(int index)
{
    return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::ItemData* dq6::level::ItemData::getRecord(int index)
{
    return (ItemData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline void status::ActionEffectValue::addActionDefence(UseActionParam* useActionParam, int ratio)
{
    useActionParam->actionDefenceValue_ = useActionParam->actionDefenceValue_ * ratio / 1000;
}

int status::ActionEffectValue::specialTargetEffectValue_;
int status::ActionEffectValue::normalAttackFlag_;

THUMB void status::ActionEffectValue::execActionDefence(UseActionParam* useActionParam)
{
    execActionDefenceBasic(useActionParam);
    setEffectValueWithEquipmentActionDefence(useActionParam);
}

THUMB __declspec(noinline) void status::ActionEffectValue::execActionDefenceBasic(UseActionParam* useActionParam)
{
    CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    int actionIndex = useActionParam->actionIndex_;
    if (target == NULL) {
        useActionParam->actionDefenceValue_ = 1000;
    } else {
        useActionParam->actionDefenceValue_ = target->haveStatusInfo_.actionDefence_.getEffectValue(actionIndex);
    }
    if (actionIndex == 0x81) {
        useActionParam->actionDefenceValue_ = 1000;
    }
    if (actionIndex == 0x16 && target->characterType_ == PLAYER) {
        useActionParam->actionDefenceValue_ = 0;
    }
    if (actionIndex >= 0x1f8 && actionIndex <= 0x1fb) {
        useActionParam->actionDefenceValue_ = 1000;
    }
    useActionParam->setPlayerEffectValue(useActionParam->playerEffectValue_ * useActionParam->actionDefenceValue_ / 1000);
    useActionParam->setMonsterEffectValue(useActionParam->monsterEffectValue_ * useActionParam->actionDefenceValue_ / 1000);
}

THUMB __declspec(noinline) void status::ActionEffectValue::setEffectValue(UseActionParam* useActionParam, bool flag)
{
    if (specialTargetEffectValue_ == 0) {
        if (flag) {
            specialTargetEffectValue_ = 1;
        }
        setEffectValueNormalAttack(useActionParam);
        setEffectValueBasic(useActionParam);
        setEffectValueWithDoubleAttack(useActionParam);
        setEffectValueException(useActionParam);
    }
}

THUMB __declspec(noinline) void status::ActionEffectValue::setEffectValueNormalAttack(UseActionParam* useActionParam)
{
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    if (actor != NULL && target != NULL) {
        int effectValue = getUsuallyAttackEffectValue(actor, target);
        useActionParam->effectValueOrg_ = getLastUsuallyAttackEffectValue();
        useActionParam->effectValue_ = effectValue;
        useActionParam->setPlayerEffectValue(effectValue);
        useActionParam->setMonsterEffectValue(effectValue);
        useActionParam->lastAttackEffectValue_ = getLastUsuallyAttackEffectValue();
    }
}

THUMB __declspec(noinline) void status::ActionEffectValue::setEffectValueBasic(UseActionParam* useActionParam)
{
    CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    int actionIndex = useActionParam->actionIndex_;
    if (target == NULL) {
        return;
    }
    int playerEffectValue = UseAction::getEffectValueToPlayer(actionIndex);
    int monsterEffectValue = UseAction::getEffectValueToMonster(actionIndex);
    if (playerEffectValue + monsterEffectValue == 0) {
        return;
    }
    useActionParam->setPlayerEffectValue(playerEffectValue);
    useActionParam->setMonsterEffectValue(monsterEffectValue);
    if (target->characterType_ == PLAYER) {
        useActionParam->effectValue_ = useActionParam->playerEffectValue_;
        useActionParam->effectValueOrg_ = useActionParam->playerEffectValue_;
    } else {
        useActionParam->effectValue_ = useActionParam->monsterEffectValue_;
        useActionParam->effectValueOrg_ = useActionParam->monsterEffectValue_;
    }
}

THUMB __declspec(noinline) void status::ActionEffectValue::setEffectValueAdd(UseActionParam* useActionParam, int ratio, int offset)
{
    useActionParam->effectValueOrg_ = ratio * useActionParam->effectValue_ / 1000 + offset;
    useActionParam->effectValue_ = ratio * useActionParam->effectValue_ / 1000 + offset;
    useActionParam->setPlayerEffectValue(ratio * useActionParam->playerEffectValue_ / 1000 + offset);
    useActionParam->setMonsterEffectValue(ratio * useActionParam->monsterEffectValue_ / 1000 + offset);
}

THUMB void status::ActionEffectValue::execEffectValueWithEquipment(UseActionParam* useActionParam)
{
    setEffectValueWithEquipmentAttack(useActionParam);
    setEffectValueWithEquipmentDefence(useActionParam);
}

THUMB __declspec(noinline) void status::ActionEffectValue::setEffectValueWithEquipmentAttack(UseActionParam* useActionParam)
{
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    if (!UseAction::isDamageC(useActionParam->actionIndex_)) {
        return;
    }
    if ((actor->haveStatusInfo_.haveEquipment_.isEquipment(0x12) || actor->haveStatusInfo_.haveEquipment_.isEquipment(0x46))
        && target->haveBattleStatus_.zombi_ && !actor->haveStatusInfo_.isKaishin()) {
        useActionParam->setPlayerEffectValue(useActionParam->playerEffectValue_ * 3 / 2);
        useActionParam->setMonsterEffectValue(useActionParam->monsterEffectValue_ * 3 / 2);
    }
    if ((actor->haveStatusInfo_.haveEquipment_.isEquipment(0xd) || actor->haveStatusInfo_.haveEquipment_.isEquipment(0x43))
        && target->haveBattleStatus_.dragon_ && !actor->haveStatusInfo_.isKaishin()) {
        useActionParam->effectValue_ = useActionParam->effectValue_ * 3 / 2;
        useActionParam->effectValueOrg_ = useActionParam->effectValueOrg_ * 3 / 2;
        useActionParam->setPlayerEffectValue(useActionParam->playerEffectValue_ * 3 / 2);
        useActionParam->setMonsterEffectValue(useActionParam->monsterEffectValue_ * 3 / 2);
    }
}

THUMB short status::ActionEffectValue::getEffectValueWithEquipmentAttackAI(int actionIndex, CharacterStatus* actor, CharacterStatus* target, short value)
{
    if (!UseAction::isDamageC(actionIndex)) {
        return value;
    }
    if ((actor->haveStatusInfo_.haveEquipment_.isEquipment(0x12) || actor->haveStatusInfo_.haveEquipment_.isEquipment(0x46))
        && target->haveBattleStatus_.zombi_ && !actor->haveStatusInfo_.isKaishin()) {
        value = value * 150 / 100;
    }
    if ((actor->haveStatusInfo_.haveEquipment_.isEquipment(0xd) || actor->haveStatusInfo_.haveEquipment_.isEquipment(0x43))
        && target->haveBattleStatus_.dragon_ && !actor->haveStatusInfo_.isKaishin()) {
        value = value * 150 / 100;
    }
    return value;
}

THUMB __declspec(noinline) void status::ActionEffectValue::setEffectValueWithEquipmentDefence(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    if (target == NULL) {
        return;
    }
    int value = getDamageValueWithEquipmentDefence(target->haveStatusInfo_.haveEquipment_.getEquipment(ITEM_ARMOR, 0), actionIndex);
    if (value) {
        setEffectValueAdd(useActionParam, 1000, -value);
    }
    value = getDamageValueWithEquipmentDefence(target->haveStatusInfo_.haveEquipment_.getEquipment(ITEM_SHIELD, 0), actionIndex);
    if (value) {
        setEffectValueAdd(useActionParam, 1000, -value);
    }
    value = getDamageValueWithEquipmentDefence(target->haveStatusInfo_.haveEquipment_.getEquipment(ITEM_HELMET, 0), actionIndex);
    if (value) {
        setEffectValueAdd(useActionParam, 1000, -value);
    }
}

THUMB __declspec(noinline) int status::ActionEffectValue::getDamageValueWithEquipmentDefence(int itemIndex, int actionIndex)
{
    int value = dq6::level::ItemData::getRecord(itemIndex)->defenceDamage;
    if (value != 0) {
        bool flag = false;
        if ((char)((dq6::level::ItemData::getRecord(itemIndex)->byte_29 & 0x40) >> 6) && UseAction::getActionDefenceKind2(actionIndex) == ActionParam::DEFENCE_MERA) {
            flag = true;
        }
        if ((char)((dq6::level::ItemData::getRecord(itemIndex)->byte_29 & 0x80) >> 7) && UseAction::getActionDefenceKind2(actionIndex) == ActionParam::DEFENCE_GIRA) {
            flag = true;
        }
        if ((char)(dq6::level::ItemData::getRecord(itemIndex)->byte_2A & 1) && UseAction::getActionDefenceKind2(actionIndex) == ActionParam::DEFENCE_IO) {
            flag = true;
        }
        if ((char)((dq6::level::ItemData::getRecord(itemIndex)->byte_2A & 2) >> 1) && UseAction::getActionDefenceKind2(actionIndex) == ActionParam::DEFENCE_HYADO) {
            flag = true;
        }
        if ((char)((dq6::level::ItemData::getRecord(itemIndex)->byte_2A & 4) >> 2) && UseAction::getActionDefenceKind2(actionIndex) == ActionParam::DEFENCE_BAGI) {
            flag = true;
        }
        if ((char)((dq6::level::ItemData::getRecord(itemIndex)->byte_2A & 8) >> 3) && UseAction::getActionDefenceKind2(actionIndex) == ActionParam::DEFENCE_FIRE) {
            flag = true;
        }
        if ((char)((dq6::level::ItemData::getRecord(itemIndex)->byte_2A & 0x10) >> 4) && UseAction::getActionDefenceKind2(actionIndex) == ActionParam::DEFENCE_BLIZZARD) {
            flag = true;
        }
        if (!flag) {
            value = 0;
        }
    }
    return value;
}

THUMB __declspec(noinline) void status::ActionEffectValue::setEffectValueWithEquipmentActionDefence(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    if (target == NULL) {
        return;
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipment(0x79)) {
        bool flag = false;
        if (UseAction::getActionDefenceKind2(actionIndex) == ActionParam::DEFENCE_ZAKI) {
            flag = true;
        }
        if (flag) {
            if (DssRand::rand(2) == 0) {
                addActionDefence(useActionParam, 1000);
            } else {
                addActionDefence(useActionParam, 0);
            }
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipment(0xad)) {
        bool flag = false;
        switch (UseAction::getActionDefenceKind2(actionIndex)) {
        case ActionParam::DEFENCE_ZAKI:
        case ActionParam::DEFENCE_MEDAPANI:
        case ActionParam::DEFENCE_RARIHO:
        case ActionParam::DEFENCE_MAHOTOON:
        case ActionParam::DEFENCE_RARIHOMA:
            flag = true;
        }
        if (flag) {
            if (DssRand::rand(8) == 0) {
                addActionDefence(useActionParam, 1000);
            } else {
                addActionDefence(useActionParam, 0);
            }
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipment(0xba)) {
        bool flag = false;
        switch (UseAction::getActionDefenceKind2(actionIndex)) {
        case ActionParam::DEFENCE_ZAKI:
        case ActionParam::DEFENCE_MEDAPANI:
        case ActionParam::DEFENCE_RARIHO:
        case ActionParam::DEFENCE_MAHOTOON:
        case ActionParam::DEFENCE_RARIHOMA:
            flag = true;
        }
        if (flag) {
            if (DssRand::rand(8) == 0) {
                addActionDefence(useActionParam, 1000);
            } else {
                addActionDefence(useActionParam, 0);
            }
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipment(0xb1)) {
        bool flag = false;
        switch (UseAction::getActionDefenceKind2(actionIndex)) {
        case ActionParam::DEFENCE_ZAKI:
        case ActionParam::DEFENCE_MEDAPANI:
        case ActionParam::DEFENCE_RARIHO:
        case ActionParam::DEFENCE_MAHOTOON:
        case ActionParam::DEFENCE_RARIHOMA:
            flag = true;
        }
        if (flag) {
            if (DssRand::rand(8) == 0) {
                addActionDefence(useActionParam, 1000);
            } else {
                addActionDefence(useActionParam, 0);
            }
        }
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipment(0xb3)) {
        bool flag = false;
        switch (UseAction::getActionDefenceKind2(actionIndex)) {
        case ActionParam::DEFENCE_ZAKI:
        case ActionParam::DEFENCE_MEDAPANI:
        case ActionParam::DEFENCE_RARIHO:
        case ActionParam::DEFENCE_MAHOTOON:
        case ActionParam::DEFENCE_RARIHOMA:
            flag = true;
        }
        if (flag) {
            if (DssRand::rand(4) == 0) {
                addActionDefence(useActionParam, 1000);
            } else {
                addActionDefence(useActionParam, 0);
            }
        }
    }
}

THUMB __declspec(noinline) void status::ActionEffectValue::setEffectValueException(UseActionParam* useActionParam)
{
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    int actionIndex = useActionParam->actionIndex_;
    int targetCount = useActionParam->targetCount_;
    normalAttackFlag_ = 0;
    int magictype = ActionParam::getRecord(actionIndex)->magictype;
    int value = useActionParam->effectValue_;
    switch (magictype) {
    case 0x12:
        value = value * 200 / 100 / targetCount;
        break;
    case 0x13:
        value = getMultiTargetEffectValue(useActionParam->currentTarget_, value);
        break;
    case 0x15:
        value = actor->haveStatusInfo_.effectValue2Total_ * 25 / 100;
        break;
    case 0x16:
        value = target->haveStatusInfo_.effectValue2Total_ * 50 / 100;
        break;
    case 0x17:
        value = useActionParam->unknown13C_;
        break;
    case 0x18:
        value = useActionParam->unknown13C_ * 200 / 100;
        break;
    case 0x29:
        value = useActionParam->unknown134_ * 25 / 100;
        break;
    case 0x2f:
        value = actor->haveStatusInfo_.effectValueTotal_ * 25 / 100;
        break;
    }
    int effectValue = getEffectValue(actionIndex, actor, target, value, 0, 0, 0);
    if (actionIndex == 0x85 && DssRand::rand(8) < 5) {
        effectValue = 0;
        actor->haveStatusInfo_.setKaishin(false);
        actor->haveStatusInfo_.setMiss(true);
    }
    if (actionIndex == 0x1d1 && DssRand::rand(4) == 0) {
        effectValue = 0;
    }
    if (normalAttackFlag_ == 0) {
        useActionParam->effectValueOrg_ = effectValue;
    }
    useActionParam->effectValue_ = effectValue;
    useActionParam->setPlayerEffectValue(effectValue);
    useActionParam->setMonsterEffectValue(effectValue);
}

THUMB int status::ActionEffectValue::getTotalEffectValue(int actionIndex, CharacterStatus* actor, CharacterStatus* target, int value, int targetCount, int targetIndex)
{
    return getEffectValue(actionIndex, actor, target, value, targetCount, targetIndex, 1);
}

THUMB __declspec(noinline) int status::ActionEffectValue::getEffectValue(int actionIndex, CharacterStatus* actor, CharacterStatus* target, int value, int targetCount, int targetIndex, int total)
{
    int base;
    switch (ActionParam::getRecord(actionIndex)->magictype) {
    case 0x0:
        normalAttackFlag_ = 1;
        break;
    case 0x1:
        normalAttackFlag_ = 1;
        break;
    case 0x2:
        normalAttackFlag_ = 1;
        break;
    case 0x3:
        normalAttackFlag_ = 1;
        value = value * 25 / 100;
        break;
    case 0x4:
        normalAttackFlag_ = 1;
        value = value * 50 / 100;
        break;
    case 0x5:
        normalAttackFlag_ = 1;
        value = value * 75 / 100;
        break;
    case 0x6:
        normalAttackFlag_ = 1;
        value = value * 80 / 100;
        break;
    case 0x7:
        normalAttackFlag_ = 1;
        value = value * 125 / 100;
        break;
    case 0x8:
        normalAttackFlag_ = 1;
        value = value * 150 / 100;
        break;
    case 0x9:
        normalAttackFlag_ = 1;
        value = value * 200 / 100;
        break;
    case 0xa:
        normalAttackFlag_ = 1;
        value = value * 250 / 100;
        break;
    case 0xb:
        normalAttackFlag_ = 1;
        if (target->haveBattleStatus_.slime_) {
            value = value * 150 / 100;
        }
        break;
    case 0xc:
        normalAttackFlag_ = 1;
        if (target->haveBattleStatus_.air_) {
            value = value * 150 / 100;
        }
        break;
    case 0xd:
        normalAttackFlag_ = 1;
        if (target->haveBattleStatus_.dragon_) {
            value = value * 150 / 100;
        }
        break;
    case 0xe:
        normalAttackFlag_ = 1;
        if (target->haveBattleStatus_.zombi_) {
            value = value * 150 / 100;
        }
        break;
    case 0xf:
        normalAttackFlag_ = 1;
        if (target->haveBattleStatus_.metal_) {
            value = value * 150 / 100 + 1;
        }
        break;
    case 0x10:
        normalAttackFlag_ = 1;
        value = value * 50 / 100 + 0x43;
        break;
    case 0x11:
        normalAttackFlag_ = 1;
        value = value * 50 / 100 + 0x96;
        break;
    case 0x12:
        normalAttackFlag_ = 1;
        if (targetCount) {
            value = value * 200 / 100 / targetCount;
        }
        break;
    case 0x13:
        normalAttackFlag_ = 1;
        value = getMultiTargetEffectValue(targetIndex, value);
        break;
    case 0x14:
        normalAttackFlag_ = 1;
        value = value * 75 / 100;
        break;
    case 0x19:
        normalAttackFlag_ = 1;
        base = actor->haveStatusInfo_.getAttack(0);
        if (!total) {
            value = getActionRandomVariation(base, 15, -5);
        } else {
            value = base * 85 / 100;
        }
        break;
    case 0x1a:
        normalAttackFlag_ = 1;
        base = actor->haveStatusInfo_.getAttack(0);
        value = base * (DssRand::rand(11) + 64) / 64;
        break;
    case 0x1b:
        normalAttackFlag_ = 1;
        base = actor->haveStatusInfo_.haveStatus_.level_;
        value = base + DssRand::rand(8) + 1;
        break;
    case 0x1c:
        normalAttackFlag_ = 1;
        value = actor->haveStatusInfo_.haveStatus_.level_ * 25 / 100 + 5;
        base = target->haveStatusInfo_.getMp();
        if (value <= 0) {
            value = 0;
        }
        if (value >= base) {
            value = base;
        }
        break;
    case 0x1d:
        normalAttackFlag_ = 1;
        base = actor->haveStatusInfo_.haveStatus_.level_ * 2 + 0x32;
        if (base <= 0) {
            base = 0;
        }
        if (base >= 0x96) {
            base = 0x96;
        }
        if (!total) {
            value = getActionRandomVariation(base, 10, 10);
        } else {
            value = base * 90 / 100;
        }
        break;
    case 0x1e:
        normalAttackFlag_ = 1;
        base = actor->haveStatusInfo_.haveStatus_.level_ * 3 + 10;
        if (base <= 0) {
            base = 0;
        }
        if (base >= 0xb4) {
            base = 0xb4;
        }
        if (!total) {
            value = getActionRandomVariation(base, 15, 15);
        } else {
            value = base * 85 / 100;
        }
        break;
    case 0x1f:
        normalAttackFlag_ = 1;
        base = actor->haveStatusInfo_.haveStatus_.level_ * 2 + 0x19;
        if (!total) {
            value = getActionRandomVariation(base, 10, 10);
        } else {
            value = base * 90 / 100;
        }
        break;
    case 0x20:
        normalAttackFlag_ = 1;
        base = actor->haveStatusInfo_.getHpMax();
        if (!total) {
            value = getActionRandomVariation(base, 80, -70);
        } else {
            value = base * 20 / 100;
        }
        break;
    case 0x21:
        normalAttackFlag_ = 1;
        value = actor->haveStatusInfo_.getHpMax();
        if (value / 6 != 0) {
            value = value / 6;
        } else {
            value = 1;
        }
        if (value <= 0) {
            value = 0;
        }
        if (value >= 999) {
            value = 999;
        }
        break;
    case 0x22:
        normalAttackFlag_ = 1;
        value = actor->haveStatusInfo_.getHp() * 99 / 100;
        if (value == 0) {
            value = 1;
        }
        break;
    case 0x23:
        normalAttackFlag_ = 1;
        value = actor->haveStatusInfo_.getHp() * 80 / 100 + 2;
        break;
    case 0x24:
        normalAttackFlag_ = 1;
        value = target->haveStatusInfo_.getHp() * 80 / 100 + 2;
        value = value * target->haveStatusInfo_.actionDefence_.getEffectValue(actionIndex) / 1000;
        break;
    case 0x25:
        value = target->haveStatusInfo_.getHp() - 1;
        break;
    case 0x26:
        normalAttackFlag_ = 1;
        if (!total) {
            if (target->haveBattleStatus_.zombi_) {
                value = value * 130 / 100;
            }
        } else {
            value = UseAction::getEffectValueToPlayerMin(actionIndex);
            if (target->haveBattleStatus_.zombi_) {
                value = value * 130 / 100;
            }
        }
        break;
    case 0x27:
        normalAttackFlag_ = 1;
        value = actor->haveStatusInfo_.getHpMax() * 50 / 100;
        break;
    case 0x28:
        normalAttackFlag_ = 1;
        value = actor->haveStatusInfo_.getHpMax();
        break;
    case 0x2c:
        normalAttackFlag_ = 1;
        if (!target->haveBattleStatus_.metal_) {
            value += 60;
        }
        break;
    case 0x2d:
        value = 0;
        if (actor->haveStatusInfo_.haveJob_.job_ == 0x10) {
            switch (actor->haveStatusInfo_.haveJob_.getJobLevel((DQ6_PLAYER_JOB)0)) {
            case 4:
                value = 30;
                break;
            case 5:
                value = 40;
                break;
            case 6:
                value = 50;
                break;
            case 7:
                value = 60;
                break;
            case 8:
                value = 80;
                break;
            }
        }
        if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0x67)) {
            value += 30;
        }
        break;
    case 0x2e:
        value = 0;
        if (actor->haveStatusInfo_.haveJob_.job_ == 0x10) {
            switch (actor->haveStatusInfo_.haveJob_.getJobLevel((DQ6_PLAYER_JOB)0)) {
            case 4:
                value = 30;
                break;
            case 5:
                value = 40;
                break;
            case 6:
                value = 50;
                break;
            case 7:
                value = 60;
                break;
            case 8:
                value = 80;
                break;
            }
        }
        if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0x67)) {
            value += 30;
        }
        break;
    }
    return value;
}

THUMB __declspec(noinline) void status::ActionEffectValue::setEffectValueWithDoubleAttack(UseActionParam* useActionParam)
{
    bool flag;
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    flag = false;
    if ((char)((ActionParam::getRecord(useActionParam->actionIndex_)->byte_4A & 0x10) >> 4)) {
        if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0x10)) {
            flag = true;
        }
        if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0x44)) {
            flag = true;
        }
        if (flag) {
            int effectValue = useActionParam->effectValue_ * 75 / 100;
            useActionParam->effectValueOrg_ = effectValue;
            useActionParam->effectValue_ = effectValue;
            useActionParam->setPlayerEffectValue(effectValue);
            useActionParam->setMonsterEffectValue(effectValue);
        }
    }
}
