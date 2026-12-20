#include "ov001/town/TownStageEffectManager.hpp"
#include "main/dss/Archive.hpp"
#include "main/dss/DisplayManager.hpp"

#pragma thumb on

inline LZDataObject::LZDataObject()
{
}

inline DSSAObject2D::DSSAObject2D()
{
}

inline DSSAObject2D::~DSSAObject2D()
{
}

twn::TownStageSprite::TownStageSprite()
{
}

twn::TownStageSprite::~TownStageSprite()
{
}

void twn::TownStageSprite::setup()
{
}

void twn::TownStageSprite::load(void* texture, DataObject& archive, int index)
{
    if (object_.isEnable()) {
        object_.cleanup();
    }
    object_.setup(getArchiveFile(archive.getAddr(), index));
    object_.setTexture(texture);
    object_.setPosition(dss::Fix32Vector3(0, 0, 0x400));
    object_.start(0);
}

void twn::TownStageSprite::release()
{
    if (object_.isEnable()) {
        object_.cleanup();
    }
}

void twn::TownStageSprite::cleanup()
{
    release();
}

void twn::TownStageSprite::draw()
{
    if (object_.isEnable() && !object_.isPause()) {
        if (getDisplayFrame() & 1) {
            object_.setPosition(dss::Fix32Vector3(0, 0, 0x400));
            object_.draw();
            object_.execute();
        } else {
            object_.setPosition(dss::Fix32Vector3(0, 0x100, 0x400));
            object_.draw();
            object_.execute();
        }
    }
}

int twn::TownStageSprite::isEnd()
{
    if (object_.isEnable()) {
        int end = object_.isEnd();
        if (end) {
            object_.pause(1);
        }
        return end;
    }
    return true;
}
