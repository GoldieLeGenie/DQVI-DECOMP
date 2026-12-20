#pragma thumb on
#include "main/status/PartyStatusMantan.hpp"
#include "main/action/NormalActionFlowManager.hpp"
#include "main/menu/MenuAPI.hpp"

THUMB void status::PartyStatusMantanLinefeed::initialize()
{
    action::NormalMessage::setMessage((int)linefeedText_, 0, 0, 0);
}

THUMB int status::PartyStatusMantanLinefeed::isEnd()
{
    if (MenuAPI::isFinishMessage()) {
        return true;
    }
    return false;
}
