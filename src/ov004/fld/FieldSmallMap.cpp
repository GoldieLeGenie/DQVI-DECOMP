#pragma ipa file
#include "ov004/fld/FieldSmallMap.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"

#pragma thumb on

fld::FieldSmallMap::FieldSmallMap()
{
}

fld::FieldSmallMap::~FieldSmallMap()
{
}

void fld::FieldSmallMap::setup(const char* mapPath, const char* veilPath, int mapIndex)
{
    char path[0x80];

    dss::sprintf_s(path, sizeof(path), "data/field/2d/point_s.tex");
    playerMarker_.loadFile(path, 0);
    playerMarker_.setSubScreen();
    playerMarker_.setPolygonID(0x34);
    playerMarker_.setDepth(0xa);
    playerMarker_.setAlpha(0);
    playerMarker_.setEnabled(1);
    playerMarker_.setTexCoords(0, 0, 0x10, 0x10);
    playerMarker_.setSize(0x10, 0x10);
    playerMarker_.freeVram();
    GlobalMap::setup(mapPath, veilPath, mapIndex);
    load();
}

void fld::FieldSmallMap::cleanup()
{
    if (loaded_) {
        playerMarker_.unload();
        GlobalMap::cleanup();
    }
}

void fld::FieldSmallMap::playerMapPosition()
{
    dss::Fix32Vector3 playerPos = FieldPlayerManager::getSingleton().getPosition();
    dss::Vector2<int> pos = convertMapPos(playerPos.vx.value, playerPos.vy.value);
    playerMarker_.setPosition(pos.vx, pos.vy - 0xe);
}

void fld::FieldSmallMap::setAlpha(unsigned char alpha)
{
    playerMarker_.setAlpha(alpha);
    GlobalMap::setAlpha(alpha);
}

void fld::FieldSmallMap::draw()
{
    GlobalMap::draw();
    playerMarker_.setColor(0x1f, 0x1f, 0x1f);
    playerMarker_.draw();
}

void fld::FieldSmallMap::load()
{
    playerMarker_.allocVram();
    playerMarker_.transferToVram();
    GlobalMap::load();
}

void fld::FieldSmallMap::clear()
{
    GlobalMap::clear();
    playerMarker_.freeVram();
}
