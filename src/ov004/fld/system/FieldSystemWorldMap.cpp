#include "ov004/fld/FieldSystem.hpp"

#pragma thumb on

fld::FieldSystemWorldMap::FieldSystemWorldMap()
{
}

fld::FieldSystemWorldMap::~FieldSystemWorldMap()
{
}

void fld::FieldSystemWorldMap::initialize()
{
    imageMap.setup(&FieldSystem::getSingleton()->render_);
}

void fld::FieldSystemWorldMap::terminate()
{
    imageMap.cleanup();
}

void fld::FieldSystemWorldMap::execute()
{
    imageMap.execute();
}

void fld::FieldSystemWorldMap::draw()
{
    imageMap.draw();
}

void fld::FieldSystemWorldMap::openAreaMap()
{
    imageMap.open();
}

void fld::FieldSystemWorldMap::closeAreaMap()
{
    imageMap.close();
}

bool fld::FieldSystemWorldMap::isAreaMapOpen()
{
    return imageMap.isOpen();
}

bool fld::FieldSystemWorldMap::isAreaMapClose()
{
    return imageMap.isClose();
}
