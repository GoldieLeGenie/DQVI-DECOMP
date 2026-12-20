#pragma ipa file
#include "ov004/fld/FieldRegionMap.hpp"
#include "main/status/StageInfo.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"

#pragma thumb on

fld::FieldRegionMap::FieldRegionMap()
{
}

fld::FieldRegionMap::~FieldRegionMap()
{
}

void fld::FieldRegionMap::setup(const char* mapPath, const char* veilPath, int mapIndex)
{
    char path[0x80];

    dss::sprintf_s(path, sizeof(path), "data/field/2d/point_s.tex");
    playerMarker_.loadFile(path, 0);
    playerMarker_.setSubScreen();
    playerMarker_.setPolygonID(0x34);
    playerMarker_.setTexCoords(0, 0, 0x10, 0x10);
    playerMarker_.setDepth(0xa);
    playerMarker_.setAlpha(0);
    playerMarker_.setEnabled(1);
    dss::sprintf_s(path, sizeof(path), mapPath);
    mapSprite_.loadFile(path, 0);
    mapSprite_.setSubScreen();
    mapSprite_.setPolygonID(0x3e);
    mapSprite_.setDepth(0);
    dss::sprintf_s(path, sizeof(path), veilPath);
    veilSprite_.loadFile(path, 0);
    veilSprite_.setSubScreen();
    veilSprite_.setPolygonID(0x3e);
    veilSprite_.setDepth(8);
    mapSprite_.setAlpha(0);
    veilSprite_.setAlpha(0);
    mapSprite_.freeVram();
    veilSprite_.freeVram();
    playerMarker_.freeVram();
    symbolSprite_.setSubScreen();
    symbolSprite_.setPolygonID(0x3e);
    symbolSprite_.setDepth(4);
    symbolSprite_.setAlpha(0);
    symbolSprite_.setSize(3, 3);
    world_ = mapIndex;
    load();
    loaded_ = 1;
}

void fld::FieldRegionMap::cleanup()
{
    if (loaded_) {
        playerMarker_.unload();
        mapSprite_.unload();
        veilSprite_.unload();
    }
}

void fld::FieldRegionMap::draw()
{
    drawVeilMap();
    mapSprite_.draw();
    symbolDraw(world_);
    playerMarker_.draw();
}

void fld::FieldRegionMap::drawVeilMap()
{
    mapSprite_.setSubScreen();
    mapSprite_.setDepth(0);
    mapSprite_.setTexCoords(0, 0, 0x30, 0xc0);
    mapSprite_.setPosition(0, 0);
    mapSprite_.setSize(0x30, 0xc0);
    mapSprite_.draw();

    mapSprite_.setSubScreen();
    mapSprite_.setDepth(0);
    mapSprite_.setTexCoords(0xd0, 0, 0x100, 0xc0);
    mapSprite_.setPosition(0xd0, 0);
    mapSprite_.setSize(0x30, 0xc0);
    mapSprite_.draw();

    mapSprite_.setSubScreen();
    mapSprite_.setDepth(0);
    mapSprite_.setTexCoords(0x30, 0, 0xd0, 0x10);
    mapSprite_.setPosition(0x30, 0);
    mapSprite_.setSize(0xa0, 0x10);
    mapSprite_.draw();

    mapSprite_.setSubScreen();
    mapSprite_.setDepth(0);
    mapSprite_.setTexCoords(0x30, 0xb0, 0xd0, 0xc0);
    mapSprite_.setPosition(0x30, 0xb0);
    mapSprite_.setSize(0xa0, 0x10);
    mapSprite_.draw();

    for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {
            veilDraw(x, y, status::g_StageInfo.getMapVeil(x, y, world_));
        }
    }
}

void fld::FieldRegionMap::veilDraw(int x, int y, int veil)
{
    if (veil) {
        veilSprite_.setSubScreen();
        veilSprite_.setDepth(8);
        veilSprite_.setTexCoords(x * 0x28 + 0x30, y * 0x28 + 0x10, (x + 1) * 0x28 + 0x30, (y + 1) * 0x28 + 0x10);
        veilSprite_.setPosition(x * 0x28 + 0x30, y * 0x28 + 0x10);
        veilSprite_.setSize(0x28, 0x28);
        veilSprite_.draw();
    }
    mapSprite_.setSubScreen();
    mapSprite_.setDepth(0);
    mapSprite_.setTexCoords(x * 0x28 + 0x30, y * 0x28 + 0x10, (x + 1) * 0x28 + 0x30, (y + 1) * 0x28 + 0x10);
    mapSprite_.setPosition(x * 0x28 + 0x30, y * 0x28 + 0x10);
    mapSprite_.setSize(0x28, 0x28);
    mapSprite_.draw();
}

void fld::FieldRegionMap::load()
{
    playerMarker_.allocVram();
    playerMarker_.transferToVram();
    mapSprite_.allocVram();
    mapSprite_.transferToVram();
    veilSprite_.allocVram();
    veilSprite_.transferToVram();
}

void fld::FieldRegionMap::clear()
{
    mapSprite_.freeVram();
    playerMarker_.freeVram();
    veilSprite_.freeVram();
}

void fld::FieldRegionMap::setAlpha(unsigned char alpha)
{
    veilSprite_.setAlpha(alpha);
    mapSprite_.setAlpha(alpha);
    playerMarker_.setAlpha(alpha);
    symbolSprite_.setAlpha(alpha);
}

void fld::FieldRegionMap::playerMapPosition()
{
    dss::Fix32Vector3 playerPos = FieldPlayerManager::getSingleton().getPosition();
    dss::Vector2<int> pos = convertMapPos(playerPos.vx.value, playerPos.vy.value);
    playerMarker_.setSize(0x10, 0x10);
    playerMarker_.setPosition(pos.vx, pos.vy - 0x10);
}

dss::Vector2<int> fld::FieldRegionMap::convertMapPos(int x, int y)
{
    dss::Vector2<int> pos;
    pos.vx = (x - 0x400000) / 0x6666 + 0x30;
    pos.vy = (y - 0x400000) / 0x6666 + 0x10;
    return pos;
}
