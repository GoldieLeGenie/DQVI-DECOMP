#include "main/action/ActionTask.hpp"
#include "ov000/btl/BattleActorMacro.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/status/UseActionMacro.hpp"
#include "ov018/btl/BattleMonsterDraw2.hpp"

inline btl::BattleMonster& btl::BattleMonsterDraw2::getMonster(int index)
{
    return monsters_[index];
}


#pragma thumb on

void action::BattleBeforeMessage::initializeExt()
{
    btl::BattleActorMacro::setMacroActor(ActionFlow::useActionParam_->actorCharacterStatus_, 0);
    btl::BattleActorMacro::setMacroTarget(ActionFlow::useActionParam_->targetCharacterStatus_[0], 0, 0);
    status::UseActionMacro::setBeforeMacro(ActionFlow::useActionParam_->actorCharacterStatus_, ActionFlow::useActionParam_->actionIndex_);
    message_ = ActionFlow::actionMessage_->setBeforeMessage(*ActionFlow::useActionParam_);
    BattleAutoFeed::setAfterMessage();
}

void action::BattleBeforeMessage::terminateExt()
{
}

void action::BattleBeforeMessage::executeExt()
{
}

int action::BattleBeforeMessage::isEnd()
{
    if (!isMultipleAnimationEnd()) {
        return false;
    }
    if (message_) {
        if (BattleAutoFeed::isEndAfterMessage()) {
            return true;
        }
        return false;
    }
    return true;
}

bool action::BattleBeforeMessage::isMultipleAnimationEnd()
{
    status::CharacterStatus* actor = ActionFlow::useActionParam_->actorCharacterStatus_;
    if (actor->haveStatusInfo_.isActionMultipleAnimation()) {
        int index = actor->haveStatusInfo_.drawCtrlId_;
        if (index != -1) {
            if (btl::BattleMonsterDraw2::getSingleton().getMonster(index).monsterDraw_.currentAnimationIndex_ == 0 || btl::BattleMonsterDraw2::getSingleton().getMonster(index).monsterDraw_.currentAnimationIndex_ == 0xf) {
                actor->haveStatusInfo_.setActionMultipleAnimation(false);
            }
        }
        return false;
    }
    return true;
}
