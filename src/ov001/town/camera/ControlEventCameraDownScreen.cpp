#pragma thumb on
#include "ov001/town/camera/ControlEventCameraDownScreen.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov001/town/TownActionCalculate.hpp"

inline void twn::TownStageManager::setCameraNo(int no, int idx)
{
    stage_.drawCount_[idx] = 0;
    stage_.m_fld.SetCameraNo(no, idx);
}

void twn::ControlEventCameraDownScreen::setup(int no)
{
    no_ = no;
    isEnd_ = 0;
}

void twn::ControlEventCameraDownScreen::execute(dss::DualCamera* camera)
{
    TownStageManager* stage = TownStageManager::getSingleton();
    if (stage->stage_.isCameraAnimEnd(0) == 1) {
        stage->setCameraNo(0, 0);
        isEnd_ = 1;
        return;
    }
    dss::Camera& cam = camera->m_camera0;
    dss::Fix32Vector3 target;
    dss::Fix32Vector3 pos;
    target.vx.value = stage->stage_.m_fld.m_x32_camera_tag[0].x;
    target.vy.value = stage->stage_.m_fld.m_x32_camera_tag[0].y;
    target.vz.value = stage->stage_.m_fld.m_x32_camera_tag[0].z;
    pos.vx.value = stage->stage_.m_fld.m_x32_camera_pos[0].x;
    pos.vy.value = stage->stage_.m_fld.m_x32_camera_pos[0].y;
    pos.vz.value = stage->stage_.m_fld.m_x32_camera_pos[0].z;
    cam.setTarget(target);
    cam.setPosition(pos);
    cam.m_up.vx.value = stage->stage_.m_fld.m_x32_camera_vec[0].x;
    cam.m_up.vy.value = stage->stage_.m_fld.m_x32_camera_vec[0].y;
    cam.m_up.vz.value = stage->stage_.m_fld.m_x32_camera_vec[0].z;
    dss::Vector3<short> angle;
    dss::Fix32Vector3 dir = cam.getPosition() - cam.getTarget();
    dss::Fix32Vector3 flat = dir;
    flat.vy = 0L;
    flat.vx = flat.length();
    flat.vz = dir.vy;
    TownActionCalculate::getIdxByVec(angle.vy, dir);
    TownActionCalculate::getIdxByVec(angle.vx, flat);
    angle.vx = dss::abs<short>(angle.vx) * -1;
    cam.setAngle(angle);
    dss::Fix32Vector3 look = cam.getTarget() - cam.getPosition();
    cam.setDistance(look.length());
    look.normalize();
    cam.m_direction = look;
}

void twn::ControlEventCameraDownScreen::cleanup()
{
    no_ = -1;
}
