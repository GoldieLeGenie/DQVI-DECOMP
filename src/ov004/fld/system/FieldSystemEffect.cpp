#include "ov004/fld/FieldSystem.hpp"
#include "ov004/fld/FieldEffect.hpp"

#pragma thumb on

fld::FieldSystemEffect::FieldSystemEffect()
{
}

fld::FieldSystemEffect::~FieldSystemEffect()
{
}

void fld::FieldSystemEffect::initialize()
{
    FieldEffectManager::getSingleton().initialize();
}

void fld::FieldSystemEffect::terminate()
{
    FieldEffectManager::getSingleton().terminate();
}

void fld::FieldSystemEffect::execute()
{
    FieldEffectManager::getSingleton().execute();
}

void fld::FieldSystemEffect::draw()
{
    FieldEffectManager::getSingleton().draw();
}
