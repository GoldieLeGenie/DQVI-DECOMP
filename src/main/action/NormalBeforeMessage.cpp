#include "main/action/ActionTask.hpp"
#include "ov000/btl/BattleActorMacro.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/menu/MenuAPI.hpp"
#include "main/status/UseActionMacro.hpp"


#pragma thumb on

void action::NormalBeforeMessage::initializeExt()
{
    btl::BattleActorMacro::setMacroActor(ActionFlow::useActionParam_->actorCharacterStatus_, 0);
    btl::BattleActorMacro::setMacroTarget(ActionFlow::useActionParam_->targetCharacterStatus_[0], 0, 0);
    status::UseActionMacro::setBeforeMacro(ActionFlow::useActionParam_->actorCharacterStatus_, ActionFlow::useActionParam_->actionIndex_);
    message_ = ActionFlow::actionMessage_->setBeforeMessage(*ActionFlow::useActionParam_);
}

void action::NormalBeforeMessage::terminateExt()
{
}

void action::NormalBeforeMessage::executeExt()
{
}

int action::NormalBeforeMessage::isEnd()
{
    if (message_ == 0) {
        return true;
    }
    if (MenuAPI::isFinishMessage()) {
        return true;
    }
    return false;
}
