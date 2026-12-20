#include "main/action/ActionTask.hpp"
#include "ov000/btl/BattleActorMacro.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/UseActionParam.hpp"
#include "ov000/btl/BattleActorSound.hpp"


#pragma thumb on

void action::BattleSpecialMessage::initializeExt()
{
    int target = ActionFlow::useActionParam_->currentTarget_;
    btl::BattleActorMacro::setResultMacro(*ActionFlow::useActionParam_, target);
    message_ = ActionFlow::actionMessage_->setSpecialMessage(*ActionFlow::useActionParam_, target);
    count_ = 0;
    BattleAutoFeed::setExecuteMessage();
}

void action::BattleSpecialMessage::terminateExt()
{
}

void action::BattleSpecialMessage::executeExt()
{
    if (++count_ == 4) {
        btl::BattleActorSound::playCriticalSound(*ActionFlow::useActionParam_);
    }
}

int action::BattleSpecialMessage::isEnd()
{
    if (BattleAutoFeed::isEndExecuteMessage() || message_ == 0) {
        return true;
    }
    return false;
}
