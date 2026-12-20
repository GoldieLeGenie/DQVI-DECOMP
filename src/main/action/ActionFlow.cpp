#include "main/action/ActionTask.hpp"

action::ActionMessage* action::ActionFlow::actionMessage_;
int action::ActionFlow::actionFlowUpdate_;
int action::ActionFlow::actionFlowState_;
status::UseActionParam* action::ActionFlow::useActionParam_;

#pragma thumb on

action::ActionFlow::ActionFlow()
{
}

action::ActionFlow::~ActionFlow()
{
}

void action::ActionFlow::setUseActionParam(status::UseActionParam* useActionParam)
{
    useActionParam_ = useActionParam;
}

status::UseActionParam* action::ActionFlow::getUseActionParam()
{
    return useActionParam_;
}

void action::ActionFlow::setActionMessage(ActionMessage* actionMessage)
{
    actionMessage_ = actionMessage;
}
