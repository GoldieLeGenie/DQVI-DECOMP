#pragma thumb on
#include "main/status/PartyStatusMantan.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/UseAction.hpp"
#include "main/action/NormalActionFlowManager.hpp"

#pragma always_inline off

THUMB void status::PartyStatusMantanDestroy::initialize()
{
    useActionParam_.clear();
    enable_ = 0;
    if (isPoisonForMantan()) {
        enable_ = 1;
        if (!destroyPoisonForMantan()) {
            enable_ = 0;
        }
    }
}

THUMB int status::PartyStatusMantanDestroy::isEnd()
{
    if (!enable_) {
        return true;
    }
    if (!action::NormalActionFlowManager::getSingleton()->execute()) {
        initialize();
        if (!enable_) {
            return true;
        }
    }
    return false;
}

THUMB bool status::PartyStatusMantanDestroy::isEnable()
{
    initialize();
    if (enable_) {
        return true;
    }
    return false;
}

THUMB bool status::PartyStatusMantanDestroy::isPoisonForMantan()
{
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (!g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath()) {
            if (g_Party.getPlayerStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_DOKU)) {
                return true;
            }
            if (g_Party.getPlayerStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MOUDOKU)) {
                return true;
            }
        }
    }
    return false;
}

THUMB bool status::PartyStatusMantanDestroy::destroyPoisonForMantan()
{
    HaveAction::setTownMode();
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    for (int i = count - 1; i >= 0; i--) {
        if (!g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath() &&
            g_Party.getPlayerStatus(i).haveStatusInfo_.haveAction_.isAction(0xb0)) {
            int mp = g_Party.getPlayerStatus(i).haveStatusInfo_.getJobUseMp(UseAction::getUseMp(0xb0));
            if (g_Party.getPlayerStatus(i).haveStatusInfo_.getMp() >= mp) {
                useActionParam_.actorCharacterStatus_ = &g_Party.getPlayerStatus(i);
                g_Party.getPlayerStatus(i).setActionCommand((SelectCommand)2, -1, 0xb0, 0);
                break;
            }
        }
    }
    if (useActionParam_.actorCharacterStatus_ == 0) {
        return false;
    }
    useActionParam_.setActionIndex(0xb0);
    for (int i = 0; i < count; i++) {
        if (!g_Party.getPlayerStatus(i).haveStatusInfo_.isDeath() &&
            (g_Party.getPlayerStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_DOKU) ||
             g_Party.getPlayerStatus(i).haveStatusInfo_.statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MOUDOKU))) {
            useActionParam_.targetCount_ = 1;
            useActionParam_.setTargetCharacterStatus(0, &g_Party.getPlayerStatus(i));
            break;
        }
    }
    action::NormalActionFlowManager::getSingleton()->setup(&useActionParam_);
    return true;
}
