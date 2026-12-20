#include "ov001/town/TownSystem.hpp"
#include "ov001/town/TownImageMap.hpp"
#include "main/window/MapControl.hpp"

#pragma thumb on

twn::TownSystemDrawTownMap::TownSystemDrawTownMap()
{
}

twn::TownSystemDrawTownMap::~TownSystemDrawTownMap()
{
}

void twn::TownSystemDrawTownMap::initialize()
{
    TownImageMap* imageMap = TownImageMap::getSingleton();
    window::gMapControl.imageMap_ = imageMap;
    imageMap->setOverview();
    imageMap->calcTargetPos();
}

void twn::TownSystemDrawTownMap::terminate()
{
    TownImageMap::getSingleton()->exitFloor();
    TownImageMap::getSingleton()->cleanup();
}

void twn::TownSystemDrawTownMap::execute()
{
    TownImageMap::getSingleton()->execute();
    window::gMapControl.execute();
}

void twn::TownSystemDrawTownMap::draw()
{
    TownImageMap::getSingleton()->draw();
}
