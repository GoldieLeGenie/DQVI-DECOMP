#include "ov004/fld/FieldSystem.hpp"
#include "main/dss/GameSystemManager.hpp"
#include "main/window/ScreenEffectManager.hpp"

#pragma thumb on

fld::FieldSystemScreenEffect::FieldSystemScreenEffect()
{
}

fld::FieldSystemScreenEffect::~FieldSystemScreenEffect()
{
}

void fld::FieldSystemScreenEffect::initialize()
{
    window::gScreenEffect.initialize();
}

void fld::FieldSystemScreenEffect::terminate()
{
    window::gScreenEffect.terminate();
}

void fld::FieldSystemScreenEffect::execute()
{
    window::gScreenEffect.execute();
}

void fld::FieldSystemScreenEffect::draw()
{
    if (window::gScreenEffect.isActivate()) {
        args::GameSystemManager& manager = args::GameSystemManager::getSingleton();
        manager.setDrawExclusion(6, false);
        manager.setDrawExclusion(8, false);
        manager.setDrawExclusion(12, false);
        manager.setDrawExclusion(1, false);
    }
    window::gScreenEffect.draw();
}
