#include "main/action/ActionTask.hpp"
#include "ov000/btl/BattleActorAnimation.hpp"
#include "ov000/btl/BattleActorEffect.hpp"
#include "ov000/btl/BattleActorMacro.hpp"
#include "ov000/btl/BattleEffectManager.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/UseActionParam.hpp"
#include "ov000/btl/BattleActorSound.hpp"
#include "ov018/btl/BattleMonsterDraw2.hpp"


#pragma thumb on

void action::BattleExecMessage::initializeExt()
{
    btl::BattleActorMacro::setExecMacro(*ActionFlow::useActionParam_);
    message_ = ActionFlow::actionMessage_->setExecMessage(*ActionFlow::useActionParam_);
    BattleAutoFeed::setExecuteMessage();
    wait_ = 0;
    btl::BattleActorAnimation::setExecAnimation(*ActionFlow::useActionParam_);
    btl::BattleActorAnimation::gattaiSlimeStart(ActionFlow::useActionParam_->actorCharacterStatus_, ActionFlow::useActionParam_->actionIndex_);
    btl::BattleActorEffect::setExecEffect(*ActionFlow::useActionParam_);
    if (checkCommonExec(*ActionFlow::useActionParam_)) {
        btl::BattleActorSound::playActionStartSound(*ActionFlow::useActionParam_);
        if (ActionFlow::useActionParam_->actionIndex_ == 0xcb) {
            wait_ = 1;
        }
    }
}

void action::BattleExecMessage::terminateExt()
{
}

void action::BattleExecMessage::executeExt()
{
    btl::BattleEffectManager::getSingleton()->isEndWait();
    if (ActionFlow::useActionParam_->actionIndex_ == 0xcb && btl::BattleMonsterDraw2::getSingleton().isAppearKingSlime2()) {
        btl::BattleActorAnimation::gattaiSlime(ActionFlow::useActionParam_->actorCharacterStatus_, ActionFlow::useActionParam_->actionIndex_);
        wait_ = 0;
    }
}

int action::BattleExecMessage::isEnd()
{
    if (result_ == 0) {
        return true;
    }
    if (wait_) {
        return false;
    }
    if ((BattleAutoFeed::isEndExecuteMessage() || message_ == 0) && btl::BattleEffectManager::getSingleton()->isEndWait()) {
        return true;
    }
    return false;
}

bool action::BattleExecMessage::checkCommonExec(status::UseActionParam& useActionParam)
{
    status::CharacterStatus* actor = useActionParam.actorCharacterStatus_;
    if (actor->haveStatusInfo_.isStatusChangeRelease()) {
        return false;
    }
    if (actor->haveStatusInfo_.isDeath() && actor->haveStatusInfo_.isSelfImmolation() == true) {
        return true;
    }
    actor->haveStatusInfo_.statusChange_.isEnable((dq6::level::ActionParam::ACTIONTYPE)0x16);
    if (!actor->haveStatusInfo_.isActionEnableForMacro()) {
        return false;
    }
    if (actor->haveStatusInfo_.statusChange_.isEnable((dq6::level::ActionParam::ACTIONTYPE)0x23) == true) {
        return false;
    }
    return true;
}
