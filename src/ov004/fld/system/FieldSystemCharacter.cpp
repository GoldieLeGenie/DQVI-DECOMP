#include "ov004/fld/FieldSystem.hpp"
#include "main/cmn/ControlChangeColor.hpp"
#include "ov004/fld/FieldCharacterManager.hpp"

#pragma thumb on

void fld::FieldSystemCharacter::initialize()
{
    cmn::g_ControlChangeColor.initialize();
    FieldCharacterManager::getSingleton()->initialize();
}

void fld::FieldSystemCharacter::terminate()
{
    FieldCharacterManager::getSingleton()->terminate();
}

void fld::FieldSystemCharacter::execute()
{
    FieldCharacterManager::getSingleton()->execute();
}

void fld::FieldSystemCharacter::draw()
{
    FieldCharacterManager::getSingleton()->draw();
}
