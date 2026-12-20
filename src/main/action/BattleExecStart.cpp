#include "main/action/BattleActionFlow.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/UseActionParam.hpp"
#include "ov000/btl/BattleActorMacro.hpp"

#pragma thumb on

void action::BattleExecStart::initialize()
{
    status::BaseAction::startMessage(ActionFlow::useActionParam_);
    btl::BattleActorMacro::setStatusReleaseMacro(*ActionFlow::useActionParam_);
    message_ = ActionFlow::actionMessage_->setStartMessage(*ActionFlow::useActionParam_);
}

void action::BattleExecStart::terminate()
{
}

int action::BattleExecStart::isEnd()
{
    if (message_ == 0) {
        return true;
    }
    if (BattleAutoFeed::isEndMessage()) {
        return true;
    }
    return false;
}
