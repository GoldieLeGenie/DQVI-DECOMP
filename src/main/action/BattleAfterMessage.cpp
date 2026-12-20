#include "main/action/ActionTask.hpp"
#include "ov000/btl/BattleActorMacro.hpp"
#include "ov000/btl/BattleEffectManager.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/UseActionParam.hpp"


#pragma thumb on

void action::BattleAfterMessage::initializeExt()
{
    int target = ActionFlow::useActionParam_->currentTarget_;
    btl::BattleActorMacro::setAddMacro(*ActionFlow::useActionParam_, target);
    message_ = ActionFlow::actionMessage_->setAfterMessage(*ActionFlow::useActionParam_, target);
    if (ActionFlow::useActionParam_->targetCharacterStatus_[target] == NULL) {
        return;
    }
}

void action::BattleAfterMessage::terminateExt()
{
}

void action::BattleAfterMessage::executeExt()
{
    status::CharacterStatus* actor = ActionFlow::useActionParam_->actorCharacterStatus_;
    if (actor != NULL && actor->haveStatusInfo_.isMonsterChange()) {
        if (btl::BattleEffectManager::getSingleton()->isAllEnd()) {
            return;
        }
    }
}

int action::BattleAfterMessage::isEnd()
{
    if (message_) {
        if (BattleAutoFeed::isEndAfterMessage()) {
            return true;
        }
        return false;
    }
    return true;
}
