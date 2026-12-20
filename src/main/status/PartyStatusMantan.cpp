#pragma thumb on
#include "main/status/PartyStatusMantan.hpp"
#include "main/status/UseActionMessage.hpp"
#include "main/action/NormalActionFlowManager.hpp"


THUMB inline status::PartyStatusMantan::PartyStatusMantan()
{
}

THUMB void status::PartyStatusMantan::initialize_user()
{
    resister(0, &destroy_);
    resister(1, &recovery_);
    resister(2, &linefeed_);
    action::NormalMessage::setOpenMenuOnce(true);
}

THUMB void status::PartyStatusMantan::terminate_user()
{
    action::NormalMessage::setOpenMenuOnce(false);
}

// getSingleton is an inline function: its code and its statics are weak, each in its own section (the instance is
// then addressed through its own symbol, not through the guard). Unreferenced, this function is dead-stripped; it only
// makes the compiler emit the out-of-line copy here.
#pragma inline_depth(2)
THUMB inline status::PartyStatusMantan* status::PartyStatusMantan::getSingleton()
{
    static PartyStatusMantan s_instance;
    return &s_instance;
}

void* PartyStatusMantan_getSingletonRef()
{
    return (void*)&status::PartyStatusMantan::getSingleton;
}

THUMB inline status::PartyStatusMantan::~PartyStatusMantan()
{
}

THUMB bool status::PartyStatusMantan::isEnable()
{
    if (destroy_.isEnable() != false) {
        return true;
    }
    if (recovery_.isEnable() != false) {
        return true;
    }
    return false;
}

THUMB bool status::PartyStatusMantan::isUpdate()
{
    if (action::NormalMessage::messageExec_) {
        action::NormalMessage::messageExec_ = 0;
        return true;
    }
    return false;
}
