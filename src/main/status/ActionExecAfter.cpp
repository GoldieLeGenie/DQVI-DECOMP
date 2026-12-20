#include "main/status/ActionExecAfter.hpp"
#include "main/status/ActionMessage.hpp"
#include "main/status/BaseHaveItem.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/UseActionParam.hpp"

inline status::UseActionMessage& status::UseActionParam::getUseActionMessage(int index)
{
    return message_[index];
}

THUMB bool status::ActionExecAfter::execAfterOne(UseActionParam* useActionParam)
{
    int actionIndex = useActionParam->actionIndex_;
    if ((actionIndex == 0x12a || actionIndex == 0x150) && useActionParam->unknown658_ && useActionParam->actorCharacterStatus_->haveStatusInfo_.isPrayRingBreak()) {
        if (useActionParam->useBaseHaveItem_) {
            useActionParam->useBaseHaveItem_->del(useActionParam->actorCharacterStatus_->selectIndex_);
        } else {
            useActionParam->actorCharacterStatus_->haveStatusInfo_.execThrow(useActionParam->actorCharacterStatus_->sortIndex_);
        }
        ActionMessageSetup::setAddMessage(useActionParam->message_[0], ActionMessageSetup::getFinishMessage(actionIndex), 0);
    }
    if (actionIndex == 0x1f6) {
        bool result = false;
        int count = useActionParam->targetCount_;
        if (count - 1 == useActionParam->currentTarget_) {
            for (int i = 0; i < count; i++) {
                if (useActionParam->targetResult_[i]) {
                    result = true;
                }
            }
            if (!result) {
                ActionMessageSetup::setAddMessage(useActionParam->message_[count - 1], ActionMessageSetup::getFinishMessage(actionIndex), 0);
            }
        }
    }
    return true;
}

THUMB bool status::ActionExecAfter::execAfter(UseActionParam* useActionParam, int flag)
{
    int actionIndex = useActionParam->actionIndex_;
    if (useActionParam->actorCharacterStatus_) {
        useActionParam->actorCharacterStatus_->haveStatusInfo_.setTsukon1(false);
        useActionParam->actorCharacterStatus_->haveStatusInfo_.setTsukon2(false);
    }
    if (actionIndex == 0x15b) {
        int count = useActionParam->targetCount_;
        bool result = false;
        for (int i = 0; i < count; i++) {
            if (useActionParam->targetResult_[i]) {
                result = true;
            }
        }
        if (!result) {
            for (int i = 0; i < count; i++) {
                UseActionMessage& message = useActionParam->message_[i];
                message.execMessage_[0] = 0xc4196;
                message.resultMessage_[0] = 0;
            }
        } else {
            for (int i = 0; i < count; i++) {
                UseActionMessage* messages = useActionParam->message_;
                UseActionMessage& message = messages[i];
                message.resultMessage_[0] = 0;
                messages->execMessage_[0] = 0;
                messages->resultMessage_[0] = 0xc4193;
                if (message.getResultMessage(0) == 0xc4196) {
                    message.resultMessage_[0] = 0;
                }
            }
        }
    }
    if (!flag) {
        return true;
    }
    if (actionIndex == 0xae) {
        int count = useActionParam->targetCount_;
        for (int i = 0; i < count; i++) {
            if (useActionParam->targetResult_[i]) {
                useActionParam->unknown658_ = 1;
            }
        }
        for (int i = 0; i < count; i++) {
            if (useActionParam->unknown658_) {
                useActionParam->message_[i].resultMessage_[0] = 0xc41e7;
            } else {
                useActionParam->message_[0].resultMessage_[0] = 0xc412e;
                useActionParam->message_[i].resultMessage_[0] = 0;
            }
        }
    }
    return true;
}
