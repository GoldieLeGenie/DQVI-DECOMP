#include "main/action/ActionTask.hpp"
#include "ov000/btl/BattleActorMacro.hpp"
#include "main/action/NormalActionFlowManager.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/menu/MenuAPI.hpp"
#include "ov000/btl/BattleActorSound.hpp"

inline dq6::level::ActionParam* dq6::level::ActionParam::getRecord(int index) { return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }


#pragma thumb on

void action::NormalResultMessage::initializeExt()
{
    int target = ActionFlow::useActionParam_->currentTarget_;
    btl::BattleActorMacro::setSpecialMacro(*ActionFlow::useActionParam_, target);
    message_ = ActionFlow::actionMessage_->setResultMessage(*ActionFlow::useActionParam_, target);
    if (ActionFlow::useActionParam_->unknown658_ != 0) {
        int success = dq6::level::ActionParam::getRecord(ActionFlow::useActionParam_->actionIndex_)->playerSuccess;
        if (ActionFlow::useActionParam_->actorCharacterStatus_->haveStatusInfo_.isPrayRingBreak()) {
            BattleAutoFeed::setDisableCursor(0);
        } else if (success == 0) {
            BattleAutoFeed::setDisableCursor(1);
        }
    } else {
        int actionIndex = ActionFlow::useActionParam_->actionIndex_;
        int failed = dq6::level::ActionParam::getRecord(actionIndex)->playerFailed;
        if (actionIndex != 0xb1 && failed != 0) {
            BattleAutoFeed::setDisableCursor(0);
        }
    }
    if (!ActionFlow::useActionParam_->actorCharacterStatus_->haveStatusInfo_.isPrayRingBreak()) {
        BattleAutoFeed::setDisableLastCursor(1);
    }
    btl::BattleActorSound::playActionResultSound(*ActionFlow::useActionParam_, target);
    ActionFlow::actionFlowState_ = 1;
    started_ = 1;
}

void action::NormalResultMessage::terminateExt()
{
}

void action::NormalResultMessage::executeExt()
{
}

int action::NormalResultMessage::isEnd()
{
    if (started_ == 0) {
        ActionFlow::actionFlowState_ = 0;
    } else {
        started_ = 0;
    }
    if (message_ == 0) {
        return true;
    }
    if (MenuAPI::isFinishMessageWindow()) {
        return true;
    }
    if (NormalMessage::openMenuOnce_ && MenuAPI::isFinishMessage()) {
        return true;
    }
    return false;
}
