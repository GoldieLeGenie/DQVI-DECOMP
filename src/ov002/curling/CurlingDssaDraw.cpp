#pragma pool_strings on                         // the ROM keeps the two paths after the vtable, 4-aligned (padded below)
#pragma thumb on
#include "ov002/curling/CurlingDssaDraw.hpp"
#include "ov002/curling/CurlingCamera.hpp"
#include "main/dss/DisplayManager.hpp"

inline FileDataObject::FileDataObject()
{
}

inline FileDataObject::~FileDataObject()
{
}


namespace curling {

CurlingDssaDraw::CurlingDssaDraw()
{
}

CurlingDssaDraw::~CurlingDssaDraw()
{
}

void CurlingDssaDraw::setup(int type, CurlingEntityData* data)
{
    char path[0x80];
    dss::sprintf_s(path, sizeof(path), "data/chr/h%03d.tex.lz\0\0", type);
    textureData_.setup(path, 1, 0);
    TextureObject* texture = (TextureObject*)textureData_.getAddr();
    texture->loadToVram(1);
    dss::memcpy(&texture_, texture, 0x70);
    dss::sprintf_s(path, sizeof(path), "data/chr/h%03d.anm.lz\0\0", type);
    characterData_.setup(path, 1, 0);
    character_.setup(&texture_, &characterData_);
    character_.setCameraType(DSSAObjectWithCamera::Normal);
    character_.start(data->animation_, true);
    character_.pause(0);
    active_ = data->active_;
}

void CurlingDssaDraw::cleanup()
{
    character_.cleanup();
    texture_.freeVram();
    characterData_.cleanup();
    textureData_.cleanup();
}

void CurlingDssaDraw::exec(CurlingEntityData* data)
{
    if (active_ != 0) {
        if (data->animation_ != data->nextAnimation_) {
            character_.start(data->animation_, true);
            data->animation_ = data->nextAnimation_;
        }
        if (character_.isEnd()) {
            if (data->active_ != 0) {
                character_.start(data->nextAnimation_, true);
            } else {
                active_ = 0;
            }
            data->animationEnd_ = 1;
        } else {
            data->animationEnd_ = 0;
        }
        draw(data);
    } else {
        active_ = data->active_;
        data->collType_ = 0;
    }
}

void CurlingDssaDraw::draw(CurlingEntityData* data)
{
    DSSAObject::calcType_ = 0;
    int frame = getDisplayFrame();
    int screen = 1;
    if (frame & 1) {
        screen = 0;
    }
    dss::Camera* camera = CurlingCamera::getSingleton()->camera_.getCamera(screen);
    character_.setPosition(data->pos_);
    character_.pause(data->pause_);
    DSSAObjectWithCamera::setCamera(camera);
    character_.draw();
    DSSAObject::calcType_ = 1;
}

}

#pragma thumb off
void DSSAObjectWithCamera::setCamera(dss::Camera* camera)
{
    camera_ = camera;
}
#pragma thumb on

namespace curling {

bool CurlingDssaDraw::isAvailable()
{
    if (textureData_.getAddr() == 0) {
        return true;
    }
    return false;
}

}
