#include "main/status/ActionCheckActor.hpp"
#include "main/status/ActionMessage.hpp"
#include "main/status/ActionMessageSplit.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/ExtraAction.hpp"
#include "main/status/HaveAction.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PartyStatusJobUtility.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/dss/RandomGenerator.hpp"

// DQ VI: monster action function not named yet (HaveMonsterAction area)

using dq6::level::ActionParam;

inline status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo()
{
    return haveStatusInfo_;
}

inline status::StatusChange& status::HaveStatusInfo::getStatusChange()
{
    return statusChange_;
}

inline ActionParam* ActionParam::getRecord(int index)
{
    return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

THUMB bool status::ActionCheckActor::checkStatusRelease(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    if (HaveAction::isTownMode()) {
        return false;
    }
    if (isRoundAfterAction(actionIndex)) {
        return false;
    }
    if (actionIndex == 0x20b) {
        return false;
    }
    if (actionIndex == 0x215) {
        return false;
    }
    if (actionIndex == 0x1f0) {
        return false;
    }
    if (actionIndex == 0x1f1) {
        return false;
    }
    if (actionIndex == 0x1f3) {
        return false;
    }
    if (useActionParam->actorCharacterStatus_->haveStatusInfo_.isStatusChangeRelease()) {
        useActionParam->actorCharacterStatus_->haveStatusInfo_.setActionDisable(true);
        return true;
    }
    return false;
}

THUMB void status::ActionCheckActor::checkConfusion(UseActionParam* useActionParam)
{
    if (!useActionParam->actorCharacterStatus_) {
        return;
    }
    int actionIndex = useActionParam->actionIndex_;
    if (isRoundAfterAction(actionIndex)) {
        return;
    }
    if (actionIndex == 0x20d || actionIndex == 0x20b || actionIndex == 0x215) {
        return;
    }
    if (useActionParam->actorCharacterStatus_->haveStatusInfo_.isYamabikoHat()) {
        return;
    }
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    StatusChange& statusChange = actor->getHaveStatusInfo().getStatusChange();
    if (statusChange.isEnable(ActionParam::ACTIONTYPE_KONRAN) ||
        statusChange.isRelease(ActionParam::ACTIONTYPE_KONRAN)) {
        int message = useActionParam->message_[0].beforeMessage_[0];
        if (message) {
            useActionParam->message_[0].beforeMessage_[0] = 0xc3cee;
            useActionParam->message_[0].beforeMessage_[1] = message;
            return;
        }
        useActionParam->message_[0].beforeMessage_[0] = 0xc3cee;
    }
}

THUMB void status::ActionCheckActor::checkActorChangeAction(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    if (actionIndex == 0xcd && DssRand::rand(4) != 0) {
        actionIndex = 0x211;
        useActionParam->setActionIndex(actionIndex);
    }
    if (actionIndex == 0xcd) {
        actor->haveStatusInfo_.setTsukon1(true);
    }
    if (actionIndex == 0xce) {
        actor->haveStatusInfo_.setTsukon2(true);
    }
    if (actor->haveStatusInfo_.isTsukon1() || actor->haveStatusInfo_.isTsukon2()) {
        if (actor->characterType_ == PLAYER) {
            useActionParam->message_[0].getExecMessage(0);
            useActionParam->message_[0].spclMessage_[0] = 0xc3974;
            useActionParam->actorCharacterStatus_->haveStatusInfo_.setSoundTsukon(true);
            return;
        }
        useActionParam->message_[0].spclMessage_[1] = 0xc3977;
        useActionParam->actorCharacterStatus_->haveStatusInfo_.setSoundTsukon(true);
    }
}

THUMB void status::ActionCheckActor::checkActorSutemi(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    if (actor && actionIndex == 0x82) {
        actor->getHaveStatusInfo().getStatusChange().setup(ActionParam::ACTIONTYPE_DEFENCE, 0x82, true);
    }
}

THUMB void status::ActionCheckActor::checkActorKaishin(UseActionParam* useActionParam)
{
    bool kaishin;
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    int actionIndex = useActionParam->actionIndex_;
    if (!actor || isMultiTargetEquipment(actor, actionIndex) || actor->haveStatusInfo_.isImmediateDeathItem() ||
        actor->haveStatusInfo_.haveEquipment_.isEquipment(0x3b)) {
        return;
    }
    if (actor->getHaveStatusInfo().getStatusChange().isEnable((ActionParam::ACTIONTYPE)0x19) && !actor->haveStatusInfo_.haveEquipment_.isEquipment(0x38)) {
        return;
    }
    if (UseAction::isKaishin(actionIndex)) {
        if (actor->characterType_ == PLAYER) {
            if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0x38) && (char)((ActionParam::getRecord(actionIndex)->byte_49 & 0x80) >> 7)) {
                if (DssRand::rand(8) < 3) {
                    actor->haveStatusInfo_.setKaishin(true);
                    actor->haveStatusInfo_.setMiss(false);
                } else {
                    actor->haveStatusInfo_.setMiss(true);
                    actor->haveStatusInfo_.setKaishin(false);
                }
                if (actor->getHaveStatusInfo().getStatusChange().isEnable(ActionParam::ACTIONTYPE_TAMEKEI) &&
                    actor->getHaveStatusInfo().getStatusChange().getActionIndex(ActionParam::ACTIONTYPE_TAMEKEI) == 0x4a) {
                    actor->haveStatusInfo_.setKaishin(true);
                    actor->haveStatusInfo_.setMiss(false);
                }
            } else {
                kaishin = false;
                if (DssRand::rand(0x40) == 0) {
                    kaishin = true;
                }
                if (actor->characterType_ == PLAYER && PartyStatusJobUtility::isJobKaishin((PlayerStatus*)actor)) {
                    kaishin = true;
                }
                if (actionIndex == 0x1c8) {
                    kaishin = true;
                }
                if (kaishin) {
                    actor->haveStatusInfo_.setKaishin(true);
                }
            }
        }
        if (actor->haveStatusInfo_.isAllKaishin()) {
            actor->haveStatusInfo_.setKaishin(true);
            if (actor->haveStatusInfo_.isMiss()) {
                actor->haveStatusInfo_.setMiss(false);
            }
        }
    }
    if (actor->haveStatusInfo_.isKaishin()) {
        if (actor->characterType_ == PLAYER) {
            useActionParam->message_[useActionParam->currentTarget_].spclMessage_[0] = 0xc3974;
            useActionParam->actorCharacterStatus_->haveStatusInfo_.setSoundKaishin(true);
            return;
        }
        useActionParam->message_[0].spclMessage_[0] = 0xc3977;
        useActionParam->actorCharacterStatus_->haveStatusInfo_.setSoundTsukon(true);
    }
}

THUMB bool status::ActionCheckActor::checkActorImmediateItem(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    actor->haveStatusInfo_.setImmediateDeathItem(false);
    if (!target) {
        return false;
    }
    if (useActionParam->flag106_ || useActionParam->flag104_ || useActionParam->flag105_) {
        return false;
    }
    if (target->haveStatusInfo_.actionDefence_.zaki_ == 3) {
        return false;
    }
    if (UseAction::isForceE(actionIndex)) {
        if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0x3b)) {
            bool hit = false;
            if (DssRand::rand(6) == 0) {
                hit = true;
            }
            if (hit) {
                int value = ActionParam::getRecord(actionIndex)->effectFriend;
                ActionParam::getRecord(0x207)->effectFriend = value;
                useActionParam->setActionIndex(0x207);
                actor->haveStatusInfo_.setImmediateDeathItem(true);
                return true;
            }
        }
        if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0x3d)) {
            bool hit = false;
            if (DssRand::rand(6) == 0) {
                hit = true;
            }
            if (hit) {
                int value = ActionParam::getRecord(actionIndex)->effectFriend;
                ActionParam::getRecord(0x207)->effectFriend = value;
                useActionParam->setActionIndex(0x207);
                actor->haveStatusInfo_.setImmediateDeathItem(true);
                return true;
            }
        }
        if (actor->haveStatusInfo_.haveEquipment_.isEquipment(0x4f)) {
            bool hit = false;
            if (DssRand::rand(6) == 0) {
                hit = true;
            }
            if (hit) {
                int value = ActionParam::getRecord(actionIndex)->effectFriend;
                ActionParam::getRecord(0x207)->effectFriend = value;
                useActionParam->setActionIndex(0x207);
                actor->haveStatusInfo_.setImmediateDeathItem(true);
                return true;
            }
        }
    }
    return false;
}

THUMB void status::ActionCheckActor::checkSpecialMessage(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    if (useActionParam->actorCharacterStatus_) {
        if (actionIndex == 0x1c8) {
            useActionParam->message_[0].beforeMessage_[1] = 0xc3dcc;
        }
        if (actionIndex == 0x1b7) {
            useActionParam->message_[0].beforeMessage_[1] = 0xc3d70;
        }
    }
}

THUMB bool status::ActionCheckActor::isActionEnable(UseActionParam* useActionParam)
{
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    if (!actor) {
        return true;
    }
    int actionIndex = useActionParam->actionIndex_;
    if (isCarriageInside(useActionParam)) {
        return false;
    }
    if (isShoved(useActionParam)) {
        return false;
    }
    if (isRoundAfterAction(actionIndex)) {
        return true;
    }
    if (actionIndex == 0x20d) {
        return true;
    }
    if (actionIndex == 0x20b) {
        return true;
    }
    if (actionIndex == 0x215) {
        return true;
    }
    if (isAstoron(useActionParam)) {
        return false;
    }
    if (isSpazz(useActionParam)) {
        return false;
    }
    if (isSleep(useActionParam)) {
        return false;
    }
    if (isPath1(useActionParam)) {
        return false;
    }
    if (isCloseDoor(useActionParam)) {
        return false;
    }
    if (HaveAction::isBattleMode() && !useActionParam->flag105_ && !useActionParam->flag106_ && !useActionParam->flag104_) {
        actor->haveMonsterAction_.setLoopCount(false);
    }
    if (!isUseMp(useActionParam)) {
        return false;
    }
    if (isMahoton(useActionParam)) {
        return false;
    }
    if (isFizzleZone(useActionParam)) {
        return false;
    }
    if (!isMinadein(useActionParam)) {
        return false;
    }
    if (!isDanceCancel(useActionParam)) {
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckActor::isAstoron(UseActionParam* useActionParam)
{
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    if (!actor) {
        return false;
    }
    StatusChange& statusChange = actor->getHaveStatusInfo().getStatusChange();
    if (actor->characterType_ == PLAYER && statusChange.isEnable(ActionParam::ACTIONTYPE_ASTORON)) {
        useActionParam->unknown658_ = 0;
        ActionMessageSetup::setExecMessage(useActionParam->message_[0], statusChange.getExecMessage(ActionParam::ACTIONTYPE_ASTORON), 0, 0, 0);
        ActionMessageSetup::setResultMessage(useActionParam->message_[0], 0, 0);
        actor->haveStatusInfo_.setActionDisable(true);
        return true;
    }
    if (useActionParam->actorCharacterStatus_->characterType_ == MONSTER && statusChange.isEnable(ActionParam::ACTIONTYPE_ASTORON2)) {
        useActionParam->unknown658_ = 0;
        ActionMessageSetup::setExecMessage(useActionParam->message_[0], statusChange.getExecMessage(ActionParam::ACTIONTYPE_ASTORON2), 0, 0, 0);
        ActionMessageSetup::setResultMessage(useActionParam->message_[0], 0, 0);
        actor->haveStatusInfo_.setActionDisable(true);
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckActor::isSpazz(UseActionParam* useActionParam)
{
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    StatusChange& statusChange = actor->getHaveStatusInfo().getStatusChange();
    if (statusChange.isEnable(ActionParam::ACTIONTYPE_MAHI)) {
        useActionParam->unknown658_ = 0;
        ActionMessageSetup::setExecMessage(useActionParam->message_[0], statusChange.getExecMessage(ActionParam::ACTIONTYPE_MAHI), 0, 0, 0);
        ActionMessageSetup::setResultMessage(useActionParam->message_[0], 0, 0);
        actor->haveStatusInfo_.setActionDisable(true);
        return true;
    }
    if (statusChange.isRelease(ActionParam::ACTIONTYPE_MAHI)) {
        useActionParam->unknown658_ = 0;
        ActionMessageSetup::setExecMessage(useActionParam->message_[0], statusChange.getReleaseMessage(), 0, 0, 0);
        ActionMessageSetup::setResultMessage(useActionParam->message_[0], 0, 0);
        useActionParam->actorCharacterStatus_->haveStatusInfo_.setStatusChangeRelease(true);
        actor->haveStatusInfo_.setActionDisable(true);
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckActor::isSleep(UseActionParam* useActionParam)
{
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    StatusChange& statusChange = actor->getHaveStatusInfo().getStatusChange();
    if (statusChange.isEnable(ActionParam::ACTIONTYPE_NEMURI)) {
        useActionParam->unknown658_ = 0;
        ActionMessageSetup::setExecMessage(useActionParam->message_[0], statusChange.getExecMessage(ActionParam::ACTIONTYPE_NEMURI), 0, 0, 0);
        ActionMessageSetup::setResultMessage(useActionParam->message_[0], 0, 0);
        actor->haveStatusInfo_.setActionDisable(true);
        return true;
    }
    if (statusChange.isRelease(ActionParam::ACTIONTYPE_NEMURI)) {
        useActionParam->unknown658_ = 0;
        ActionMessageSetup::setExecMessage(useActionParam->message_[0], statusChange.getReleaseMessage(), 0, 0, 0);
        ActionMessageSetup::setResultMessage(useActionParam->message_[0], 0, 0);
        useActionParam->actorCharacterStatus_->haveStatusInfo_.setStatusChangeRelease(true);
        actor->haveStatusInfo_.setActionDisable(true);
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckActor::isPath1(UseActionParam* useActionParam)
{
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    StatusChange& statusChange = actor->getHaveStatusInfo().getStatusChange();
    if (statusChange.isEnable(ActionParam::ACTIONTYPE_PATH_1)) {
        useActionParam->unknown658_ = 0;
        ActionMessageSetup::setExecMessage(useActionParam->message_[0], statusChange.getExecMessage(ActionParam::ACTIONTYPE_PATH_1), 0, 0, 0);
        actor->haveStatusInfo_.setActionDisable(true);
        return true;
    }
    CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    if (!target) {
        return false;
    }
    if (actor == target) {
        return false;
    }
    if (useActionParam->flag105_ || useActionParam->flag106_ || useActionParam->flag104_) {
        return false;
    }
    if (actor->characterType_ == MONSTER && target->haveStatusInfo_.haveEquipment_.isEquipment(0x80)) {
        if (actor->haveStatusInfo_.actionDefence_.rest_ == 3) {
            return false;
        }
        if (DssRand::rand(10) == 0 && !target->haveStatusInfo_.isDeath()) {
            actor->getHaveStatusInfo().getStatusChange().setup(0x20e, true);
            useActionParam->unknown658_ = 0;
            ActionMessageSetup::setExecMessage(useActionParam->message_[0], statusChange.getExecMessage(ActionParam::ACTIONTYPE_PATH_1), 0, 0, 0);
            actor->haveStatusInfo_.setActionDisable(true);
            return true;
        }
    }
    if (actor->characterType_ == MONSTER && PartyStatusJobUtility::isJobGloat()) {
        int index = useActionParam->currentTarget_;
        useActionParam->setTargetCharacterStatus(index, PartyStatusJobUtility::getJobGloatCharacterStatus());
        useActionParam->unknown658_ = 0;
        ActionMessageSetup::setExecMessage(useActionParam->message_[0], 0xc3ceb, 0, 0, 0);
        actor->haveStatusInfo_.setActionDisable(true);
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckActor::isCloseDoor(UseActionParam* useActionParam)
{
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    StatusChange& statusChange = actor->getHaveStatusInfo().getStatusChange();
    if (actor->haveStatusInfo_.isCloseDoor()) {
        useActionParam->unknown658_ = 0;
        ActionMessageSetup::setExecMessage(useActionParam->message_[0], statusChange.getExecMessage(ActionParam::ACTIONTYPE_CLOSEDOOR), 0, 0, 0);
        actor->haveStatusInfo_.setActionDisable(true);
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckActor::isDanceCancel(UseActionParam* useActionParam)
{
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    StatusChange& statusChange = actor->getHaveStatusInfo().getStatusChange();
    if ((char)(ActionParam::getRecord(useActionParam->actionIndex_)->byte_4C & 1) &&
        statusChange.isEnable((ActionParam::ACTIONTYPE)0x2d)) {
        useActionParam->unknown658_ = 0;
        ActionMessageSetup::setBeforeMessage(useActionParam->actionIndex_, useActionParam->message_[0]);
        ActionMessageSetup::setExecMessage(useActionParam->actionIndex_, useActionParam->message_[0], true);
        ActionMessageSetup::setResultMessage(useActionParam->message_[0], statusChange.getExecMessage2((ActionParam::ACTIONTYPE)0x2d), 0);
        ActionMessageSplit::setSplitMessage(useActionParam->actorCharacterStatus_, useActionParam->targetCharacterStatus_[0], useActionParam->message_[0],
                                            useActionParam->actionIndex_);
        actor->haveStatusInfo_.setActionDisable(true);
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckActor::isMahoton(UseActionParam* useActionParam)
{
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    if (UseAction::isMahoton(useActionParam->actionIndex_)) {
        StatusChange& statusChange = useActionParam->actorCharacterStatus_->getHaveStatusInfo().getStatusChange();
        if (statusChange.isEnable((ActionParam::ACTIONTYPE)0x22)) {
            useActionParam->unknown658_ = 0;
            ActionMessageSetup::setExecMessage(useActionParam->actionIndex_, useActionParam->message_[0], false);
            ActionMessageSetup::setResultMessage(useActionParam->message_[0], statusChange.getExecMessage2((ActionParam::ACTIONTYPE)0x22), 0);
            useMp(useActionParam);
            actor->haveStatusInfo_.setMagicDisable(true);
            if (useActionParam->actionIndex_) {
                ActionMessageSetup::setExecMessage(useActionParam->message_[0], 0xc399e, 0, 0, 0);
            }
            return true;
        }
    }
    return false;
}

THUMB bool status::ActionCheckActor::isFizzleZone(UseActionParam* useActionParam)
{
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    if (UseAction::isMahoton(useActionParam->actionIndex_)) {
        StatusChange& statusChange = actor->getHaveStatusInfo().getStatusChange();
        if (statusChange.isEnable(ActionParam::ACTIONTYPE_FIZZLEZONE)) {
        useActionParam->unknown658_ = 0;
        ActionMessageSetup::setExecMessage(useActionParam->actionIndex_, useActionParam->message_[0], false);
        ActionMessageSetup::setResultMessage(useActionParam->message_[0], statusChange.getExecMessage2(ActionParam::ACTIONTYPE_FIZZLEZONE), 0);
        useMp(useActionParam);
        actor->haveStatusInfo_.setMagicDisable(true);
        return true;
        }
    }
    return false;
}

THUMB bool status::ActionCheckActor::isMinadein(UseActionParam* useActionParam)
{
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    if (useActionParam->actionIndex_ == 0x12 && !PartyStatusUtility::isExecMinadein()) {
        useActionParam->unknown658_ = 0;
        ActionMessageSetup::setExecMessage(useActionParam->message_[0], 0xc39b3, 0, 0, 0);
        actor->haveStatusInfo_.setMagicDisable(true);
        return false;
    }
    return true;
}

THUMB bool status::ActionCheckActor::isCarriageInside(UseActionParam* useActionParam)
{
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    if (!actor) {
        return false;
    }
    if (HaveAction::isTownMode()) {
        return false;
    }
    if (actor->characterType_ == PLAYER && PartyStatus::isInsideCarriageForPlayerIndex(actor->haveStatusInfo_.haveStatus_.playerIndex_)) {
        actor->haveStatusInfo_.setActionDisable(true);
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckActor::isShoved(UseActionParam* useActionParam)
{
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    if (!actor) {
        return false;
    }
    if (HaveAction::isTownMode()) {
        return false;
    }
    if (actor->characterType_ == PLAYER && actor->haveStatusInfo_.isShoved()) {
        return true;
    }
    return false;
}

THUMB bool status::ActionCheckActor::isUseMp(UseActionParam* useActionParam)
{
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    if (actor->haveStatusInfo_.isYamabikoHat()) {
        return true;
    }
    if (isUseMpMyself(useActionParam)) {
        return true;
    }
    useActionParam->unknown658_ = 0;
    actor->haveStatusInfo_.setMagicDisable(true);
    actor->haveStatusInfo_.setNotEnoughMp(true);
    int actionIndex = useActionParam->actionIndex_;
    if (actionIndex == 0x7d) {
        return true;
    }
    if (actionIndex == 0x7e) {
        return true;
    }
    ActionMessageSetup::setMessageNotEnoughMp(actionIndex, useActionParam->message_[0]);
    return false;
}

THUMB bool status::ActionCheckActor::isUseMpMyself(UseActionParam* useActionParam)
{
    if (useActionParam->actorCharacterStatus_->haveStatusInfo_.isManemaneExec()) {
        return true;
    }
    int mp = UseAction::getUseMp(useActionParam->actionIndex_);
    if (!mp) {
        return true;
    }
    if (mp == 0xff && useActionParam->actorCharacterStatus_->haveStatusInfo_.getMp() > 0) {
        return true;
    }
    mp = useActionParam->actorCharacterStatus_->haveStatusInfo_.getJobUseMp(mp);
    if (useActionParam->actorCharacterStatus_->haveStatusInfo_.getMp() >= mp) {
        return true;
    }
    return false;
}

THUMB __declspec(noinline) bool status::ActionCheckActor::isExecEnable(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    if (actionIndex == 0xb3) {
        if (isExecRula() != false) {
            return true;
        }
        return false;
    }
    if (actionIndex == 0xb4) {
        if (isExecRiremito() != false) {
            return true;
        }
        return false;
    }
    if (actionIndex == 0xb5) {
        if (isExecImpas() != false) {
            return true;
        }
        return false;
    }
    if (actionIndex == 0xb7) {
        if (isExecToherosu() != false) {
            return true;
        }
        return false;
    }
    if (actionIndex == 0xb8) {
        if (isExecFloomi() != false) {
            return true;
        }
        return false;
    }
    if (actionIndex == 0xb9) {
        if (isExecRemilama() != false) {
            return true;
        }
        return false;
    }
    if (actionIndex == 0xbd) {
        if (isExecOhgoe() != false) {
            return true;
        }
        return false;
    }
    return true;
}

THUMB void status::ActionCheckActor::checkActor(UseActionParam* useActionParam)
{
    if (useActionParam->actorCharacterStatus_) {
        checkPowerSave(useActionParam);
        checkManusa(useActionParam);
        checkBaikiruto(useActionParam);
    }
}

THUMB void status::ActionCheckActor::checkEffectValue(UseActionParam* useActionParam)
{
    if (useActionParam->actorCharacterStatus_) {
        checkItemMissA(useActionParam);
        checkItemMuchiB(useActionParam);
    }
}

THUMB __declspec(noinline) void status::ActionCheckActor::checkPowerSave(UseActionParam* useActionParam)
{
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    if (useActionParam->flag105_ || useActionParam->flag106_ || useActionParam->flag104_) {
        return;
    }
    bool tsukon = false;
    if (useActionParam->actionIndex_ == 0xcd && !actor->haveStatusInfo_.isTsukon1()) {
        tsukon = true;
    }
    if (useActionParam->actionIndex_ == 0xce && !actor->haveStatusInfo_.isTsukon2()) {
        tsukon = true;
    }
    if ((UseAction::isPowerSave(useActionParam->actionIndex_) || tsukon) &&
        useActionParam->actorCharacterStatus_->getHaveStatusInfo().getStatusChange().isEnable(ActionParam::ACTIONTYPE_TAMEKEI) &&
        !useActionParam->actorCharacterStatus_->haveStatusInfo_.isKaishin() && useActionParam->currentTarget_ == 0) {
        int rate = DssRand::rand(6) + 20;
        useActionParam->effectValue_ = rate * useActionParam->effectValue_ / 10;
        useActionParam->setPlayerEffectValue(rate * useActionParam->playerEffectValue_ / 10);
        useActionParam->setMonsterEffectValue(rate * useActionParam->monsterEffectValue_ / 10);
    }
}

THUMB __declspec(noinline) void status::ActionCheckActor::checkBaikiruto(UseActionParam* useActionParam)
{
    if (useActionParam->flag105_ || useActionParam->flag106_ || useActionParam->flag104_) {
        return;
    }
    if (UseAction::isBaikiruto(useActionParam->actionIndex_) &&
        useActionParam->actorCharacterStatus_->getHaveStatusInfo().getStatusChange().isEnable((ActionParam::ACTIONTYPE)0x19) &&
        !useActionParam->actorCharacterStatus_->haveStatusInfo_.isKaishin() && useActionParam->currentTarget_ == 0) {
        useActionParam->effectValue_ = useActionParam->effectValue_ * 200 / 100;
        useActionParam->setPlayerEffectValue(useActionParam->playerEffectValue_ * 200 / 100);
        useActionParam->setMonsterEffectValue(useActionParam->monsterEffectValue_ * 200 / 100);
    }
}

THUMB __declspec(noinline) void status::ActionCheckActor::checkManusa(UseActionParam* useActionParam)
{
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    if (!actor || !target) {
        return;
    }
    if (actor->haveStatusInfo_.isKaishin() || actor->haveStatusInfo_.isTsukon1() || actor->haveStatusInfo_.isTsukon2()) {
        return;
    }
    if (actor->getHaveStatusInfo().getStatusChange().isEnable(ActionParam::ACTIONTYPE_TAMEKEI) &&
        (actor->getHaveStatusInfo().getStatusChange().getActionIndex(ActionParam::ACTIONTYPE_TAMEKEI) == 0x4a ||
         actor->getHaveStatusInfo().getStatusChange().getActionIndex(ActionParam::ACTIONTYPE_TAMEKEI) == 0x9e)) {
        return;
    }
    if (!UseAction::isManusa(useActionParam->actionIndex_)) {
        return;
    }
    StatusChange& statusChange = actor->getHaveStatusInfo().getStatusChange();
    if (statusChange.isEnable((ActionParam::ACTIONTYPE)0x17) && DssRand::rand(8) <= 4) {
        useActionParam->effectValue_ = 0;
        useActionParam->setPlayerEffectValue(0);
        useActionParam->setMonsterEffectValue(0);
        target->haveStatusInfo_.setManusaFailed(true);
    }
    if (statusChange.isEnable((ActionParam::ACTIONTYPE)0x18) && DssRand::rand(8) <= 4) {
        useActionParam->effectValue_ = 0;
        useActionParam->setPlayerEffectValue(0);
        useActionParam->setMonsterEffectValue(0);
        target->haveStatusInfo_.setManusaFailed(true);
    }
}

THUMB __declspec(noinline) void status::ActionCheckActor::checkItemMissA(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    if (!actor) {
        return;
    }
    if (UseAction::isErrorA(actionIndex) && actor->haveStatusInfo_.haveEquipment_.isEquipment(0x38) && !UseAction::isKaishin(actionIndex) &&
        DssRand::rand(8) >= 3) {
        actor->haveStatusInfo_.setMiss(true);
        actor->haveStatusInfo_.setKaishin(false);
    }
    if (actionIndex == 0x187 && DssRand::rand(4) == 0) {
        actor->haveStatusInfo_.setMiss(true);
    }
    if (actionIndex == 0x188 && DssRand::rand(4) <= 2) {
        actor->haveStatusInfo_.setMiss(true);
    }
    if (actor->haveStatusInfo_.isMiss()) {
        actor->haveStatusInfo_.setMiss(false);
        useActionParam->effectValue_ = 0;
        useActionParam->setPlayerEffectValue(0);
        useActionParam->setMonsterEffectValue(0);
    }
}

THUMB __declspec(noinline) void status::ActionCheckActor::checkItemMuchiB(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    if (actor && target && UseAction::isErrorB(actionIndex) && isMultiTargetEquipment(actor, actionIndex)) {
        int value = getMultiTargetEffectValue(useActionParam->currentTarget_, useActionParam->effectValue_);
        useActionParam->setPlayerEffectValue(value);
        useActionParam->setMonsterEffectValue(value);
    }
}

THUMB void status::ActionCheckActor::useMp(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    if (!isExecEnable(useActionParam)) {
        return;
    }
    if (useActionParam->actorCharacterStatus_->haveStatusInfo_.isManemaneExec()) {
        return;
    }
    if (useActionParam->actorCharacterStatus_->haveStatusInfo_.isYamabikoHat()) {
        return;
    }
    if (!useActionParam->actorCharacterStatus_) {
        return;
    }
    int mp = UseAction::getUseMp(actionIndex);
    if (mp == 0xff) {
        useActionParam->unknown13C_ = useActionParam->actorCharacterStatus_->haveStatusInfo_.getMp();
        useActionParam->actorCharacterStatus_->haveStatusInfo_.addMp(-999);
        return;
    }
    if (actionIndex == 0x12) {
        g_Party.setBattleMode();
        int count = g_Party.getCount();
        for (int i = 0; i < count; i++) {
            if (!g_Party.isInsideCarriage(i)) {
                int use = g_Party.getPlayerStatus(i).haveStatusInfo_.getJobUseMp(mp);
                g_Party.getPlayerStatus(i).haveStatusInfo_.addMp(-use);
            }
        }
        useActionParam->unknown13C_ = mp;
        return;
    }
    if (mp) {
        int use = useActionParam->actorCharacterStatus_->haveStatusInfo_.getJobUseMp(mp);
        useActionParam->unknown13C_ = use;
        useActionParam->actorCharacterStatus_->haveStatusInfo_.addMp(-use);
    }
}

THUMB void status::ActionCheckActor::useGold(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    if (!useActionParam->flag105_ && !useActionParam->flag106_ && !useActionParam->flag104_ && actionIndex == 0x98) {
        g_Party.addGold(-(actor->haveStatusInfo_.haveStatus_.level_ * 50));
    }
}

THUMB bool status::ActionCheckActor::isAlive(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[useActionParam->currentTarget_];
    if (!actor) {
        return true;
    }
    if (!target) {
        return true;
    }
    if (actionIndex == 0x1f0) {
        return true;
    }
    if (actionIndex == 0x1f1) {
        return true;
    }
    if (actionIndex == 0x1f3) {
        return true;
    }
    if (ActionParam::getRecord(actionIndex)->type == 9) {
        return true;
    }
    if (actionIndex == 0x141) {
        return true;
    }
    if (actionIndex == 0x20b) {
        return true;
    }
    if (actionIndex == 0x215) {
        return true;
    }
    if (actor->haveStatusInfo_.isDeath()) {
        return true;
    }
    return true;
}
