#include "main/action/ActionTask.hpp"
#include "ov000/btl/BattleActorMacro.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/UseActionParam.hpp"


#pragma thumb on

void action::BattleExecFinish::initialize()
{
    int actionIndex = ActionFlow::useActionParam_->actionIndex_;
    if (actionIndex == 0x1a9 || actionIndex == 0x12c || actionIndex == 0x20f) {
        return;
    }
    status::BaseAction::finishMessage(ActionFlow::useActionParam_);
    result_ = status::BaseAction::finishMessage2(ActionFlow::useActionParam_);
    btl::BattleActorMacro::setStatusReleaseMacro(*ActionFlow::useActionParam_);
    ActionFlow::actionMessage_->setFinishMessage(*ActionFlow::useActionParam_);
}

void action::BattleExecFinish::terminate()
{
}

int action::BattleExecFinish::isEnd()
{
    if (result_ == 0) {
        return true;
    }
    if (BattleAutoFeed::isEndMessage()) {
        result_ = status::BaseAction::finishMessage2(ActionFlow::useActionParam_);
        if (result_) {
            btl::BattleActorMacro::setStatusReleaseMacro(*ActionFlow::useActionParam_);
            result_ = ActionFlow::actionMessage_->setFinishMessage(*ActionFlow::useActionParam_);
        }
        if (result_ == 0) {
            return true;
        }
    }
    return false;
}
