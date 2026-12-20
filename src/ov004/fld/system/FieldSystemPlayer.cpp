#include "ov004/fld/FieldSystem.hpp"
#include "main/window/NormalControl.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"

#pragma thumb on

fld::FieldSystemPlayer::FieldSystemPlayer()
{
}

fld::FieldSystemPlayer::~FieldSystemPlayer()
{
}

void fld::FieldSystemPlayer::initialize()
{
    FieldPlayerManager::getSingleton().initialize();
    FieldPlayerManager::getSingleton().setup();
}

void fld::FieldSystemPlayer::terminate()
{
    FieldPlayerManager::getSingleton().cleanup();
    FieldPlayerManager::getSingleton().terminate();
}

void fld::FieldSystemPlayer::execute()
{
    window::gNormalControl.execute();
    FieldPlayerManager::getSingleton().execute();
}

void fld::FieldSystemPlayer::draw()
{
    FieldPlayerManager::getSingleton().draw();
}
