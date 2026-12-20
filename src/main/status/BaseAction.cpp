#pragma ipa file
#include "main/status/BaseAction.hpp"
#include "main/status/BaseActionStatus.hpp"
#include "main/status/ActionCheckActor.hpp"
#include "main/status/ActionCheckEnable.hpp"
#include "main/status/ActionCheckTarget.hpp"
#include "main/status/ActionEffectValue.hpp"
#include "main/status/ActionExecAfter.hpp"
#include "main/status/ActionExecBefore.hpp"
#include "main/status/ActionExecItem.hpp"
#include "main/status/ActionExecMessage.hpp"
#include "main/status/ActionExecRefrection.hpp"
#include "main/status/ActionMessageSplit.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/ExtraAction.hpp"
#include "main/status/UseActionFlag.hpp"
#include "main/util/PartUtility.hpp"
#include "ov000/status/MonsterStatus.hpp"
#include "ov000/btl/BattleMonster.hpp"
#include "ov018/btl/BattleMonsterDraw2.hpp"

using dq6::level::ActionParam;

inline int status::UseActionParam::getCurrentTargetIndex()
{
    return currentTarget_;
}

inline void status::ActionEffectValue::clearEffectValue()
{
    specialTargetEffectValue_ = 0;
}

inline btl::BattleMonster& btl::BattleMonsterDraw2::getMonster(int index)
{
    return monsters_[index];
}

status::UseActionParam* status::BaseAction::useActionParam_;
int status::BaseAction::actionIndex_;
int status::BaseAction::executeActor_;
int status::BaseAction::executeTarget_;
int status::BaseAction::resultFlag_;

THUMB bool status::BaseAction::execAction(UseActionParam* useActionParam)
{
    useActionParam_ = useActionParam;
    if (useActionParam->getCurrentTargetIndex() > 0) {
        return false;
    }
    execBeforeActionForActor();
    return true;
}

THUMB bool status::BaseAction::beforeMessage(UseActionParam* useActionParam)
{
    if (useActionParam_->getCurrentTargetIndex() > 0) {
        return false;
    }
    return true;
}

THUMB bool status::BaseAction::execMessage(UseActionParam* useActionParam)
{
    if (useActionParam_->getCurrentTargetIndex() > 0) {
        return false;
    }
    execExecuteActionForActor();
    return true;
}

THUMB bool status::BaseAction::specialMessage(UseActionParam* useActionParam)
{
    execExecuteActionForTarget();
    return true;
}

THUMB bool status::BaseAction::resultMessage(UseActionParam* useActionParam)
{
    return execResultAction();
}

THUMB bool status::BaseAction::afterMessage(UseActionParam* useActionParam)
{
    execActionAfterForTarget();
    return true;
}

THUMB void status::BaseAction::startMessage(UseActionParam* useActionParam)
{
    useActionParam_ = useActionParam;
    execActionStartForActor();
}

THUMB void status::BaseAction::finishMessage(UseActionParam* useActionParam)
{
    execActionFinishForActor();
}

THUMB bool status::BaseAction::finishMessage2(UseActionParam* useActionParam)
{
    return execActionFinishForActor2();
}

THUMB __declspec(noinline) void status::BaseAction::execBeforeActionForActor()
{
    actionIndex_ = useActionParam_->actionIndex_;
    UseActionFlag::addExecActionCount(actionIndex_);
    BaseActionStatus::flag_.clear();
    BaseActionStatus::clear();
    useActionParam_->actorCharacterStatus_->haveStatusInfo_.execStartOfAction();
    if (ActionCheckActor::checkStatusRelease(useActionParam_)) {
        executeActor_ = 0;
        return;
    }
    useActionParam_->unknown650_ = 1;
    useActionParam_->unknown654_ = 1;
    useActionParam_->actorCharacterStatus_->haveStatusInfo_.setActionExec(true);
    if (!ActionCheckActor::isActionEnable(useActionParam_)) {
        useActionParam_->unknown654_ = 0;
        useActionParam_->actorCharacterStatus_->haveMonsterAction_.setActionFailed(actionIndex_);
        executeActor_ = 0;
        return;
    }
    if (!ActionCheckEnable::checkExecEnable(useActionParam_)) {
        useActionParam_->unknown650_ = 0;
        useActionParam_->unknown654_ = 0;
        executeActor_ = 0;
        ActionExecMessage::execActionExecFailedMessage(useActionParam_);
        return;
    }
    executeActor_ = 1;
    ActionExecMessage::execActionBeforeMessage(useActionParam_);
    ActionCheckActor::checkConfusion(useActionParam_);
    ActionExecBefore::execBefore(useActionParam_);
    ActionCheckActor::useMp(useActionParam_);
    ActionCheckActor::useGold(useActionParam_);
    ActionCheckActor::checkActorImmediateItem(useActionParam_);
    ActionCheckActor::checkActorKaishin(useActionParam_);
    ActionCheckActor::checkActorSutemi(useActionParam_);
    ActionCheckActor::checkActorChangeAction(useActionParam_);
    ActionCheckActor::checkSpecialMessage(useActionParam_);
}

THUMB __declspec(noinline) void status::BaseAction::execExecuteActionForActor()
{
    if (executeActor_) {
        executeTarget_ = 1;
        resultFlag_ = 0;
        ActionExecBefore::execBeforeOne(useActionParam_);
        ActionExecMessage::execActionExecMessage(useActionParam_);
        ActionEffectValue::clearEffectValue();
        ActionCheckTarget::checkTargetSpecialSelect(useActionParam_);
        if (!utl::PartUtility::isBattlePart()) {
            resultFlag_ = ActionExecRefrection::checkActionEffect(useActionParam_);
            useActionParam_->unknown658_ = resultFlag_;
        }
    }
}

THUMB __declspec(noinline) void status::BaseAction::execExecuteActionForTarget()
{
    if (executeActor_) {
        UseActionParam* useActionParam = useActionParam_;
        int index = useActionParam->currentTarget_;
        CharacterStatus* target = useActionParam->targetCharacterStatus_[index];
        if (useActionParam->actionIndex_ == 0x207 && index > 0) {
            useActionParam->setActionIndex(useActionParam->unknown0F4_);
            useActionParam_->actorCharacterStatus_->haveStatusInfo_.setImmediateDeathItem(false);
        }
        if (target) {
            target->haveStatusInfo_.execStartOfTarget();
        }
        ActionCheckTarget::randomTargetCharacter(useActionParam_);
        if (ActionCheckTarget::changeTargetCharacter(useActionParam_)) {
            ActionEffectValue::clearEffectValue();
        }
        if (!ActionCheckActor::isAlive(useActionParam_)) {
            executeActor_ = 0;
            return;
        }
        ActionExecMessage::execActionSpecialMessage(useActionParam_);
    }
}

THUMB __declspec(noinline) bool status::BaseAction::execResultAction()
{
    if (!executeActor_) {
        return true;
    }
    executeTarget_ = 1;
    CharacterStatus* actor = useActionParam_->actorCharacterStatus_;
    int index = useActionParam_->currentTarget_ * 4;    // a byte offset in the target arrays
    ActionEffectValue::setEffectValue(useActionParam_, false);
    ActionCheckActor::checkEffectValue(useActionParam_);
    ActionEffectValue::execEffectValueWithEquipment(useActionParam_);
    ActionCheckActor::checkActor(useActionParam_);
    if (!ActionCheckTarget::isActionEnable(useActionParam_)) {
        resultFlag_ = 0;
        *(int*)((char*)useActionParam_->targetResult_ + index) = 0;
        executeTarget_ = 0;
        ActionMessageSplit::useActionParam_ = useActionParam_;
        ActionMessageSplit::setSplitMessage(useActionParam_->actorCharacterStatus_, *(CharacterStatus**)((char*)useActionParam_->targetCharacterStatus_ + index), useActionParam_->message_[0], actionIndex_);
        actor->haveStatusInfo_.setParadhinImmidiateDeath(false);
        return true;
    }
    ActionCheckTarget::checkTarget(useActionParam_);
    ActionEffectValue::execActionDefence(useActionParam_);
    if (!ActionExecItem::checkItemForceE(useActionParam_)) {
        executeTarget_ = 0;
        return true;
    }
    if (!ActionCheckTarget::checkTargetKyushoduki(useActionParam_)) {
        resultFlag_ = 0;
        executeTarget_ = 0;
        *(int*)((char*)useActionParam_->targetResult_ + index) = 0;
        return true;
    }
    ActionCheckTarget::checkActorImmediateAttack(useActionParam_);
    resultFlag_ = ActionExecRefrection::execActionEffect(useActionParam_);
    *(int*)((char*)useActionParam_->targetResult_ + index) = resultFlag_;
    ActionExecMessage::execActionResultMessage(useActionParam_, resultFlag_);
    return true;
}

THUMB __declspec(noinline) void status::BaseAction::execActionAfterForTarget()
{
    if (executeActor_ && executeTarget_) {
        ActionCheckTarget::checkActionEnd(useActionParam_);
        useActionParam_->unknown658_ = resultFlag_;
        ActionExecMessage::execActionAfterMessage(useActionParam_);
        ActionExecAfter::execAfterOne(useActionParam_);
        useActionParam_->unknown134_ = useActionParam_->targetCharacterStatus_[useActionParam_->currentTarget_]->haveStatusInfo_.effectValue2Total_;
    }
}

THUMB __declspec(noinline) void status::BaseAction::execActionAfterForActor()
{
    if (executeActor_) {
        int count = useActionParam_->targetCount_;
        for (int i = 0; i < count; i++) {
            if (useActionParam_->targetResult_[i]) {
                useActionParam_->unknown658_ = 1;
            }
        }
        ActionExecAfter::execAfter(useActionParam_, 1);
        useActionParam_->setDamage(useActionParam_->effectValue_);
        if (useActionParam_->actorCharacterStatus_->haveStatusInfo_.isKaishin()) {
            useActionParam_->setDamage(useActionParam_->lastAttackEffectValue_);
        }
    }
}

THUMB __declspec(noinline) void status::UseActionParam::setDamage(int dm)
{
    unknown130_ = dm;
    unknown138_ = effectValueOrg_;
}

THUMB __declspec(noinline) void status::BaseAction::execActionStartForActor()
{
    ActionParam::ACTIONTYPE type;
    if (isRoundAfterAction(useActionParam_->actionIndex_)) {
        return;
    }
    CharacterStatus* actor = useActionParam_->actorCharacterStatus_;
    if (actor->haveStatusInfo_.isDeath()) {
        return;
    }
    StatusChange& statusChange = actor->haveStatusInfo_.statusChange_;
    statusChange.execStartOfTurn();
    type = statusChange.isRelease();
    if (type) {
        useActionParam_->message_[0].startMessage_[0] = statusChange.getReleaseMessage();
        UseActionFlag::workParam_[0] = statusChange.getActionIndex(type);
        statusChange.cleanup(type);
        if (type == ActionParam::ACTIONTYPE_MAHI || type == ActionParam::ACTIONTYPE_NEMURI || type == ActionParam::ACTIONTYPE_KONRAN
            || type == ActionParam::ACTIONTYPE_PATH_1 || type == ActionParam::ACTIONTYPE_ASTORON || type == ActionParam::ACTIONTYPE_ASTORON2) {
            actor->haveStatusInfo_.setStatusChangeRelease(true);
        }
        if (type == ActionParam::ACTIONTYPE_ASTORON2) {
            btl::BattleMonsterDraw2::getSingleton().getMonster(actor->haveStatusInfo_.drawCtrlId_).setPaletteAstoron(0);
        }
    }
    ActionExecMessage::execActionStartMessage(useActionParam_);
}

THUMB __declspec(noinline) void status::BaseAction::execActionFinishForActor()
{
    if (!isRoundAfterAction(useActionParam_->actionIndex_)) {
        CharacterStatus* actor = useActionParam_->actorCharacterStatus_;
        StatusChange& statusChange = actor->haveStatusInfo_.statusChange_;
        if (!actor->haveStatusInfo_.isActionMultiple()) {
            actor->haveStatusInfo_.setStatusChangeRelease(false);
        }
        statusChange.printAll();
        statusChange.execEndOfTurn();
    }
}

THUMB __declspec(noinline) bool status::BaseAction::execActionFinishForActor2()
{
    ActionParam::ACTIONTYPE type;
    if (isRoundAfterAction(useActionParam_->actionIndex_)) {
        return false;
    }
    CharacterStatus* actor = useActionParam_->actorCharacterStatus_;
    StatusChange& statusChange = actor->haveStatusInfo_.statusChange_;
    type = statusChange.isRelease();
    if (type) {
        if (type == ActionParam::ACTIONTYPE_DORAGORAM) {
            actor->changeMonsterReverse();
        }
        if (type == ActionParam::ACTIONTYPE_MOSYASU) {
            ((MonsterStatus*)actor)->MonsterStatus::setMosyasRelease();
        }
        useActionParam_->message_[0].finishMessage_[0] = statusChange.getReleaseMessage();
        UseActionFlag::workParam_[0] = statusChange.getActionIndex(type);
        statusChange.cleanup(type);
        ActionExecMessage::execActionFinishMessage(useActionParam_);
        return true;
    }
    return false;
}
