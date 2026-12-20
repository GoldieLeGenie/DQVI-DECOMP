#include "main/action/ActionTask.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/menu/MenuAPI.hpp"

#pragma thumb on

void action::NormalSpecialMessage::initializeExt()
{
    message_ = ActionFlow::actionMessage_->setSpecialMessage(*ActionFlow::useActionParam_, ActionFlow::useActionParam_->currentTarget_);
}

void action::NormalSpecialMessage::terminateExt()
{
}

void action::NormalSpecialMessage::executeExt()
{
}

int action::NormalSpecialMessage::isEnd()
{
    if (message_ == 0) {
        return true;
    }
    if (MenuAPI::isFinishMessage()) {
        return true;
    }
    return false;
}
