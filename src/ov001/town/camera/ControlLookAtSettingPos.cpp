#pragma thumb on
#include "ov001/town/camera/ControlLookAtSettingPos.hpp"

void twn::ControlLookAtSettingPos::setup(int no)
{
    no_ = no;
    isEnd_ = 1;
}

void twn::ControlLookAtSettingPos::setMoveFrame(const dss::Fix32Vector3& start, const dss::Fix32Vector3& target, int frame)
{
    isEnd_ = 0;
    move_.setActionMove(start, target);
    move_.setMoveFrame(frame);
}

void twn::ControlLookAtSettingPos::execute(dss::DualCamera* camera)
{
    if (isEnd_ != 1) {
        dss::Fix32Vector3 target = camera->m_camera0.getTarget();
        move_.execMove(target);
        camera->m_camera0.setTarget(target);
        if (move_.moveUpdate() == true) {
            isEnd_ = 1;
        }
    }
}

void twn::ControlLookAtSettingPos::cleanup()
{
    no_ = -1;
}

int twn::ControlLookAtSettingPos::isEndNo()
{
    if (isEnd_ == 1) {
        return no_;
    }
    return -1;
}
