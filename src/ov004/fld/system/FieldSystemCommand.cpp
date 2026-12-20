#include "ov004/fld/FieldSystem.hpp"

#pragma thumb on

inline void args::CommandObjectManager::setCommandState(int state)
{
    state_ = state;
}

fld::FieldSystemCommand::FieldSystemCommand()
{
}

fld::FieldSystemCommand::~FieldSystemCommand()
{
}

void fld::FieldSystemCommand::initialize()
{
    commandObjectManager_.initialize();
    commandObjectManager_.enRegister(fieldCommandScreenEffect_, CScreenEffectPriority);
    commandObjectManager_.enRegister(fieldCommandEncount_, CEncountPriority);
    commandObjectManager_.enRegister(fieldCommandPartChange_, CPartChangePriority);
    commandObjectManager_.enRegister(fieldCommandMessage_, CMessagePriority);
    commandObjectManager_.enRegister(fieldCommandPlayer_, CPlayerPriority);
    commandObjectManager_.enRegister(fieldCommandEvent_, CEventPriority);
    commandObjectManager_.enRegister(fieldCommandMaterielMenu_, CMaterielMenuPriority);
    commandObjectManager_.enRegister(fieldCommandMenu_, CMenuPriority);
    commandObjectManager_.enRegister(fieldCommandBookingMaterielMenu_, CBookingMaterielMenuPriority);
    commandObjectManager_.enRegister(rieldCommandPartyTalk_, CPartyTalkPriority);
    commandObjectManager_.enRegister(fieldCommandNormal_, CNormalPriority);
    commandObjectManager_.enRegister(fieldCommandMenuSearch_, CMenuSearchPriority);
    commandObjectManager_.enRegister(fieldCommandButtonSearch_, CButtonSearch);
    commandObjectManager_.enRegister(fieldCommandWalkCount_, CWalkCountPriority);
    commandObjectManager_.enRegister(fieldCommandAreaMap_, CButtonAreaMap);
    commandObjectManager_.enRegister(fieldCommandVehicle_, CFieldVehicle);
    commandObjectManager_.enRegister(fieldCommandBookingTownMenu_, CBookingTownMenuPriority);
    commandObjectManager_.enRegister(fieldCommandMapLink_, CMapLinkPriority);
    commandObjectManager_.enRegister(fieldCommandTravelDoor_, CTravelDoorPriority);
    commandObjectManager_.enRegister(fieldCommandEffectPegasus_, CEffectPegasusPriority);
    commandObjectManager_.setCommandState(CNormalPriority);
    args::GameSystemManager& manager = args::GameSystemManager::getSingleton();
    manager.setExclusion(1, true);
    manager.setExclusion(5, false);
    manager.setExclusion(4, false);
    manager.setExclusion(3, false);
    manager.setExclusion(6, false);
    manager.setExclusion(8, false);
    manager.setExclusion(11, false);
    manager.setExclusion(12, true);
}

void fld::FieldSystemCommand::terminate()
{
}

void fld::FieldSystemCommand::execute()
{
    commandObjectManager_.execute();
}

void fld::FieldSystemCommand::draw()
{
}
