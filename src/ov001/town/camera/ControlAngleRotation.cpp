#pragma thumb on
#include "ov001/town/camera/ControlAngleRotation.hpp"

void twn::ControlAngleRotation::setup(int no)
{
    no_ = no;
    isEnd_ = 1;
}

void twn::ControlAngleRotation::setFrameRot(const dss::Vector3<short>& now, const dss::Vector3<short>& target, int frame)
{
    isEnd_ = 0;
    move_.setActionRot(now, target);
    move_.setRotFrame(frame, 0);
    if (now.vx == target.vx && now.vz == target.vz && frame != 0 && dss::abs<short>(move_.getRotIdx().vy) < 100) {
        move_.setRotSpeedY(100);
    }
}

void twn::ControlAngleRotation::execute(dss::DualCamera* camera)
{
    if (isEnd_ != 1) {
        dss::Vector3<short>& now = camera->m_camera0.getAngle();
        dss::Vector3<short> angle(now.vx, now.vy, now.vz);
        move_.execRot(angle);
        camera->m_camera0.setAngle(angle);
        if (move_.rotUpdate() == true) {
            isEnd_ = 1;
        }
    }
}

void twn::ControlAngleRotation::cleanup()
{
    no_ = -1;
}

int twn::ControlAngleRotation::isEndNo()
{
    if (isEnd_ == 1) {
        return no_;
    }
    return -1;
}

