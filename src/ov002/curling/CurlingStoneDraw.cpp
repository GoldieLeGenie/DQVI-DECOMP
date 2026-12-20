#pragma pool_strings on                         // the ROM keeps the two paths after the vtable, 4-aligned (padded below)
#pragma thumb on
#include "ov002/curling/CurlingDssaDraw.hpp"
#include "ov002/curling/CurlingCourseState.hpp"
#include "main/sound/SoundManager.hpp"

inline FileDataObject::FileDataObject()
{
}

inline FileDataObject::~FileDataObject()
{
}

namespace curling {

CurlingStoneDraw::CurlingStoneDraw()
{
}

CurlingStoneDraw::~CurlingStoneDraw()
{
}

void CurlingStoneDraw::setup(int type, CurlingEntityData* data)
{
    CurlingDssaDraw::setup(type, data);
    char path[0x80];
    dss::sprintf_s(path, sizeof(path), "data/chr/h707.tex.lz\0\0\0");
    effectTextureData_.setup(path, 1, 0);
    TextureObject* texture = (TextureObject*)effectTextureData_.getAddr();
    texture->loadToVram(1);
    dss::memcpy(&effectTexture_, texture, 0x70);
    dss::sprintf_s(path, sizeof(path), "data/chr/h707.anm.lz\0\0\0");
    effectCharacterData_.setup(path, 1, 0);
    effect_.setup(&effectTexture_, &effectCharacterData_);
    effect_.setCameraType(DSSAObjectWithCamera::Normal);
    effect_.start(0, true);
}

void CurlingStoneDraw::cleanup()
{
    CurlingDssaDraw::cleanup();
    effect_.cleanup();
    effectTexture_.freeVram();
    effectCharacterData_.cleanup();
    effectTextureData_.cleanup();
}

void CurlingStoneDraw::exec(CurlingEntityData* data)
{
    CurlingDssaDraw::exec(data);
    data_ov002_02139458.launchFrameReached_ = 0;
    if (character_.currentAnimationIndex_ == 2) {
        if (character_.getCurrentFrame() == 0x3b) {
            data_ov002_02139458.launchFrameReached_ = 1;
        }
        character_.setSkipFrame(data->skipFrame_);
    }
    if (character_.currentAnimationIndex_ == 0xb && character_.isEnd()) {
        character_.start(0xb, true);
        character_.setCurrentFrame(0xb, character_.getMaxFrame() - 1);
    }
    if (character_.currentAnimationIndex_ == 3 || character_.currentAnimationIndex_ == 4 || character_.currentAnimationIndex_ == 5) {
        character_.setCameraType((DSSAObjectWithCamera::CameraType)2);
    } else {
        character_.setCameraType(DSSAObjectWithCamera::Normal);
    }
    if (data_ov002_02139458.falling_) {
        dss::Fix32Vector3 pos(data_ov002_02139458.pos_);
        pos.vy = dss::Fix32(data_ov002_021392c8.courseHeight_) + 0x19a;
        effect_.setPosition(pos);
        effect_.draw();
    }
    if (character_.currentAnimationIndex_ == 0xf && character_.getCurrentFrame() == 0x25) {
        SoundManager::playSe(0x15d, 0);
    }
}

}
