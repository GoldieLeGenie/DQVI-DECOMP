#include "main/action/ActionTask.hpp"
#include "ov000/btl/BattleActorAnimation.hpp"
#include "ov000/btl/BattleActorEffect.hpp"
#include "ov000/btl/BattleActorMacro.hpp"
#include "ov000/btl/BattleMessage.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/UseActionParam.hpp"


#pragma thumb on

void action::BattleResultMessage::initializeExt()
{
    int target = ActionFlow::useActionParam_->currentTarget_;
    if (ActionFlow::useActionParam_->targetCharacterStatus_[target] != NULL && ActionFlow::useActionParam_->targetCharacterStatus_[target]->haveStatusInfo_.isMosyasRelease()) {
        btl::BattleActorAnimation::setMosyasReverse(ActionFlow::useActionParam_->targetCharacterStatus_[target]);
    }
    btl::BattleActorMacro::setSpecialMacro(*ActionFlow::useActionParam_, target);
    message_ = ActionFlow::actionMessage_->setResultMessage(*ActionFlow::useActionParam_, target);
    BattleAutoFeed::setResultMessage();
    btl::BattleMessage::setShakeMessage(*ActionFlow::useActionParam_, target);
    btl::BattleActorAnimation::setResultAnimation(*ActionFlow::useActionParam_, target);
    if (!ActionFlow::useActionParam_->actorCharacterStatus_->haveStatusInfo_.isStatusChangeRelease()) {
        btl::BattleActorEffect::setResultEffect(*ActionFlow::useActionParam_, target);
    }
    btl::BattleActorEffect::setResultBothEffect(*ActionFlow::useActionParam_, target);
    if (ActionFlow::useActionParam_->actorCharacterStatus_->haveStatusInfo_.isZaoraruFailed()) {
        if ((ActionFlow::useActionParam_->actionIndex_ == 0x38 || ActionFlow::useActionParam_->actionIndex_ == 0x11b) && ActionFlow::useActionParam_->targetCharacterStatus_[target]->characterType_ == MONSTER) {
            wait_ = 0x46;
            return;
        }
    }
    wait_ = 0;
}

void action::BattleResultMessage::terminateExt()
{
}

void action::BattleResultMessage::executeExt()
{
}

int action::BattleResultMessage::isEnd()
{
    if ((BattleAutoFeed::isEndResultMessage() || message_ == 0) && wait_ < 0) {
        return true;
    }
    wait_--;
    return false;
}
