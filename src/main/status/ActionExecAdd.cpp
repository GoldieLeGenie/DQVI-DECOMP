#include "main/status/ActionExecAdd.hpp"
#include "main/status/SlimeArenaData.hpp"
#include "main/status/ActionCheckTarget.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/status/UseActionFlag.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/ExtraAction.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/leveldata/ItemData.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "ov000/btl/BattleSelectTarget.hpp"
#include "ov018/btl/BattleMonsterDraw2.hpp"

// DQ VI: copies the current target before an added action (other unit)
// DQ VI: a battle state object (other unit); the int at 0xC stops the rings

namespace status {
namespace parupunte {
    int getActionIndex(CharacterStatus* actor, int flag);
}
}

using dq6::level::ActionParam;

inline ActionParam* ActionParam::getRecord(int index)
{
    return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::ItemData* dq6::level::ItemData::getRecord(int index)
{
    return (ItemData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

static const btl::BattleSelectTargetParam::CallTargetSelect CALL_TARGET_ADD = (btl::BattleSelectTargetParam::CallTargetSelect)2;

THUMB bool status::ActionExecAdd::isTargetAction(UseActionParam* useActionParam)
{
    ActionParam::getRecord(useActionParam->actionIndex_);
    useActionParam->setAddActionIndex(0);
    if (!useActionParam->unknown650_) {
        return false;
    }
    if (isAddActionType03(useActionParam) != false) {
        return true;
    }
    return false;
}

THUMB bool status::ActionExecAdd::isManeManeExecAction(UseActionParam* useActionParam)
{
    ActionParam::getRecord(useActionParam->actionIndex_);
    useActionParam->setAddActionIndex(0);
    if (!useActionParam->unknown650_) {
        return false;
    }
    if (isAddActionType16(useActionParam) != false) {
        return true;
    }
    return false;
}

THUMB bool status::ActionExecAdd::isAddAction(UseActionParam* useActionParam)
{
    ActionParam::getRecord(useActionParam->actionIndex_);
    useActionParam->setAddActionIndex(0);
    if (!useActionParam->unknown650_ && !useActionParam->actorCharacterStatus_->haveStatusInfo_.isMegazaruDanceExecute() &&
        useActionParam->actionIndex_ != 0x207) {
        return false;
    }
    if (useActionParam->actorCharacterStatus_->haveStatusInfo_.isActionDisable()) {
        return false;
    }
    if (useActionParam->actorCharacterStatus_->haveStatusInfo_.isActionDestroy()) {
        return false;
    }
    if (isAddActionType01(useActionParam)) {
        return true;
    }
    if (isAddActionType00(useActionParam)) {
        return true;
    }
    if (isAddActionType02(useActionParam)) {
        return true;
    }
    if (isAddActionType04(useActionParam)) {
        return true;
    }
    if (isAddActionType05(useActionParam)) {
        return true;
    }
    if (isAddActionType06(useActionParam)) {
        return true;
    }
    if (isAddActionType07(useActionParam)) {
        return true;
    }
    if (isAddActionType08(useActionParam)) {
        return true;
    }
    if (isAddActionType09(useActionParam)) {
        return true;
    }
    if (isAddActionType12(useActionParam)) {
        return true;
    }
    if (isAddActionType13(useActionParam)) {
        return true;
    }
    if (isAddActionType13a(useActionParam)) {
        return true;
    }
    if (isAddActionType14(useActionParam) != false) {
        return true;
    }
    return false;
}

THUMB bool status::ActionExecAdd::isDoubleAction(UseActionParam* useActionParam)
{
    ActionParam::getRecord(useActionParam->actionIndex_);
    useActionParam->setAddActionIndex(0);
    if (!useActionParam->unknown650_) {
        return false;
    }
    if (useActionParam->actorCharacterStatus_->haveStatusInfo_.isActionDisable()) {
        return false;
    }
    if (useActionParam->actorCharacterStatus_->haveStatusInfo_.isActionDestroy()) {
        return false;
    }
    if (isAddActionType04b(useActionParam)) {
        return true;
    }
    if (isAddActionType10a(useActionParam)) {
        return true;
    }
    if (isAddActionType17(useActionParam)) {
        return true;
    }
    if (isAddActionType10(useActionParam)) {
        return true;
    }
    if (isAddActionType02Omake(useActionParam)) {
        return true;
    }
    if (isAddActionType02Saseru(useActionParam) != false) {
        return true;
    }
    return false;
}

THUMB bool status::ActionExecAdd::isMultipleAction(UseActionParam* useActionParam)
{
    ActionParam::getRecord(useActionParam->actionIndex_);
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    useActionParam->setAddActionIndex(0);
    if (!useActionParam->unknown650_) {
        return false;
    }
    bool disable = actor->haveStatusInfo_.isActionDisable();
    actor->haveStatusInfo_.execStartOfActor();
    actor->haveStatusInfo_.setActionDisable(disable);
    if (isAddActionType04a(useActionParam) != false) {
        return true;
    }
    return false;
}

THUMB bool status::ActionExecAdd::isMonsterMultipleAction(UseActionParam* useActionParam)
{
    ActionParam::getRecord(useActionParam->actionIndex_);
    useActionParam->setAddActionIndex(0);
    useActionParam->actorCharacterStatus_->haveStatusInfo_.execStartOfActor();
    if (isAddActionType11(useActionParam) != false) {
        return true;
    }
    return false;
}

THUMB bool status::ActionExecAdd::isManeManeAction(UseActionParam* useActionParam)
{
    ActionParam::getRecord(useActionParam->actionIndex_);
    useActionParam->setAddActionIndex(0);
    if (!useActionParam->unknown650_) {
        return false;
    }
    useActionParam->actorCharacterStatus_->haveStatusInfo_.execStartOfActor();
    if (isAddActionType15(useActionParam) != false) {
        return true;
    }
    return false;
}

THUMB bool status::ActionExecAdd::isVenomAction(UseActionParam* useActionParam)
{
    useActionParam->setAddActionIndex(0);
    if (!useActionParam->unknown650_) {
        return false;
    }
    if (isAddActionType13(useActionParam)) {
        return true;
    }
    if (isAddActionType13a(useActionParam) != false) {
        return true;
    }
    return false;
}

// a counter attack
THUMB bool status::ActionExecAdd::isAddActionType00(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    ActionParam::getRecord(actionIndex);
    bool result = false;
    if (actionIndex == 0x83) {
        result = true;
    }
    if (useActionParam->targetResult_[0]) {
        result = false;
    } else {
        if (useActionParam->actorCharacterStatus_->haveStatusInfo_.isActionDefenceSuccess()) {
            result = false;
        }
        if (useActionParam->actorCharacterStatus_->haveStatusInfo_.isActorJouk()) {
            result = false;
        } else if (useActionParam->actorCharacterStatus_->haveStatusInfo_.isAstoronFailed()) {
            result = false;
        } else if (useActionParam->actorCharacterStatus_->haveStatusInfo_.isManusaFailed()) {
            result = false;
        }
    }
    if (result != false) {
        return true;
    }
    return false;
}

THUMB bool status::ActionExecAdd::isAddActionType01(UseActionParam* useActionParam)
{
    int defence = ActionParam::getRecord(useActionParam->actionIndex_)->addAction;
    bool result = false;
    if (defence == 0x1f8) {
        result = true;
    }
    if (defence == 0x1f9) {
        result = true;
    }
    if (defence == 0x1fa) {
        result = true;
    }
    if (defence == 0x1fb) {
        result = true;
    }
    if (!result) {
        return false;
    }
    if (!useActionParam->unknown658_) {
        return false;
    }
    if (!useActionParam->targetCharacterStatus_[0]->haveStatusInfo_.actionDefence_.getEffectValue(defence)) {
        return false;
    }
    if (!useActionParam->effectValue_) {
        return false;
    }
    if (!useActionParam->targetCharacterStatus_[0]->haveStatusInfo_.isDeathWithBoss()) {
        return true;
    }
    return false;
}

THUMB bool status::ActionExecAdd::isAddActionType02(UseActionParam* useActionParam)
{
    bool result = false;
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    int item = 0;
    int actionIndex = useActionParam->actionIndex_;
    if (!useActionParam->targetCharacterStatus_[0]) {
        return result;
    }
    if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0x11)) {
        item = 0x11;
        if ((char)((ActionParam::getRecord(actionIndex)->byte_4A & 0x40) >> 6)) {
            result = true;
        }
    } else if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0x45)) {
        item = 0x45;
        if ((char)((ActionParam::getRecord(actionIndex)->byte_4A & 0x40) >> 6)) {
            result = true;
        }
    }
    if (!result) {
        return false;
    }
    useActionParam->setAddActionIndex(dq6::level::ItemData::getRecord(item)->addAction);
    if (!useActionParam->effectValue_) {
        return false;
    }
    if (useActionParam->addActionIndex_ == 0x206) {
        ActionCheckTarget::saveTarget(useActionParam, 0);
        useActionParam->setTargetCharacterStatus(0, useActionParam->actorCharacterStatus_);
    }
    if (useActionParam->targetCharacterStatus_[0]->haveStatusInfo_.isDeathWithBoss()) {
        return false;
    }
    return true;
}

THUMB bool status::ActionExecAdd::isAddActionType02Saseru(UseActionParam* useActionParam)
{
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    bool result;
    int item;
    CharacterStatus* target;
    int actionIndex = actor->haveMonsterAction_.actionIndex_;
    target = useActionParam->targetCharacterStatus_[useActionParam->targetCount_ - 1];
    result = false;
    item = 0;
    if (!target) {
        return result;
    }
    if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0xa)) {
        item = 0xa;
        if (target->haveStatusInfo_.actionDefence_.zaki_ != 3 && (char)((ActionParam::getRecord(actionIndex)->byte_4A & 8) >> 3) &&
            DssRand::rand(6) == 0) {
            result = true;
        }
    } else if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0xe)) {
        item = 0xe;
        if (target->haveStatusInfo_.actionDefence_.medapani_ != 3 && (char)((ActionParam::getRecord(actionIndex)->byte_4A & 8) >> 3) &&
            DssRand::rand(4) == 0) {
            result = true;
        }
    } else if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0xf)) {
        item = 0xf;
        if ((char)((ActionParam::getRecord(actionIndex)->byte_4A & 8) >> 3) && target->haveStatusInfo_.actionDefence_.getEffectValue(0x18)) {
            result = true;
        }
    } else if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0x32)) {
        item = 0x32;
        if (target->haveStatusInfo_.actionDefence_.poison_ != 3 && (char)((ActionParam::getRecord(actionIndex)->byte_4A & 8) >> 3) &&
            DssRand::rand(6) == 0) {
            result = true;
        }
    } else if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0x33)) {
        item = 0x33;
        if (target->haveStatusInfo_.actionDefence_.spazz_ != 3 && (char)((ActionParam::getRecord(actionIndex)->byte_4A & 8) >> 3) &&
            DssRand::rand(6) == 0) {
            result = true;
        }
    }
    if (!result) {
        return false;
    }
    int addAction = dq6::level::ItemData::getRecord(item)->addAction;
    useActionParam->setAddActionIndex(addAction);
    useActionParam->actorCharacterStatus_->haveMonsterAction_.setActionIndex(addAction);
    if (!useActionParam->effectValue_) {
        return false;
    }
    if (useActionParam->targetCharacterStatus_[0]->haveStatusInfo_.isDeathWithBoss()) {
        return false;
    }
    useActionParam->targetCount_ = 1;
    useActionParam->setTargetCharacterStatus(0, target);
    return true;
}

THUMB bool status::ActionExecAdd::isAddActionType02Omake(UseActionParam* useActionParam)
{
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    bool equip;
    int actionIndex = actor->haveMonsterAction_.actionIndex_;
    bool result;
    int item;
    int addAction;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[0];
    result = false;
    item = 0;
    if (actor->haveStatusInfo_.isDeath()) {
        return false;
    }
    if (!target) {
        return false;
    }
    equip = false;
    if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0x40)) {
        item = 0x40;
        equip = true;
        if ((char)((ActionParam::getRecord(actionIndex)->byte_4A & 0x20) >> 5)) {
            result = equip;
        }
    } else if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0x41)) {
        item = 0x41;
        equip = true;
        if ((char)((ActionParam::getRecord(actionIndex)->byte_4A & 0x20) >> 5)) {
            result = equip;
        }
    } else if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0x42)) {
        item = 0x42;
        equip = true;
        if ((char)((ActionParam::getRecord(actionIndex)->byte_4A & 0x20) >> 5)) {
            result = equip;
        }
    } else if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0x13)) {
        item = 0x13;
        equip = true;
        if ((char)((ActionParam::getRecord(actionIndex)->byte_4A & 0x20) >> 5)) {
            result = equip;
        }
    } else if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0x17)) {
        item = 0x17;
        equip = true;
        if ((char)((ActionParam::getRecord(actionIndex)->byte_4A & 0x20) >> 5)) {
            result = equip;
        }
    } else if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0x47)) {
        item = 0x47;
        equip = true;
        if ((char)((ActionParam::getRecord(actionIndex)->byte_4A & 0x20) >> 5)) {
            result = equip;
        }
    } else if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0x2d)) {
        item = 0x2d;
        equip = true;
        if ((char)((ActionParam::getRecord(actionIndex)->byte_4A & 0x20) >> 5)) {
            result = equip;
        }
    } else if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0x2e)) {
        item = 0x2e;
        equip = true;
        if ((char)((ActionParam::getRecord(actionIndex)->byte_4A & 0x20) >> 5)) {
            result = equip;
        }
    }
    if (!result) {
        return false;
    }
    if (useActionParam->flag106_) {
        return false;
    }
    addAction = dq6::level::ItemData::getRecord(item)->addAction;
    useActionParam->setAddActionIndex(addAction);
    if (!useActionParam->effectValue_) {
        return false;
    }
    if (useActionParam->addActionIndex_ == 0x206) {
        useActionParam->setTargetCharacterStatus(0, useActionParam->actorCharacterStatus_);
    }
    if (equip) {
        if (PartyStatusUtility::isDemolition()) {
            return false;
        }
        if (g_Monster.isDemolition()) {
            return false;
        }
        if (useActionParam->targetCharacterStatus_[0]->haveStatusInfo_.isDeath()) {
            int saved = target->haveStatusInfo_.effectValue2Total_;
            actor->haveMonsterAction_.setActionIndex(addAction);
            useActionParam->setActionIndex(addAction);
            btl::BattleSelectTarget::setTarget(useActionParam, CALL_TARGET_ADD);
            useActionParam->targetCharacterStatus_[0]->haveStatusInfo_.effectValue2Total_ = saved;
        } else {
            if (useActionParam->targetCharacterStatus_[0]->haveStatusInfo_.isDeathLesslyDeath()) {
                return false;
            }
            if (actionIndex == 0x80 && useActionParam->targetCharacterStatus_[0]->characterType_ == PLAYER) {
                int saved = target->haveStatusInfo_.effectValue2Total_;
                actor->haveMonsterAction_.setActionIndex(addAction);
                useActionParam->setActionIndex(addAction);
                btl::BattleSelectTarget::setTarget(useActionParam, CALL_TARGET_ADD);
                useActionParam->targetCharacterStatus_[0]->haveStatusInfo_.effectValue2Total_ = saved;
            }
        }
    } else {
        if (useActionParam->targetCharacterStatus_[0]->haveStatusInfo_.isDeathWithBoss()) {
            return false;
        }
    }
    useActionParam->flag106_++;
    return true;
}

THUMB bool status::ActionExecAdd::isAddActionType03(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    ActionParam::getRecord(actionIndex);
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    bool result = false;
    int index = useActionParam->currentTarget_;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[index];
    if (!target) {
        return result;
    }
    if (actor == target) {
        return result;
    }
    if (!useActionParam->targetResult_[index]) {
        return result;
    }
    if (actor->haveStatusInfo_.isActionDisable()) {
        return result;
    }
    if (!(char)((ActionParam::getRecord(actionIndex)->byte_49 & 0x10) >> 4)) {
        return result;
    }
    if (target->haveStatusInfo_.haveEquipment_.isEquipment(0x77) && DssRand::rand(6) == 0) {
        result = true;
    }
    if (target && target->haveStatusInfo_.statusChange_.isEnable((ActionParam::ACTIONTYPE)0x29)) {
        result = true;
    }
    if (!result) {
        return false;
    }
    if (useActionParam->targetCharacterStatus_[0]->haveStatusInfo_.isDeathWithBoss()) {
        return false;
    }
    useActionParam->unknown0F8_ = useActionParam->actionIndex_;
    useActionParam->setAddActionIndex(0x20d);
    useActionParam->unknown098_ = useActionParam->actorCharacterStatus_;
    ActionCheckTarget::saveTarget(useActionParam, -1);
    useActionParam->unknown10B_ = useActionParam->currentTarget_;
    useActionParam->actorCharacterStatus_ = target;
    useActionParam->setTargetCharacterStatus(0, target);
    target->haveStatusInfo_.setAnimationDamage(false);
    return true;
}

THUMB bool status::ActionExecAdd::isAddActionType04(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    ActionParam::getRecord(actionIndex);
    bool result = false;
    if (PartyStatusUtility::isDemolition()) {
        return result;
    }
    if (g_Monster.isDemolition()) {
        return result;
    }
    if ((char)((ActionParam::getRecord(actionIndex)->byte_4A & 0x10) >> 4) &&
        status::isDoubleAction(useActionParam->actorCharacterStatus_, actionIndex) && !useActionParam->flag104_) {
        result = true;
    }
    if (!result) {
        return false;
    }
    if (useActionParam->targetCharacterStatus_[0]->haveStatusInfo_.isDeathWithBoss()) {
        return false;
    }
    useActionParam->setAddActionIndex(actionIndex);
    useActionParam->actorCharacterStatus_->haveStatusInfo_.setMultiAttack(true);
    useActionParam->actorCharacterStatus_->haveStatusInfo_.setNoExecMessage(true);
    useActionParam->actorCharacterStatus_->haveStatusInfo_.setActionAnimationDisable(true);
    return true;
}

// the Yamabiko hat: the spell is cast again
THUMB bool status::ActionExecAdd::isAddActionType04a(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    ActionParam::getRecord(actionIndex);
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    bool result = false;
    if (!useActionParam->unknown654_) {
        return result;
    }
    if (actor->haveStatusInfo_.isActionDisable()) {
        return result;
    }
    if (ActionParam::getRecord(actionIndex)->type != 1) {
        return result;
    }
    if (actionIndex == 0x3d) {
        return result;
    }
    if (actionIndex == 0x17) {
        return result;
    }
    if (actionIndex == 0x3a) {
        return result;
    }
    if (actionIndex == 0x2b) {
        return result;
    }
    if (actionIndex == 0x2a) {
        return result;
    }
    if (actionIndex == 0x29) {
        return result;
    }
    if (actionIndex == 0x12) {
        return result;
    }
    if (actionIndex == 0x20d) {
        return result;
    }
    if (useActionParam->actorCharacterStatus_->haveStatusInfo_.isDeath()) {
        return result;
    }
    if (PartyStatusUtility::isDemolition()) {
        return result;
    }
    if (g_Monster.isDemolition()) {
        return result;
    }
    if (actor->haveStatusInfo_.statusChange_.isEnable((ActionParam::ACTIONTYPE)0x22)) {
        return result;
    }
    if (actor->haveStatusInfo_.statusChange_.isEnable((ActionParam::ACTIONTYPE)0x2b)) {
        return result;
    }
    if (actor->haveStatusInfo_.isMagicDisable()) {
        return result;
    }
    if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0xb4) && (int)useActionParam->flag107_ < 1) {
        result = true;
        useActionParam->setAddActionIndex(actionIndex);
        useActionParam->actorCharacterStatus_->haveStatusInfo_.setYamabikoHat(result);
    }
    if (!result) {
        return false;
    }
    if ((ActionParam::getRecord(actionIndex)->byte_4E & 0x38) >> 3 != 2 && (ActionParam::getRecord(actionIndex)->byte_4E & 0x38) >> 3 != 1) {
        bool dead = false;
        int count = useActionParam->targetCount_;
        for (int i = 0; i < count; i++) {
            if (useActionParam->targetCharacterStatus_[i]->haveStatusInfo_.isDeath()) {
                dead = true;
                break;
            }
        }
        if (dead) {
            btl::BattleSelectTarget::setTarget(useActionParam, CALL_TARGET_ADD);
        }
    }
    return true;
}

THUMB bool status::ActionExecAdd::isAddActionType04b(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actorCharacterStatus_->haveMonsterAction_.actionIndex_;
    ActionParam::getRecord(actionIndex);
    bool result = false;
    if (PartyStatusUtility::isDemolition()) {
        return result;
    }
    if (g_Monster.isDemolition()) {
        return result;
    }
    if (actionIndex == 0x86) {
        if ((int)useActionParam->flag105_ < 1) {
            result = true;
        } else {
            useActionParam->actorCharacterStatus_->haveStatusInfo_.setNoExecMessage(result);
        }
    }
    if (!result) {
        return false;
    }
    if (useActionParam->targetCharacterStatus_[0]->haveStatusInfo_.isDeathWithBoss()) {
        return false;
    }
    useActionParam->setAddActionIndex(actionIndex);
    useActionParam->actorCharacterStatus_->haveStatusInfo_.setNoExecMessage(true);
    useActionParam->actorCharacterStatus_->haveStatusInfo_.setActionAnimationDisable(true);
    useActionParam->actorCharacterStatus_->haveStatusInfo_.setMultiAttack(true);
    return true;
}

THUMB bool status::ActionExecAdd::isAddActionType05(UseActionParam* useActionParam)
{
    bool result;
    int actionIndex = useActionParam->actionIndex_;
    ActionParam::getRecord(actionIndex);
    result = false;
    if (!useActionParam->unknown654_ && !useActionParam->actorCharacterStatus_->haveStatusInfo_.isMegazaruDanceExecute()) {
        return result;
    }
    if (actionIndex == 0x17) {
        result = true;
    }
    if (actionIndex == 0x3a) {
        result = true;
    }
    if (actionIndex == 0x58) {
        result = true;
    }
    if (actionIndex == 0xe6) {
        result = true;
    }
    if (actionIndex == 0x1f1) {
        result = true;
    }
    if (actionIndex == 0x1f0) {
        result = true;
    }
    if (!result) {
        return false;
    }
    useActionParam->setTargetCharacterStatus(0, useActionParam->actorCharacterStatus_);
    useActionParam->targetCount_ = 1;
    return true;
}

THUMB bool status::ActionExecAdd::isAddActionType06(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    ActionParam::getRecord(actionIndex);
    bool result = false;
    if (!useActionParam->unknown658_) {
        return result;
    }
    if (actionIndex == 0x2a) {
        result = true;
    }
    if (actionIndex == 0x9a) {
        result = true;
    }
    if (!result) {
        return false;
    }
    btl::BattleSelectTarget::setActorAction(useActionParam, CALL_TARGET_ADD);
    btl::BattleSelectTarget::setTarget(useActionParam, CALL_TARGET_ADD);
    useActionParam->setAddActionIndex(useActionParam->actionIndex_);
    return true;
}

// Parupunte
THUMB bool status::ActionExecAdd::isAddActionType07(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    ActionParam::getRecord(actionIndex);
    bool result = false;
    if (!useActionParam->unknown658_) {
        return result;
    }
    if (actionIndex == 0x3d) {
        result = true;
    }
    if (!result) {
        return false;
    }
    if (useActionParam->unknown658_) {
        CharacterStatus* actor = useActionParam->actorCharacterStatus_;
        useActionParam->setActionIndex(parupunte::getActionIndex(actor, UseActionFlag::eventBattle_));
        actor->selectedTarget_ = -1;
        btl::BattleSelectTarget::setTarget(useActionParam, CALL_TARGET_ADD);
        useActionParam->setAddActionIndex(useActionParam->actionIndex_);
    }
    return true;
}

THUMB bool status::ActionExecAdd::isAddActionType08(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    ActionParam::getRecord(actionIndex);
    bool result = false;
    if (!useActionParam->unknown658_) {
        return result;
    }
    if (actionIndex == 0xa4) {
        result = true;
    }
    if (!result) {
        return false;
    }
    useActionParam->setAddActionIndex(useActionParam->actionIndex_);
    int action = useActionParam->actorCharacterStatus_->haveStatusInfo_.asobiActionIndex_;
    useActionParam->setActionIndex(action);
    btl::BattleSelectTarget::setTarget(useActionParam, CALL_TARGET_ADD);
    useActionParam->setAddActionIndex(useActionParam->actionIndex_);
    if (action == 0x1b9) {
        useActionParam->setTargetForBakuretsuken();
    }
    return true;
}

THUMB bool status::ActionExecAdd::isAddActionType09(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    ActionParam::getRecord(actionIndex);
    bool result = false;
    if (actionIndex == 0x81) {
        result = true;
    }
    if (!result) {
        return false;
    }
    useActionParam->setTargetCharacterStatus(0, useActionParam->actorCharacterStatus_);
    return true;
}

THUMB bool status::ActionExecAdd::isAddActionType10(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actorCharacterStatus_->haveMonsterAction_.actionIndex_;
    ActionParam::getRecord(actionIndex);
    CharacterStatus* target = useActionParam->targetCharacterStatus_[0];
    bool result = false;
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    if (target && actor == target) {
        return result;
    }
    if ((char)((ActionParam::getRecord(actionIndex)->byte_48 & 2) >> 1)) {
        bool hit = false;
        if (DssRand::rand(2) == 0) {
            hit = true;
        }
        if (hit && target->haveStatusInfo_.effectValue2Total_ * 25 / 100 &&
            useActionParam->targetCharacterStatus_[0]->haveStatusInfo_.haveEquipment_.isEquipment(0x61)) {
            result = true;
            useActionParam->setAddActionIndex(dq6::level::ItemData::getRecord(0x61)->addAction);
        }
    }
    if (!result) {
        return false;
    }
    useActionParam->setTargetCharacterStatus(0, useActionParam->actorCharacterStatus_);
    useActionParam->unknown098_ = useActionParam->actorCharacterStatus_;
    useActionParam->actorCharacterStatus_ = target;
    useActionParam->targetCount_ = 1;
    return true;
}

THUMB bool status::ActionExecAdd::isAddActionType10a(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actorCharacterStatus_->haveMonsterAction_.actionIndex_;
    ActionParam::getRecord(actionIndex);
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    bool result = false;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[0];
    if (actionIndex == 0x8a && useActionParam->flag105_ == 0) {
        result = true;
    }
    if (actor->haveStatusInfo_.isDeath()) {
        return false;
    }
    if (!result) {
        return false;
    }
    if (!(target->haveStatusInfo_.effectValue2Total_ * 25 / 100)) {
        return false;
    }
    useActionParam->setActionIndex(actionIndex);
    useActionParam->unknown098_ = useActionParam->actorCharacterStatus_;
    useActionParam->actorCharacterStatus_ = target;
    ActionCheckTarget::saveTarget(useActionParam, 0);
    useActionParam->setTargetCharacterStatus(0, actor);
    return true;
}

THUMB bool status::ActionExecAdd::isAddActionType11(UseActionParam* useActionParam)
{
    ActionParam::getRecord(useActionParam->actionIndex_);
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    bool result = false;
    if (actor->haveStatusInfo_.isDeath()) {
        return result;
    }
    if (isExecCallFriend()) {
        return result;
    }
    if (actor->haveStatusInfo_.isActionMultiple()) {
        result = true;
    }
    actor->haveStatusInfo_.setActionMultiple(false);
    if (!result) {
        return false;
    }
    if (PartyStatusUtility::isDemolition()) {
        return false;
    }
    if (g_Monster.isDemolition()) {
        return false;
    }
    actor->haveBattleStatus_.setMultiAction();
    actor->haveBattleStatus_.multiExecCount_++;
    btl::BattleSelectTarget::setActorAction(useActionParam, btl::BattleSelectTargetParam::StartRound);
    btl::BattleSelectTarget::setTarget(useActionParam, CALL_TARGET_ADD);
    useActionParam->setAddActionIndex(useActionParam->actionIndex_);
    useActionParam->actorCharacterStatus_->haveStatusInfo_.clearUseActionEffectValue();
    int count = useActionParam->targetCount_;
    for (int i = 0; i < count; i++) {
        useActionParam->targetCharacterStatus_[i]->haveStatusInfo_.clearUseActionEffectValue();
    }
    return true;
}

THUMB bool status::ActionExecAdd::isAddActionType12(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    ActionParam::getRecord(actionIndex);
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    bool result = false;
    if (!useActionParam->unknown658_) {
        return result;
    }
    if (actionIndex == 0xf7) {
        result = true;
    }
    if (actionIndex == 0xf8) {
        result = true;
    }
    if (actionIndex == 0xf9) {
        result = true;
    }
    if (actionIndex == 0xfa) {
        result = true;
    }
    if (actionIndex == 0xfb) {
        result = true;
    }
    if (actionIndex == 0xfc) {
        result = true;
    }
    if (actionIndex == 0xfd) {
        result = true;
    }
    if (actionIndex == 0xfe) {
        result = true;
    }
    if (actionIndex == 0xff) {
        result = true;
    }
    if (actionIndex == 0x100) {
        result = true;
    }
    if (!result) {
        return false;
    }
    HaveMonsterAction::clearGroupControl();
    setExecCallFriend(1);
    setCallMonsterCount(1);
    setCallMonsterStatus(0, actor);
    actor->haveStatusInfo_.setCharacterChange(true);
    return true;
}

// the Megante and Megazaru rings
THUMB bool status::ActionExecAdd::isAddActionType13(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    ActionParam::getRecord(actionIndex);
    bool result = false;
    CharacterStatus* player = 0;
    if (g_Monster.isDemolition()) {
        return result;
    }
    if (g_SlimeArenaData.arenaBattle_) {
        return result;
    }
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        player = &g_Party.getPlayerStatus(i);
        if (player->haveStatusInfo_.isDeathForRing() && player->haveStatusInfo_.isDeath()) {
            if (player->haveStatusInfo_.haveEquipment_.isEquipment(0xc0)) {
                result = true;
                player->haveStatusInfo_.setMeganteRing(result);
                actionIndex = 0x1f0;
                if (!PartyStatusUtility::isMoveMeganteRing(player)) {
                    result = false;
                }
                break;
            }
            if (player->haveStatusInfo_.haveEquipment_.isEquipment(0xc1)) {
                result = true;
                player->haveStatusInfo_.setMegazaruRing(result);
                actionIndex = 0x1f1;
                if (!PartyStatusUtility::isMoveMegazaruRing(player)) {
                    result = false;
                }
                break;
            }
        }
    }
    if (result) {
        useActionParam->actorCharacterStatus_ = player;
        useActionParam->setActionIndex(actionIndex);
        btl::BattleSelectTarget::setTarget(useActionParam, CALL_TARGET_ADD);
        useActionParam->setAddActionIndex(actionIndex);
        return true;
    }
    return false;
}

THUMB bool status::ActionExecAdd::isAddActionType13a(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    ActionParam::getRecord(actionIndex);
    CharacterStatus* player = 0;
    bool result = false;
    if (g_Monster.isDemolition()) {
        return false;
    }
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        player = &g_Party.getPlayerStatus(i);
        if (player->haveStatusInfo_.isDeathForRing() && player->haveStatusInfo_.isDeath()) {
            if (player->haveStatusInfo_.isMeganteRing()) {
                player->haveStatusInfo_.setDeathForRing(false);
                player->haveStatusInfo_.setMeganteRing(false);
                result = true;
                break;
            }
            if (player->haveStatusInfo_.isMegazaruRing()) {
                player->haveStatusInfo_.setDeathForRing(false);
                player->haveStatusInfo_.setMegazaruRing(false);
                result = true;
                break;
            }
        }
    }
    if (result) {
        useActionParam->actorCharacterStatus_ = player;
        player->haveMonsterAction_.setActionIndex(actionIndex);
        useActionParam->setTargetCharacterStatus(0, player);
        return true;
    }
    return false;
}

// a monster calls a friend
THUMB bool status::ActionExecAdd::isAddActionType14(UseActionParam* useActionParam)
{
    if (!useActionParam->unknown658_) {
        return false;
    }
    if (useActionParam->actionIndex_ != 0xe9) {
        return false;
    }
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    int group = actor->characterGroup_;
    if (!btl::BattleMonsterDraw2::getSingleton().isCallFriend(actor->characterIndex_)) {
        return false;
    }
    if (g_Monster.getCount() == 12) {
        return false;
    }
    if (g_Monster.getMonsterCountInGroup(group) == 8) {
        return false;
    }
    useActionParam->setAddActionIndex(useActionParam->actionIndex_);
    return true;
}

// Mane Mane: the copying monster acts
THUMB bool status::ActionExecAdd::isAddActionType15(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    if (PartyStatusUtility::isDemolition()) {
        return false;
    }
    if (g_Monster.isDemolition()) {
        return false;
    }
    if (actionIndex == 0x1f7) {
        return false;
    }
    if (actor->haveStatusInfo_.isManemaneExec()) {
        return false;
    }
    if (actor->haveStatusInfo_.isActionMultiple()) {
        return false;
    }
    if (actionIndex == 0x1c6 && !useActionParam->targetResult_[useActionParam->targetCount_ - 1]) {
        return false;
    }
    CharacterStatus* monster = (CharacterStatus*)actor->maneManePartner_;
    if (monster) {
        if (monster->haveStatusInfo_.isDeath()) {
            return false;
        }
        monster->maneManePartner_ = (int)actor;
        setExecCallFriend(1);
        setCallMonsterCount(1);
        setCallMonsterStatus(0, monster);
        monster->haveMonsterAction_.setActionIndex(0x1f7);
        return true;
    }
    return false;
}

// Mane Mane: the copied action
THUMB bool status::ActionExecAdd::isAddActionType16(UseActionParam* useActionParam)
{
    if (!useActionParam->unknown658_) {
        if (useActionParam->actorCharacterStatus_) {
            if (!useActionParam->actorCharacterStatus_->haveStatusInfo_.isActorJouk()) {
                return false;
            }
        } else {
            return false;
        }
    }
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    if (useActionParam->actionIndex_ != 0x1f7) {
        return false;
    }
    if (!actor->haveStatusInfo_.getManeManeActionIndex()) {
        return false;
    }
    useActionParam->unknown09C_ = 1;
    CharacterStatus* target = (CharacterStatus*)actor->maneManePartner_;
    actor->maneManePartner_ = 0;
    int actionIndex = actor->haveStatusInfo_.getManeManeActionIndex();
    actor->haveStatusInfo_.maneManeActionIndex_ = 0;
    useActionParam->setActionIndex(actionIndex);
    useActionParam->setAddActionIndex(useActionParam->actionIndex_);
    UseActionFlag::maneManeGroup_ = actor->selectedGroup_;
    if ((ActionParam::getRecord(actionIndex)->byte_4F & 7) == 1) {
        btl::BattleSelectTarget::setTarget(useActionParam, CALL_TARGET_ADD);
        if (useActionParam->targetCount_ == 1 && !target->haveStatusInfo_.isDeathWithBoss()) {
            useActionParam->setTargetCharacterStatus(0, target);
        }
    } else {
        btl::BattleSelectTarget::setTarget(useActionParam, CALL_TARGET_ADD);
    }
    useActionParam->setTargetForSpecialAll();
    useActionParam->setTargetForBakuretsuken();
    actor->haveStatusInfo_.setManemaneExec(true);
    useActionParam->actorCharacterStatus_->haveStatusInfo_.clearUseActionEffectValue();
    int count = useActionParam->targetCount_;
    for (int i = 0; i < count; i++) {
        useActionParam->targetCharacterStatus_[i]->haveStatusInfo_.clearUseActionEffectValue();
    }
    return true;
}

THUMB bool status::ActionExecAdd::isAddActionType17(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actorCharacterStatus_->haveMonsterAction_.actionIndex_;
    ActionParam::getRecord(actionIndex);
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    bool result = false;
    if (actor->haveStatusInfo_.isActionDisable()) {
        return result;
    }
    if (actionIndex == 0x84) {
        result = true;
        if ((int)useActionParam->flag105_ >= 3) {
            result = false;
        }
    }
    if (actionIndex == 0x1b9) {
        result = true;
        if ((int)useActionParam->flag105_ >= 3) {
            result = false;
        }
    }
    if (actionIndex == 0xdd) {
        result = true;
        if ((int)useActionParam->flag105_ >= 2) {
            result = false;
        }
    }
    if (actionIndex == 0x104) {
        result = true;
        if ((int)useActionParam->flag105_ >= 1) {
            result = false;
        }
    }
    if (actionIndex == 0x98) {
        result = true;
        if ((int)useActionParam->flag105_ >= 3) {
            result = false;
        }
    }
    if (!result) {
        return false;
    }
    if (PartyStatusUtility::isDemolition()) {
        return false;
    }
    if (g_Monster.isDemolition()) {
        return false;
    }
    if (actor->characterType_ == MONSTER && PartyStatusUtility::getAliveCountOutsideCarriage() == 0) {
        return false;
    }
    useActionParam->setActionIndex(actionIndex);
    useActionParam->setAddActionIndex(actionIndex);
    useActionParam->actorCharacterStatus_->haveStatusInfo_.setNoExecMessage2(true);
    useActionParam->actorCharacterStatus_->haveStatusInfo_.setActionAnimationDisable(true);
    btl::BattleSelectTarget::setTarget(useActionParam, CALL_TARGET_ADD);
    useActionParam->setTargetForBakuretsuken();
    if (useActionParam->targetCharacterStatus_[0] && useActionParam->targetCharacterStatus_[0]->haveStatusInfo_.isDeathWithBoss()) {
        return false;
    }
    return true;
}
