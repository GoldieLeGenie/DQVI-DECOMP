#pragma ipa file
#include "main/action/NormalActionFlowManager.hpp"
#include "main/status/ActionCheckEnable.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/HaveAction.hpp"
#include "main/status/UseActionParam.hpp"

status::UseActionParam* action::NormalActionFlowExecAll::useActionParam_;

#pragma thumb on

void action::NormalActionFlowExecAll::initialize_user()
{
    if (useActionParam_->targetCount_ == 0) {
        resister(0, &oneTask_[0]);
        return;
    }
    int actionIndex;
    bool enable = true;
    actionIndex = useActionParam_->actionIndex_;
    if (actionIndex == 0xae) {
        enable = status::ActionCheckEnable::checkTUJOJUMON_BEHOMARAA_174(useActionParam_);
    }
    if (actionIndex == 0xaf) {
        enable = status::ActionCheckEnable::checkTUJOJUMON_BEHOMAZUN_175(useActionParam_);
    }
    if (actionIndex == 0x15b) {
        enable = status::ActionCheckEnable::checkTSUUJOUSHIYOU_SEKAIJUNOSHIZUKU_347(useActionParam_);
    }
    if (!enable) {
        resister(0, &oneTask_[0]);
        return;
    }
    int count = useActionParam_->targetCount_;
    for (int i = 0; i < count; i++) {
        resister(i, &oneTask_[i]);
    }
}

void action::NormalActionFlowExecAll::terminate_user()
{
}

action::NormalActionFlowManager* action::NormalActionFlowManager::getSingleton()
{
    static NormalActionFlowManager m_singleton;
    return &m_singleton;
}

void action::NormalActionFlowManager::initialize_user()
{
    resister(0, &execAll_);
    status::HaveAction::setTownMode();
    ActionFlow::getUseActionParam()->setPreviousAction();
    ActionFlow::setActionMessage(&message_);
}

void action::NormalActionFlowManager::terminate_user()
{
    ActionFlow::getUseActionParam()->setPostAction();
}

void action::NormalActionFlowManager::setup(status::UseActionParam* useActionParam)
{
    ActionFlow::setUseActionParam(useActionParam);
    NormalActionFlowExecAll::useActionParam_ = useActionParam;
    useActionParam->setActionIndex(useActionParam->actorCharacterStatus_->haveMonsterAction_.actionIndex_);
}

int action::NormalActionFlowExecAll::isEnd()
{
    if (!SequentialTaskManager::execute()) {
        return true;
    }
    return false;
}
