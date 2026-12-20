// ActionExecMessage, after execActionResultMessage (which is not matched yet: build/wip)
#include "main/status/ActionExecMessage.hpp"
#include "main/status/ActionMessage.hpp"
#include "main/status/ActionMessageSplit.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/leveldata/ActionParam.hpp"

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

THUMB void status::ActionExecMessage::execActionAfterMessage(UseActionParam* useActionParam)
{
    int index = useActionParam->currentTarget_;
    if (useActionParam->actionIndex_ == 0x12a || useActionParam->actionIndex_ == 0x150 || useActionParam->actionIndex_ == 0x1f6) {
        return;
    }
    if (index + 1 == useActionParam->targetCount_) {
        int message = dq6::level::ActionParam::getRecord(useActionParam->actionIndex_)->endMes;
        if (message) {
            UseActionMessage& useActionMessage = useActionParam->message_[index];
            if (useActionMessage.addMessage_[0]) {
                useActionMessage.addMessage_[1] = message;
            } else {
                useActionMessage.addMessage_[0] = message;
            }
        }
    }
    setSplitMessage(useActionParam, index);
}

THUMB void status::ActionExecMessage::execActionStartMessage(UseActionParam* useActionParam)
{
}

THUMB void status::ActionExecMessage::execActionFinishMessage(UseActionParam* useActionParam)
{
    int index = useActionParam->currentTarget_;
    ActionMessageSplit::useActionParam_ = useActionParam;
    ActionMessageSplit::setSplitMessageForFinish(useActionParam->actorCharacterStatus_, useActionParam->targetCharacterStatus_[index],
                                              useActionParam->actionIndex_);
}

THUMB void status::ActionExecMessage::execActionResultMessageOverWrite(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    int index = useActionParam->currentTarget_;
    CharacterStatus* target = useActionParam->targetCharacterStatus_[index];
    if (!target) {
        return;
    }
    StatusChange& statusChange = target->haveStatusInfo_.statusChange_;
    int type = dq6::level::ActionParam::getRecord(actionIndex)->typeID;
    if (!statusChange.setupAction_) {
        return;
    }
    int message;
    if (statusChange.againAction_) {
        if (useActionParam->targetResult_[index]) {
            if (statusChange.againType_) {
                message = statusChange.getAgainEnableMessage((dq6::level::ActionParam::ACTIONTYPE)statusChange.againType_);
            } else {
                message = statusChange.getAgainEnableMessage((dq6::level::ActionParam::ACTIONTYPE)type);
            }
        } else {
            if (statusChange.againType_) {
                message = statusChange.getAgainDisableMessage((dq6::level::ActionParam::ACTIONTYPE)statusChange.againType_);
            } else {
                message = statusChange.getAgainDisableMessage((dq6::level::ActionParam::ACTIONTYPE)type);
            }
        }
        if (message) {
            ActionMessageSetup::setResultMessage(useActionParam->message_[index], message, 0);
        }
    } else {
        message = 0;
        if (statusChange.againType_) {
            message = statusChange.getAgainEnableMessage((dq6::level::ActionParam::ACTIONTYPE)statusChange.againType_);
        } else if (!useActionParam->targetResult_[index]) {
            message = statusChange.getAgainDisableMessage((dq6::level::ActionParam::ACTIONTYPE)type);
        }
        if (message) {
            ActionMessageSetup::setResultMessage(useActionParam->message_[index], message, 0);
        }
    }
    statusChange.againAction_ = 0;
    statusChange.setupAction_ = 0;
}
