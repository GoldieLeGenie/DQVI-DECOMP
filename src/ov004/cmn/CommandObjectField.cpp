#include "main/cmn/CommandObjectField.hpp"
#include "main/dss/GameSystemManager.hpp"

#pragma thumb on

void fld::CommandObjectDefineFieldSystem::setPartChange()
{
    allFalse();
    args::GameSystemManager& manager = args::GameSystemManager::getSingleton();
    manager.setExclusion(1, true);
    manager.setExclusion(2, true);
    manager.setExclusion(10, true);
    manager.setExclusion(12, true);
    manager.setExclusion(13, true);
}

void fld::CommandObjectDefineFieldSystem::setScreenEffect()
{
    allFalse();
    args::GameSystemManager& manager = args::GameSystemManager::getSingleton();
    manager.setExclusion(1, true);
    manager.setExclusion(2, true);
    manager.setExclusion(8, true);
    manager.setExclusion(10, true);
    manager.setExclusion(12, true);
    manager.setExclusion(13, true);
}

void fld::CommandObjectDefineFieldSystem::setMessage()
{
    allFalse();
    args::GameSystemManager& manager = args::GameSystemManager::getSingleton();
    manager.setExclusion(1, true);
    manager.setExclusion(3, true);
    manager.setExclusion(10, true);
    manager.setExclusion(12, true);
    manager.setExclusion(13, true);
}

void fld::CommandObjectDefineFieldSystem::setReturnNormalMenu()
{
    allFalse();
    args::GameSystemManager& manager = args::GameSystemManager::getSingleton();
    manager.setExclusion(1, true);
    manager.setExclusion(5, true);
    manager.setExclusion(10, true);
    manager.setExclusion(12, true);
    manager.setExclusion(13, true);
}

void fld::CommandObjectDefineFieldSystem::setReturnMaterielMenu()
{
    allFalse();
    args::GameSystemManager& manager = args::GameSystemManager::getSingleton();
    manager.setExclusion(1, true);
    manager.setExclusion(5, true);
    manager.setExclusion(10, true);
    manager.setExclusion(12, true);
    manager.setExclusion(13, true);
    manager.setExclusion(14, true);
}

void fld::CommandObjectDefineFieldSystem::setMenuSearchNone()
{
    allFalse();
    args::GameSystemManager& manager = args::GameSystemManager::getSingleton();
    manager.setExclusion(1, true);
    manager.setExclusion(10, true);
    manager.setExclusion(12, true);
    manager.setExclusion(13, true);
}

void fld::CommandObjectDefineFieldSystem::setMenuSearchScript()
{
    allFalse();
    args::GameSystemManager& manager = args::GameSystemManager::getSingleton();
    manager.setExclusion(1, true);
    manager.setExclusion(10, true);
    manager.setExclusion(11, true);
    manager.setExclusion(12, true);
    manager.setExclusion(13, true);
}

void fld::CommandObjectDefineFieldSystem::setMateriel()
{
    allFalse();
    args::GameSystemManager& manager = args::GameSystemManager::getSingleton();
    manager.setExclusion(1, true);
    manager.setExclusion(5, true);
    manager.setExclusion(10, true);
    manager.setExclusion(12, true);
    manager.setExclusion(13, true);
}

void fld::CommandObjectDefineFieldSystem::setPlayer()
{
    allFalse();
    args::GameSystemManager& manager = args::GameSystemManager::getSingleton();
    manager.setExclusion(1, true);
    manager.setExclusion(6, true);
    manager.setExclusion(8, true);
    manager.setExclusion(9, true);
    manager.setExclusion(10, true);
    manager.setExclusion(12, true);
    manager.setExclusion(13, true);
}

void fld::CommandObjectDefineFieldSystem::setScriptEvent()
{
    allFalse();
    args::GameSystemManager& manager = args::GameSystemManager::getSingleton();
    manager.setExclusion(1, true);
    manager.setExclusion(6, true);
    manager.setExclusion(8, true);
    manager.setExclusion(9, true);
    manager.setExclusion(10, true);
    manager.setExclusion(11, true);
    manager.setExclusion(12, true);
    manager.setExclusion(13, true);
}

void fld::CommandObjectDefineFieldSystem::setAreaMap()
{
    allFalse();
    args::GameSystemManager& manager = args::GameSystemManager::getSingleton();
    manager.setExclusion(1, true);
    manager.setExclusion(10, true);
    manager.setExclusion(12, true);
    manager.setExclusion(13, true);
}

void fld::CommandObjectDefineFieldSystem::setfieldVehicle()
{
    allFalse();
    args::GameSystemManager& manager = args::GameSystemManager::getSingleton();
    manager.setExclusion(1, true);
    manager.setExclusion(6, true);
    manager.setExclusion(8, true);
    manager.setExclusion(10, true);
    manager.setExclusion(12, true);
    manager.setExclusion(13, true);
}

void fld::CommandObjectDefineFieldSystem::setWalkCount()
{
    allFalse();
    args::GameSystemManager& manager = args::GameSystemManager::getSingleton();
    manager.setExclusion(1, true);
    manager.setExclusion(10, true);
    manager.setExclusion(12, true);
    manager.setExclusion(13, true);
}

void fld::CommandObjectDefineFieldSystem::setEncount()
{
    allFalse();
    args::GameSystemManager& manager = args::GameSystemManager::getSingleton();
    manager.setExclusion(1, true);
    manager.setExclusion(10, true);
    manager.setExclusion(12, true);
    manager.setExclusion(13, true);
}

void fld::CommandObjectDefineFieldSystem::setXmenu()
{
    allFalse();
    args::GameSystemManager& manager = args::GameSystemManager::getSingleton();
    manager.setExclusion(1, true);
    manager.setExclusion(5, true);
    manager.setExclusion(10, true);
    manager.setExclusion(12, true);
    manager.setExclusion(13, true);
}

void fld::CommandObjectDefineFieldSystem::setButtonSearch()
{
    allFalse();
    args::GameSystemManager& manager = args::GameSystemManager::getSingleton();
    manager.setExclusion(1, true);
    manager.setExclusion(10, true);
    manager.setExclusion(12, true);
    manager.setExclusion(13, true);
}

void fld::CommandObjectDefineFieldSystem::setPartyTalk()
{
    allFalse();
    args::GameSystemManager& manager = args::GameSystemManager::getSingleton();
    manager.setExclusion(1, true);
    manager.setExclusion(10, true);
    manager.setExclusion(12, true);
    manager.setExclusion(13, true);
}

void fld::CommandObjectDefineFieldSystem::setNormal()
{
    allFalse();
    args::GameSystemManager& manager = args::GameSystemManager::getSingleton();
    manager.setExclusion(1, true);
    manager.setExclusion(6, true);
    manager.setExclusion(8, true);
    manager.setExclusion(9, true);
    manager.setExclusion(10, true);
    manager.setExclusion(11, true);
    manager.setExclusion(12, true);
    manager.setExclusion(13, true);
}

void fld::CommandObjectDefineFieldSystem::setButtonSearchScript()
{
    allFalse();
    args::GameSystemManager& manager = args::GameSystemManager::getSingleton();
    manager.setExclusion(1, true);
    manager.setExclusion(10, true);
    manager.setExclusion(11, true);
    manager.setExclusion(12, true);
    manager.setExclusion(13, true);
}

void fld::CommandObjectDefineFieldSystem::setTravelDoor()
{
    allFalse();
    args::GameSystemManager& manager = args::GameSystemManager::getSingleton();
    manager.setExclusion(1, true);
    manager.setExclusion(2, true);
    manager.setExclusion(10, true);
    manager.setExclusion(12, true);
    manager.setExclusion(13, true);
}

void fld::CommandObjectDefineFieldSystem::setEffectPegasus()
{
    allFalse();
    args::GameSystemManager& manager = args::GameSystemManager::getSingleton();
    manager.setExclusion(1, true);
    manager.setExclusion(7, true);
    manager.setExclusion(8, true);
    manager.setExclusion(10, true);
}

void fld::CommandObjectDefineFieldSystem::allFalse()
{
    args::GameSystemManager& manager = args::GameSystemManager::getSingleton();
    manager.setExclusion(1, false);
    manager.setExclusion(2, false);
    manager.setExclusion(3, false);
    manager.setExclusion(5, false);
    manager.setExclusion(6, false);
    manager.setExclusion(7, false);
    manager.setExclusion(8, false);
    manager.setExclusion(9, false);
    manager.setExclusion(10, false);
    manager.setExclusion(11, false);
    manager.setExclusion(12, false);
    manager.setExclusion(13, false);
    manager.setExclusion(14, false);
}
