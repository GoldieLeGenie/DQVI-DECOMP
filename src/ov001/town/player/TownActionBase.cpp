#pragma ipa file
#include "ov001/town/player/TownActionBase.hpp"

#pragma thumb on

twn::TownPartyAction* twn::TownActionBase::party_;
twn::TownPartyDraw* twn::TownActionBase::partyDraw_;

void twn::TownActionBase::setPartyAction(TownPartyAction& party)
{
    party_ = &party;
}

void twn::TownActionBase::setPartyDraw(TownPartyDraw& partyDraw)
{
    partyDraw_ = &partyDraw;
}
