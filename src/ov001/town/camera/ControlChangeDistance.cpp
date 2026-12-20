#pragma thumb on
#include "ov001/town/camera/ControlChangeDistance.hpp"

void twn::ControlChangeDistance::setup(int no)
{
    no_ = no;
    counter_ = 0;
    frame_ = 0;
    isEnd_ = 0;
}

void twn::ControlChangeDistance::setData(int frame, dss::Fix32 start, dss::Fix32 end)
{
    start_ = start;
    end_ = end;
    frame_ = frame;
}

void twn::ControlChangeDistance::execute(dss::DualCamera* camera)
{
    if (isEnd_ != 1) {
        if (counter_ > frame_) {
            isEnd_ = 1;
        }
        camera->m_camera0.setDistance((start_ * (frame_ - counter_) + end_ * counter_) / frame_);
        counter_++;
    }
}

void twn::ControlChangeDistance::cleanup()
{
    no_ = -1;
}

int twn::ControlChangeDistance::isEndNo()
{
    if (isEnd_ == 1) {
        return no_;
    }
    return -1;
}
