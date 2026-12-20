#include "main/cmn/PlayerAction.hpp"

THUMB cmn::PlayerAction::PlayerAction()
{
}

THUMB cmn::PlayerAction::~PlayerAction()
{
}

THUMB void cmn::PlayerAction::initialize()
{
    ActionBase::padInput_ = 0;
    for (int i = 0; i < ACTION_MAX; i++) {
        actions_[i] = 0;
    }
}

THUMB void cmn::PlayerAction::inputPad(int dir)
{
    padInput_ = 1;
    dirInput_ = dir << 13;
}

THUMB void cmn::PlayerAction::inputClear()
{
    padInput_ = 0;
}

THUMB void cmn::PlayerAction::actionRegist(int index, ActionBase* action)
{
    actions_[index] = action;
}

// DQ VI: where the separated party members were left (written by town::TownPartyDraw)
int g_SeparatedPartyMapId;                      // map of the separated party
short g_SeparatedPartyDir[5];                   // directions of the separated members
dss::Fix32Vector3 g_SeparatedPartyPos[5];       // positions of the separated members
