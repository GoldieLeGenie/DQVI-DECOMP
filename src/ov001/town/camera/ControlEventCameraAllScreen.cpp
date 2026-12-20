#pragma thumb on
#include "ov001/town/camera/ControlEventCameraAllScreen.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "main/dss/DisplayManager.hpp"

void twn::ControlEventCameraAllScreen::setup(int no)
{
    no_ = no;
}

void twn::ControlEventCameraAllScreen::execute(dss::DualCamera* camera)
{
    TownStageManager* stage = TownStageManager::getSingleton();
    int cameraNo0 = stage->stage_.m_fld.m_camera_no[0];
    int cameraNo1 = stage->stage_.m_fld.m_camera_no[1];
    camera->m_calcCamera1 = 0;
    if (cameraNo0 == 0 && cameraNo1 == 0) {
        camera->m_calcCamera1 = 1;
        isEnd_ = 1;
        return;
    }
    dss::Camera* screen;
    if ((getDisplayFrame() & 1) == 0) {
        screen = &camera->m_camera0;
    } else {
        screen = &camera->m_camera1;
    }
    int idx = getDisplayFrame() & 1;
    VecFx32& pos = stage->stage_.m_fld.m_x32_camera_pos[idx];
    screen->m_pos.vx.value = pos.x;
    screen->m_pos.vy.value = pos.y;
    screen->m_pos.vz.value = pos.z;
    VecFx32& up = stage->stage_.m_fld.m_x32_camera_vec[idx];
    screen->m_up.vx.value = up.x;
    screen->m_up.vy.value = up.y;
    screen->m_up.vz.value = up.z;
    VecFx32& target = stage->stage_.m_fld.m_x32_camera_tag[idx];
    screen->m_target_pos.vx.value = target.x;
    screen->m_target_pos.vy.value = target.y;
    screen->m_target_pos.vz.value = target.z;
}

void twn::ControlEventCameraAllScreen::cleanup()
{
    no_ = -1;
}

int twn::ControlEventCameraAllScreen::isEndNo()
{
    if (isEnd_ == 1) {
        return no_;
    }
    return -1;
}
