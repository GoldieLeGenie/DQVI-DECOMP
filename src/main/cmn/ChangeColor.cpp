#include "main/cmn/ChangeColor.hpp"

#pragma thumb on

void cmn::ChangeColor::initialize()
{
    frame_ = -1;
    state_ = -1;
    step_.set(0, 0, 0);
    rgb_.set(0, 0, 0);
}

void cmn::ChangeColor::setChangeRGB(dss::Fix32Vector3& rgb, int frame)
{
    step_ = (rgb - rgb_) / frame;
    frame_ = frame;
}

bool cmn::ChangeColor::isEndChangeRGB()
{
    if (frame_ <= -1) {
        frame_ = -1;
        state_ = -1;
        return true;
    }
    return false;
}

void cmn::ChangeColor::getNextRGB(dss::Fix32Vector3& rgb)
{
    if (frame_ >= 0) {
        rgb_ += step_;
        rgb = rgb_;
    }
    frame_--;
}
