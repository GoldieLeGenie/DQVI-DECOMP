#include "main/object/PaletteAnimationObject.hpp"
#include "main/dss/VramTransferManager.hpp"

unsigned short g_paletteAnimWork[256];

THUMB PaletteAnimation::PaletteAnimation()
{
    frame16_ = 0;
    frame256_ = 0;
}

THUMB void PaletteAnimation::setup(void* data)
{
    PaletteAnimationHeader* header = (PaletteAnimationHeader*)data;
    header_ = *header++;
    if (header_.mode_ == 0) {
        frame16_ = (PaletteFrame16*)header;
    } else {
        frame256_ = (PaletteFrame256*)header;
    }
}

THUMB int PaletteAnimation::getWait(int frame)
{
    if (header_.mode_ == 0) {
        return frame16_[frame].wait_;
    }
    return frame256_[frame].wait_;
}

THUMB unsigned short* PaletteAnimation::getColor(int frame)
{
    if (header_.mode_ == 0) {
        return frame16_[frame].color_;
    }
    return frame256_[frame].color_;
}

THUMB int PaletteAnimation::getColorCount()
{
    if (header_.mode_ == 0) {
        return 16;
    }
    return 256;
}

THUMB int PaletteAnimation::getFrameCount()
{
    return header_.frameCount_;
}

THUMB void PaletteAnimationObject::start()
{
    wait_ = 0;
    frame_ = 0;
    dss::memcpy(g_paletteAnimWork, anim_.getColor(frame_), anim_.getColorCount() * 2);
    g_VramTransferManager.transferToVram(1, g_paletteAnimWork, texture_->getPlttAddr(), texture_->getPlttSize(), 0);
}

THUMB void PaletteAnimationObject::execute()
{
    wait_++;
    if (wait_ < anim_.getWait(frame_)) {
        return;
    }
    wait_ = 0;
    frame_++;
    if (frame_ >= anim_.getFrameCount()) {
        frame_ = 0;
    }
    dss::memcpy(g_paletteAnimWork, anim_.getColor(frame_), anim_.getColorCount() * 2);
    g_VramTransferManager.transferToVram(1, g_paletteAnimWork, texture_->getPlttAddr(), texture_->getPlttSize(), 0);
}

THUMB void PaletteAnimationObject::startAt(int address, int size)
{
    wait_ = 0;
    frame_ = 0;
    dss::memcpy(g_paletteAnimWork, anim_.getColor(frame_), anim_.getColorCount() * 2);
    g_VramTransferManager.transferToVram(1, g_paletteAnimWork, address, size, 0);
}

THUMB void PaletteAnimationObject::executeOnceAt(int address, int size)
{
    wait_++;
    if (wait_ < anim_.getWait(frame_)) {
        return;
    }
    dss::memcpy(g_paletteAnimWork, anim_.getColor(frame_), anim_.getColorCount() * 2);
    g_VramTransferManager.transferToVram(1, g_paletteAnimWork, address, size, 0);
    wait_ = 0;
    frame_++;
}

THUMB int PaletteAnimationObject::isEnd()
{
    return frame_ >= anim_.getFrameCount();
}

THUMB void PaletteAnimationObject::cleanup()
{
    colorCount_ = 0;
    texture_ = 0;
}
