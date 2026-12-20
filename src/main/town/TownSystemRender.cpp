#include "main/data/DataObject.hpp"
#include "ov001/town/TownSystem.hpp"

// DQ VI: the town render system is in main. The TU also holds the first copy of the LZDataObject destructor.
THUMB static void destroyLZDataObject()
{
    LZDataObject objects[2];
}

THUMB void twn::TownSystemRender::initialize()
{
    setup();
}

THUMB void twn::TownSystemRender::terminate()
{
    cleanup();
}

THUMB void twn::TownSystemRender::execute()
{
}

THUMB void twn::TownSystemRender::draw()
{
    drawAll();
}
