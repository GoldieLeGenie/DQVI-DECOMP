#include "main/status/ActionExecMessage.hpp"
#include "main/status/ActionMessage.hpp"
#include "main/status/ActionMessageSplit.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/status/BaseActionStatus.hpp"

inline dq6::level::ActionParam* dq6::level::ActionParam::getRecord(int index)
{
    return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

static inline void setSplitMessage(status::UseActionParam* useActionParam, int index)
{
    status::ActionMessageSplit::useActionParam_ = useActionParam;
    status::ActionMessageSplit::setSplitMessage(useActionParam->actorCharacterStatus_, useActionParam->targetCharacterStatus_[index],
                                                useActionParam->message_[index], useActionParam->actionIndex_);
}

THUMB void status::ActionExecMessage::execActionBeforeMessage(UseActionParam* useActionParam)
{
    int index = useActionParam->currentTarget_;
    int message = ActionMessageSetup::getBeforeMessage(useActionParam->actionIndex_, 0);
    useActionParam->message_[index].beforeMessage_[0] = message;
    setSplitMessage(useActionParam, index);
    if (useActionParam->actorCharacterStatus_->haveStatusInfo_.isYamabikoHat()) {
        useActionParam->message_[0].beforeMessage_[0] = 0xc39ad;
    }
    if (useActionParam->actorCharacterStatus_->haveStatusInfo_.isNoExecMessage()) {
        useActionParam->message_[0].beforeMessage_[0] = 0;
    }
    if (useActionParam->actorCharacterStatus_->haveStatusInfo_.isNoExecMessage2()) {
        useActionParam->message_[0].beforeMessage_[0] = 0;
    }
}

THUMB void status::ActionExecMessage::execActionExecFailedMessage(UseActionParam* useActionParam)
{
    int index = useActionParam->currentTarget_;
    int failed = ActionMessageSetup::getExecFailedMessage(useActionParam->actionIndex_);
    useActionParam->message_[0].execMessage_[0] = failed;
    int before = ActionMessageSetup::getBeforeMessage(useActionParam->actionIndex_, 0);
    if (before) {
        useActionParam->message_[0].execMessage_[0] = before;
        useActionParam->message_[0].execMessage_[1] = failed;
    }
    setSplitMessage(useActionParam, index);
}

THUMB void status::ActionExecMessage::execActionExecMessage(UseActionParam* useActionParam)
{
    int index = useActionParam->currentTarget_;
    ActionMessageSetup::setExecMessage(useActionParam->actionIndex_, useActionParam->message_[index], false);
    ActionMessageSplit::useActionParam_ = useActionParam;
    if (useActionParam->message_[0].getExecMessage(0) == 0) {
        ActionMessageSetup::setExecSuccessMessage(useActionParam->actionIndex_, useActionParam->message_[0]);
    }
    ActionMessageSplit::setSplitMessage(useActionParam->actorCharacterStatus_, useActionParam->targetCharacterStatus_[index],
                                        useActionParam->message_[index], useActionParam->actionIndex_);
    if (useActionParam->actionIndex_ == 0xe5) {
        g_Party.setBattleMode();
        if (g_Party.getCarriageOutAliveCount() == 1) {
            useActionParam->message_[0].spclMessage_[0] = 0xc3b98;
        } else {
            useActionParam->message_[0].spclMessage_[0] = 0xc3b9a;
        }
    }
    if (useActionParam->actorCharacterStatus_->haveStatusInfo_.isMultiAttack()) {
        useActionParam->message_[0].execMessage_[0] = 0;
    }
    if (useActionParam->actionIndex_ == 0xe9 && useActionParam->flag104_) {
        useActionParam->message_[0].execMessage_[0] = 0;
    }
    if (useActionParam->actorCharacterStatus_->haveStatusInfo_.isNoExecMessage()) {
        useActionParam->message_[0].execMessage_[0] = 0;
    }
    if (useActionParam->actorCharacterStatus_->haveStatusInfo_.isNoExecMessage2()) {
        useActionParam->message_[0].execMessage_[0] = 0;
    }
}

THUMB void status::ActionExecMessage::execActionSpecialMessage(UseActionParam* useActionParam)
{
    int index = useActionParam->currentTarget_;
    setSplitMessage(useActionParam, index);
}

THUMB void status::ActionExecMessage::execActionResultMessage(UseActionParam* useActionParam, int result)
{
    int actionIndex = useActionParam->actionIndex_;
    CharacterStatus* actor = useActionParam->actorCharacterStatus_;
    int index = useActionParam->currentTarget_;
    CharacterStatus** targets = useActionParam->targetCharacterStatus_;
    CharacterStatus* target = targets[index];
    UseActionMessage* message;
    if (target) {
        message = &useActionParam->message_[index];
        ActionMessageSetup::setResultMessage(actionIndex, *target, *message, result);
    } else {
        message = &useActionParam->message_[index];
        ActionMessageSetup::setResultMessage(actionIndex, *actor, *message, result);
    }
    ActionMessageSplit::useActionParam_ = useActionParam;
    ActionMessageSplit::setSplitMessage(useActionParam->actorCharacterStatus_, targets[index], *message,
                                        useActionParam->actionIndex_);
    if (actor && actor->haveStatusInfo_.isParadhinImmidiateDeath()) {
        message->resultMessage_[0] = 0xc3f0f;
    }
    if (useActionParam->actionIndex_ == 0x2b || useActionParam->actionIndex_ == 0x2c) {
        int count = useActionParam->targetCount_;
        for (int i = 0; i < count; i++) {
            if (i != 0) {
                useActionParam->message_[i].resultMessage_[0] = 0;
            }
        }
    }
    if (useActionParam->actionIndex_ == 0x27) {
        int count = useActionParam->targetCount_;
        for (int i = 0; i < count; i++) {
            if (i != 0) {
                useActionParam->message_[i].resultMessage_[0] = 0;
            }
        }
    }
    if (useActionParam->actionIndex_ == 0x3f) {
        int count = useActionParam->targetCount_;
        for (int i = 0; i < count; i++) {
            if (i != 0) {
                useActionParam->message_[i].resultMessage_[0] = 0;
            }
        }
    }
    if (useActionParam->actionIndex_ == 0x1e && actor == target) {
        message->resultMessage_[0] = 0xc3c3a;
    }
    if (actionIndex == 0x19f) {
        int count = useActionParam->targetCount_;
        if (useActionParam->actorCharacterStatus_->characterType_ == PLAYER) {
            for (int i = 0; i < count; i++) {
                if ((useActionParam->targetCharacterStatus_[i]->characterType_ != MONSTER || !useActionParam->targetCharacterStatus_[i + 1] ||
                     useActionParam->targetCharacterStatus_[i + 1]->characterType_ != PLAYER) &&
                    i != count - 1) {
                    useActionParam->message_[i].resultMessage_[0] = 0;
                }
            }
        } else {
            for (int i = 0; i < count; i++) {
                if ((useActionParam->targetCharacterStatus_[i]->characterType_ != PLAYER || !useActionParam->targetCharacterStatus_[i + 1] ||
                     useActionParam->targetCharacterStatus_[i + 1]->characterType_ != MONSTER) &&
                    i != count - 1) {
                    useActionParam->message_[i].resultMessage_[0] = 0;
                }
            }
        }
    }
    if (actionIndex == 0x1a1) {
        int count = useActionParam->targetCount_;
        for (int i = 0; i < count; i++) {
            if (i != count - 1) {
                useActionParam->message_[i].resultMessage_[0] = 0;
            }
        }
    }
    if (actionIndex == 0x1ab && target->haveStatusInfo_.isDeath()) {
        ActionMessageSetup::setResultMessage(*message, 0, 0);
    }
    if (actionIndex == 0x1aa) {
        if (BaseActionStatus::flag_.check(1)) {
            BaseActionStatus::flag_.remove(1);
            ActionMessageSetup::setResultMessage(*message, 0xc3ca9, 0);
        }
        if (BaseActionStatus::flag_.check(2)) {
            BaseActionStatus::flag_.remove(2);
            ActionMessageSetup::setResultMessage(*message, 0xc3ca3, 0);
        }
    }
    if (BaseActionStatus::mahokantaMessFlag_) {
        BaseActionStatus::mahokantaMessFlag_ = 0;
        ActionMessageSetup::setResultMessage(useActionParam->message_[useActionParam->currentTarget_], BaseActionStatus::work_, 0);
    }
    if (dq6::level::ActionParam::getRecord(actionIndex)->typeID == 0x17) {
        if (BaseActionStatus::manusaMessFlag_) {
            BaseActionStatus::manusaMessFlag_ = 0;
            ActionMessageSetup::setResultMessage(useActionParam->message_[useActionParam->currentTarget_], BaseActionStatus::work_, 0);
        }
        if (!result && target->haveStatusInfo_.statusChange_.isEnable((dq6::level::ActionParam::ACTIONTYPE)0x17)) {
            ActionMessageSetup::setResultMessage(
                *message, target->haveStatusInfo_.statusChange_.getAgainDisableMessage((dq6::level::ActionParam::ACTIONTYPE)0x17), 0);
        }
    }
    if (dq6::level::ActionParam::getRecord(actionIndex)->typeID == 0x24) {
        if (BaseActionStatus::confusionMessFlag_) {
            BaseActionStatus::confusionMessFlag_ = 0;
            ActionMessageSetup::setResultMessage(*message, BaseActionStatus::work_, 0);
        }
        if (!result && target->haveStatusInfo_.statusChange_.isEnable((dq6::level::ActionParam::ACTIONTYPE)0x24)) {
            ActionMessageSetup::setResultMessage(
                *message, target->haveStatusInfo_.statusChange_.getAgainDisableMessage((dq6::level::ActionParam::ACTIONTYPE)0x24), 0);
        }
    }
    if (BaseActionStatus::sleepMessFlag_) {
        BaseActionStatus::sleepMessFlag_ = 0;
        ActionMessageSetup::setResultMessage(*message, BaseActionStatus::work_, 0);
    }
    if (dq6::level::ActionParam::getRecord(actionIndex)->typeID == 0x16 && !result &&
        target->haveStatusInfo_.statusChange_.isEnable((dq6::level::ActionParam::ACTIONTYPE)0x16)) {
        ActionMessageSetup::setResultMessage(
            *message, target->haveStatusInfo_.statusChange_.getAgainDisableMessage((dq6::level::ActionParam::ACTIONTYPE)0x16), 0);
    }
    if (BaseActionStatus::spazzMessFlag_) {
        BaseActionStatus::spazzMessFlag_ = 0;
        ActionMessageSetup::setResultMessage(useActionParam->message_[useActionParam->currentTarget_], BaseActionStatus::work_, 0);
    }
    if (BaseActionStatus::dragoramMessFlag_) {
        BaseActionStatus::dragoramMessFlag_ = 0;
        ActionMessageSetup::setResultMessage(useActionParam->message_[useActionParam->currentTarget_], 0xc3cbf, 0);
    }
    if (BaseActionStatus::mahotoneMessFlag_) {
        BaseActionStatus::mahotoneMessFlag_ = 0;
        ActionMessageSetup::setResultMessage(*message, BaseActionStatus::work_, 0);
    }
    if (dq6::level::ActionParam::getRecord(actionIndex)->typeID == 0x22 && !result &&
        target->haveStatusInfo_.statusChange_.isEnable((dq6::level::ActionParam::ACTIONTYPE)0x22)) {
        ActionMessageSetup::setResultMessage(
            *message, target->haveStatusInfo_.statusChange_.getAgainDisableMessage((dq6::level::ActionParam::ACTIONTYPE)0x22), 0);
    }
    if (dq6::level::ActionParam::getRecord(actionIndex)->typeID == 0x25 && !result &&
        target->haveStatusInfo_.statusChange_.isEnable((dq6::level::ActionParam::ACTIONTYPE)0x25)) {
        ActionMessageSetup::setResultMessage(
            *message, target->haveStatusInfo_.statusChange_.getAgainDisableMessage((dq6::level::ActionParam::ACTIONTYPE)0x25), 0);
    }
    execActionResultMessageOverWrite(useActionParam);
    if (actionIndex == 0x17) {
        int current = useActionParam->currentTarget_;
        if (useActionParam->targetCharacterStatus_[current]->haveStatusInfo_.isDeath()) {
            if (BaseActionStatus::meganteDamage_) {
                BaseActionStatus::meganteDamage_ = 0;
                useActionParam->message_[current].resultMessage_[0] = 0xc397a;
            }
        } else {
            if (BaseActionStatus::meganteDamage_) {
                BaseActionStatus::meganteDamage_ = 0;
                UseActionMessage& useActionMessage = useActionParam->message_[current];
                useActionMessage.resultMessage_[0] = 0xc397a;
                if (useActionParam->actionDefenceValue_ == 0) {
                    useActionMessage.resultMessage_[0] = 0xc3c3a;
                }
            }
        }
        useActionParam->setAddActionIndex(0x1f2);
    }
    if (actionIndex == 0x1f0) {
        if (useActionParam->targetCharacterStatus_[index]->haveStatusInfo_.isDeath()) {
            if (BaseActionStatus::meganteDamage_) {
                BaseActionStatus::meganteDamage_ = 0;
                message->resultMessage_[0] = 0xc397a;
            }
        } else {
            if (BaseActionStatus::meganteDamage_) {
                BaseActionStatus::meganteDamage_ = 0;
                message->resultMessage_[0] = 0xc397a;
                if (useActionParam->actionDefenceValue_ == 0) {
                    message->resultMessage_[0] = 0xc3c3a;
                }
            }
        }
    }
    if (useActionParam->actionIndex_ == 0x83) {
        if (useActionParam->actionDefenceValue_) {
            if (!useActionParam->actorCharacterStatus_->haveStatusInfo_.isManusaFailed()) {
                int mes = useActionParam->message_[0].getResultMessage(0);
                useActionParam->message_[0].resultMessage_[0] = 0xc3aea;
                useActionParam->message_[0].resultMessage_[1] = mes;
            }
        } else {
            if (!useActionParam->actorCharacterStatus_->haveStatusInfo_.isManusaFailed() &&
                !useActionParam->actorCharacterStatus_->haveStatusInfo_.isActionDefenceSuccess()) {
                useActionParam->message_[0].resultMessage_[0] = 0;
            }
        }
    }
    if (actionIndex == 0x20f && actor->haveStatusInfo_.isDeath()) {
        if (actor->characterType_ == PLAYER) {
            useActionParam->message_[0].resultMessage_[0] = 0xc3984;
        } else {
            useActionParam->message_[0].resultMessage_[0] = 0xc397c;
        }
    }
}
