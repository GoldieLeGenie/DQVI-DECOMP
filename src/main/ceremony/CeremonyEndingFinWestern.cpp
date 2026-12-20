#pragma ipa file
#include "main/ceremony/CeremonyEndingFinWestern.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/RenderObject.hpp"
#include "main/dss/DisplayManager.hpp"

inline LZDataObject::LZDataObject()
{
}

THUMB CeremonyEndingFinWestern::CeremonyEndingFinWestern()
{
}

THUMB CeremonyEndingFinWestern::~CeremonyEndingFinWestern()
{
}

THUMB CeremonyEndingFinWestern* CeremonyEndingFinWestern::getSingleton()
{
    static CeremonyEndingFinWestern s_instance;
    return &s_instance;
}

THUMB void CeremonyEndingFinWestern::initialize()
{
    char path[0x80];

    frame_ = 0;
    dss::sprintf_s(path, sizeof(path), "data/ending/fin/fin_000.tex.lz");
    textureData_.setup(path, 0, 1);
    texture_ = (TextureObject*)textureData_.getAddr();
    texture_->loadToVram(1);
    sprite_.texture_ = texture_;
    sprite_.setPosition(0x48, 0x20);
    sprite_.setTexCoord(0, 0, 0x80, 0x60);
    sprite_.setSize(0x80, 0x60);
    sprite_.screens_ = 1;
    for (int i = 0; i < 0xb5; i++) {
        dss::sprintf_s(path, sizeof(path), "data/ending/fin/fin_%03d.tex.lz", i);
        frames_[i].setup(path, 0, 0);
    }
    enable_ = true;
}

THUMB void CeremonyEndingFinWestern::terminate()
{
    for (int i = 0; i < 0xb5; i++) {
        frames_[i].cleanup();
    }
    frameData_.cleanup();
    texture_->freeVram();
    textureData_.cleanup();
    g_CeremonySetting.endingEnd_ = 0;
}

THUMB void CeremonyEndingFinWestern::execute()
{
    animTheEnd();
}

THUMB void CeremonyEndingFinWestern::draw()
{
    RenderObject* sprite;

    setupOrtho2D();
    sprite = &sprite_;
    sprite->draw();
}

THUMB void CeremonyEndingFinWestern::animTheEnd()
{
    if (enable_ && (getDisplayFrame() & 1)) {
        if (frameData_.getAddr() != NULL) {
            frameData_.cleanup();
        }
        frameData_.setup(frames_[frame_].getAddr());
        frameData_.uncompress();
        frameAddr_ = frameData_.getAddr();
        dss::memcpy((void*)texture_->getTexData(),
                    (char*)frameAddr_ + ((TextureObject*)frameAddr_)->getTexData(), 0x1800);
        texture_->transferToVram(0);
        if (++frame_ == 0xb5) {
            enable_ = false;
            g_CeremonySetting.endingEnd_ = 1;
        }
    }
}
