#include "ov001/town/TownSystem.hpp"
#include "ov001/town/TownCharacterManager.hpp"
#include "ov001/town/TownMoveReserve.hpp"
#include "ov001/town/TownUpAndDown.hpp"
#include "main/cmn/ControlChangeColor.hpp"

#pragma thumb on

twn::TownSystemCharacter::TownSystemCharacter()
{
}

twn::TownSystemCharacter::~TownSystemCharacter()
{
}

void twn::TownSystemCharacter::initialize()
{
    cmn::g_ControlChangeColor.initialize();
    g_TownUpAndDown.initialize();
    g_TownMoveReserve.initialize();
    TownCharacterManager::getSingleton()->initialize();
}

void twn::TownSystemCharacter::terminate()
{
    TownCharacterManager::getSingleton()->terminate();
    g_TownUpAndDown.terminate();
}

void twn::TownSystemCharacter::execute()
{
    TownCharacterManager::getSingleton()->execute();
}

void twn::TownSystemCharacter::draw()
{
    TownCharacterManager::getSingleton()->draw();
}
