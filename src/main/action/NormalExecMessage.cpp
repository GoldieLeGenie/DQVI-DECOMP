#include "main/action/ActionTask.hpp"
#include "ov000/btl/BattleActorMacro.hpp"
#include "main/action/NormalActionFlowManager.hpp"
#include "main/btl/BattleAutoFeed.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/menu/MenuAPI.hpp"
#include "main/status/ExtraAction.hpp"
#include "main/status/StageAttribute.hpp"
#include "ov000/btl/BattleActorSound.hpp"

inline dq6::level::ActionParam* dq6::level::ActionParam::getRecord(int index) { return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }


#pragma thumb on

void action::NormalExecMessage::initializeExt()
{
    btl::BattleActorMacro::setExecMacro(*ActionFlow::useActionParam_);
    message_ = ActionFlow::actionMessage_->setExecMessage(*ActionFlow::useActionParam_);
    if (ActionFlow::useActionParam_->unknown650_ != 0) {
        int success = dq6::level::ActionParam::getRecord(ActionFlow::useActionParam_->actionIndex_)->playerSuccess;
        if (NormalMessage::openMenuOnce_ == 0 && success != 0) {
            BattleAutoFeed::setDisableCursor(0);
        }
    }
    int done;
    int actionIndex = ActionFlow::useActionParam_->actionIndex_;
    dq6::level::ActionParam* record = dq6::level::ActionParam::getRecord(actionIndex);
    done = false;
    int failed = record->playerFailed;
    if (actionIndex == 0xb3 || actionIndex == 0x159 || actionIndex == 0x14d) {
        if (!status::g_StageAttribute.isRula() && !status::g_StageAttribute.isRulaDisable()) {
            done = true;
        }
        if (status::isExecRula()) {
            done = true;
        }
    }
    if (actionIndex == 0xb4 && status::isExecRiremito()) {
        done = true;
    }
    if (actionIndex == 0xbf && status::isExecKuchibue()) {
        done = true;
    }
    if (actionIndex == 0xb9 && status::isExecRemilama()) {
        done = true;
    }
    if (actionIndex == 0xbe && status::isExecShinobiashi()) {
        done = true;
    }
    if (actionIndex == 0x172 && status::isExecMarmaidHarp()) {
        BattleAutoFeed::setDisableCursor(1);
        done = true;
    }
    if (actionIndex != 0xb1 && !done && ActionFlow::useActionParam_->unknown650_ != 0 && failed != 0) {
        BattleAutoFeed::setDisableCursor(0);
    }
    btl::BattleActorSound::playActionStartSound(*ActionFlow::useActionParam_);
    MenuAPI::suspendMessageKeyInput(0);
    ActionFlow::actionFlowState_ = 1;
    started_ = 1;
}

void action::NormalExecMessage::terminateExt()
{
}

void action::NormalExecMessage::executeExt()
{
}

int action::NormalExecMessage::isEnd()
{
    if (started_ == 0) {
        ActionFlow::actionFlowState_ = 0;
    } else {
        started_ = 0;
    }
    if (result_ == 0) {
        return true;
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
