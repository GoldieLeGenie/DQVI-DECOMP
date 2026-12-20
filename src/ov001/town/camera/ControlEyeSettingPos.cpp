#pragma thumb on
#include "ov001/town/camera/ControlEyeSettingPos.hpp"
#include "ov001/town/TownActionCalculate.hpp"

void twn::ControlEyeSettingPos::setup(int no)
{
    no_ = no;
    isEnd_ = 1;
}

void twn::ControlEyeSettingPos::execute(dss::DualCamera* camera)
{
    if (isEnd_ != 1) {
        dss::Fix32Vector3 pos = camera->m_camera0.getPosition();
        move_.execMove(pos);
        if (move_.moveUpdate() == true) {
            isEnd_ = 1;
        }
        camera->m_camera0.setPosition(pos);
        TownActionCalculate::angleCalc(camera);
    }
}

void twn::ControlEyeSettingPos::setData(dss::Fix32Vector3& start, dss::Fix32Vector3& target, int frame)
{
    move_.setAddMove(start, target, frame);
    isEnd_ = 0;
}

void twn::ControlEyeSettingPos::cleanup()
{
    no_ = -1;
}

int twn::ControlEyeSettingPos::isEndNo()
{
    if (isEnd_ == 1) {
        return no_;
    }
    return -1;
}
