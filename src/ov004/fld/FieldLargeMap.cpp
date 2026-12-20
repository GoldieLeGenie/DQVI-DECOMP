#pragma ipa file
#include "ov004/fld/FieldImageMap.hpp"
#include "main/data/FileLoader.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/MainHeap.hpp"
#include "main/leveldata/LargeMapPatch.hpp"
#include "nitro/os.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"

#pragma thumb on

// offset of the player marker on the large map
static int s_markerOffsetY = 2;
static int s_markerOffsetX = -2;

fld::FieldLargeMap::FieldLargeMap()
{
}

fld::FieldLargeMap::~FieldLargeMap()
{
}

void fld::FieldLargeMap::setup(Render* render)
{
    render_ = render;
}

void fld::FieldLargeMap::cleanup()
{
    if (loaded_) {
        map_.detachRender();
        playerMarker_.detachRender();
        map_.unload();
        playerMarker_.unload();
        for (int i = 0; i < PATCH_MAX; i++) {
            patch_[i].cleanup();
        }
        loaded_ = 0;
    }
}

void fld::FieldLargeMap::setup(int world)
{
    char path[0x80];
    world_ = world;
    playerMarker_.setTexCoords(0, 0, 0x20, 0x20);
    if (world_ == 0) {
        dss::sprintf_s(path, sizeof(path), "data/field/large/ulargemap.tex");
    } else {
        dss::sprintf_s(path, sizeof(path), "data/field/large/dlargemap.tex");
    }
    map_.loadFile(path, 0);
    map_.attachRender(render_);
    map_.setSubScreen();
    map_.setPolygonID(0x3e);
    map_.setDepth(0x10);
    map_.setAlpha(0);
    dss::sprintf_s(path, sizeof(path), "data/field/2d/point.tex");
    playerMarker_.loadFile(path, 0);
    playerMarker_.attachRender(render_);
    playerMarker_.setSubScreen();
    playerMarker_.setPolygonID(0x34);
    playerMarker_.setDepth(0x18);
    playerMarker_.setAlpha(0);
    playerMarker_.setEnabled(1);
    playerMarker_.freeVram();
    map_.freeVram();
    setupPatch();
    buildPlayerMap();
    loaded_ = 1;
}

void fld::FieldLargeMap::setupPatch()
{
    int world;
    if (world_ != 0) {
        world = 1;
    } else {
        world = 0;
    }
    int count = 0;
    for (unsigned int i = 0; i < dq6::level::LargeMapPatch::binary_.record_; i++) {
        dq6::level::LargeMapPatch* record = dq6::level::LargeMapPatch::getRecord(i);
        if (world == record->getWorld()) {
            patch_[count].setup(record->flag, record->x, record->y, record->getWidth(), record->getHeight(), record->name);
            count++;
        }
    }
}

int fld::FieldLargeMap::loadEventBlock(int x, int y, void* buffer)
{
    for (int i = 0; i < PATCH_MAX; i++) {
        if (patch_[i].isEnable() && patch_[i].load(x, y, buffer) == 1) {
            return 1;
        }
    }
    return 0;
}

void fld::FieldLargeMap::buildMapTexture(int x, int y)
{
    char path[0x80];
    char* src[8];
    void* buffer[8];
    if (world_ == 0) {
        dss::sprintf_s(path, sizeof(path), "data/field/large/ulargemap.bin");
    } else {
        dss::sprintf_s(path, sizeof(path), "data/field/large/dlargemap.bin");
    }
    char* dst = (char*)map_.getTextureData();
    for (int i = 0; i < 8; i++) {
        buffer[i] = allocAppHeap(&g_MainHeap, 0x400, 0x20);
    }
    int bx;
    int by;
    for (int j = 0; j < 6; j++) {
        by = y + j;
        if (by < 0) {
            by += 0x20;
        }
        if (by >= 0x20) {
            by -= 0x20;
        }
        for (int i = 0; i < 8; i++) {
            bx = x + i;
            if (bx < 0) {
                bx += 0x20;
            }
            if (bx >= 0x20) {
                bx -= 0x20;
            }
            dss::g_File.readSize_ = 0x400;
            if (loadEventBlock(bx, by, buffer[i]) == 0) {
                dss::g_File.readOffset_ = (bx << 10) + (by << 15);
                dss::g_File.loadToBuffer(path, buffer[i], 0);
            }
            src[i] = (char*)buffer[i];
        }
        for (int k = 0; k < 0x20; k++) {
            for (int i = 0; i < 8; i++) {
                dss::memcpy(dst, src[i], 0x20);
                dst += 0x20;
                src[i] += 0x20;
            }
        }
    }
    DC_CleanAll();
    for (int i = 0; i < 8; i++) {
        freeAppHeap(&g_MainHeap, buffer[i]);
    }
}

void fld::FieldLargeMap::buildPlayerMap()
{
    dss::Fix32Vector3 pos = FieldPlayerManager::getSingleton().getPosition();
    int x = (pos.vx.value + 0x40000) / 0x80000 - 4;
    int y = (pos.vy.value + 0x40000) / 0x80000 - 3;
    buildMapTexture(x, y);
    OS_Wait();
    map_.allocVram();
    map_.transferToVram();
    int px = pos.vx.value - (x << 19);
    int py = pos.vy.value - (y << 19);
    px /= 0x4000;
    py /= 0x4000;
    playerMarker_.allocVram();
    playerMarker_.transferToVram();
    playerMarker_.setSize(0x20, 0x20);
    playerMarker_.setPosition(px + s_markerOffsetX, s_markerOffsetY + (py - 0x20));
    markerX_ = px;
    markerY_ = py;
}

void fld::FieldLargeMap::setAlpha(unsigned char alpha)
{
    map_.setAlpha(alpha);
    playerMarker_.setAlpha(alpha);
}

void fld::FieldLargeMap::updatePlayerMarker()
{
    playerMarker_.setPosition(markerX_ + s_markerOffsetX, s_markerOffsetY + (markerY_ - 0x20));
}
