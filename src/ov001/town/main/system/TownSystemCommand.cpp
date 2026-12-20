#include "ov001/town/TownSystem.hpp"

#pragma thumb on

inline void args::CommandObjectManager::setCommandState(int state)
{
    state_ = state;
}

twn::TownSystemCommand::TownSystemCommand()
{
}

twn::TownSystemCommand::~TownSystemCommand()
{
}

void twn::TownSystemCommand::initialize()
{
    commandObjectManager_.initialize();
    commandObjectManager_.enRegister(townCommandScreenEffect_, 0);
    commandObjectManager_.enRegister(townMessageCommand_, 4);
    commandObjectManager_.enRegister(townMenuCommand_, 25);
    commandObjectManager_.enRegister(townMapDrawCommand_, 26);
    commandObjectManager_.enRegister(townMaterielMenuCommand, 13);
    commandObjectManager_.enRegister(townPlayerMoveCommand_, 15);
    commandObjectManager_.enRegister(townNormalCommand_, 29);
    commandObjectManager_.enRegister(townCommandEncount_, 21);
    commandObjectManager_.enRegister(townShopListDrawCommand, 27);
    commandObjectManager_.enRegister(townCommandButtonTalk_, 22);
    commandObjectManager_.enRegister(townCommandButtonSearch_, 23);
    commandObjectManager_.enRegister(townCommandPartChange_, 1);
    commandObjectManager_.enRegister(townCommandMenuSearch_, 12);
    commandObjectManager_.enRegister(townCommandMenuTalk_, 11);
    commandObjectManager_.enRegister(townCommandEvent_, 17);
    commandObjectManager_.enRegister(townCommandPartyTalk_, 28);
    commandObjectManager_.enRegister(townCommandWalkCount_, 20);
    commandObjectManager_.enRegister(townCommandLink_, 16);
    commandObjectManager_.enRegister(townCommandBookingMaterielMenu_, 10);
    commandObjectManager_.enRegister(townCommandCurseSpotLight_, 8);
    commandObjectManager_.enRegister(townCommandBookingTownMenu_, 9);
    commandObjectManager_.enRegister(townCommandComebackChurch_, 7);
    commandObjectManager_.enRegister(townCommandRestartGame_, 6);
    commandObjectManager_.enRegister(townPlayerLockCommand_, 19);
    commandObjectManager_.enRegister(townCommandPlayerAction_, 24);
    commandObjectManager_.enRegister(townCommandTravelDoor_, 2);
    commandObjectManager_.enRegister(townCommandRiremito_, 3);
    commandObjectManager_.enRegister(townCommandWellLinkEffect_, 5);
    commandObjectManager_.enRegister(townCommandPlayerActionEncount_, 14);
    commandObjectManager_.setCommandState(29);
    args::GameSystemManager& manager = args::GameSystemManager::getSingleton();
    manager.setExclusion(3, true);
    manager.setExclusion(1, true);
    manager.setExclusion(6, false);
    manager.setExclusion(4, false);
    manager.setExclusion(5, false);
    manager.setExclusion(20, false);
    manager.setExclusion(18, true);
    manager.setExclusion(8, true);
    manager.setExclusion(9, true);
    manager.setExclusion(11, true);
    manager.setExclusion(13, true);
    manager.setExclusion(12, true);
    manager.setExclusion(17, true);
    manager.setExclusion(20, false);
    manager.setExclusion(7, false);
    manager.setExclusion(19, false);
}

void twn::TownSystemCommand::terminate()
{
}

void twn::TownSystemCommand::execute()
{
    commandObjectManager_.execute();
}

void twn::TownSystemCommand::draw()
{
}
