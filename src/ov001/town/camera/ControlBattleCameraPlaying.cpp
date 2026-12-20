#pragma thumb on
#include "ov001/town/camera/ControlBattleCameraPlaying.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/leveldata/CameraFile.hpp"

inline dss::Fix32Vector3& cmn::CameraControl::getInitPosition() { return iniPosition_; }
inline dss::Vector3<short>& cmn::CameraControl::getInitAngle() { return iniAngle_; }

static inline char* getCameraFile(int index)
{
    return (char*)dq6::level::CameraFile::binary_.getRecord(index, dq6::level::CameraFile::addr_,
                                                           dq6::level::CameraFile::filename_,
                                                           dq6::level::CameraFile::loadSwitch_);
}

void twn::ControlBattleCameraPlaying::setup(int no)
{
    no_ = no;
    enable_ = 0;
}

void twn::ControlBattleCameraPlaying::setData(int no, dss::DualCamera* camera)
{
    enable_ = 1;
    char name[0x20];
    dss::strcpy_s(name, 0x20, getCameraFile(no));
    for (int i = 0; i < 4; i++) {
        if (control_[i].isEnable() == false) {
            control_[i].readCameraData(name, true);
            dss::Vector3<short>& now = camera->m_camera0.getAngle();
            dss::Vector3<short> angle(now.vx, now.vy, now.vz);
            control_[i].initCameraControl(camera->getPosition(0), angle);
            control_[i].wait_ = 0;
            return;
        }
    }
}

void twn::ControlBattleCameraPlaying::execute(dss::DualCamera* camera)
{
    if (enable_ != 0 && (getDisplayFrame() & 1)) {
        dss::Vector3<short> angleSum;
        dss::Fix32Vector3 posSum;
        for (int i = 0; i < 4; i++) {
            if (control_[i].isEnable()) {
                dss::Vector3<short> angle;
                dss::Fix32Vector3 pos;
                control_[i].calc(pos, angle);
                dss::Vector3<short>& ini = control_[i].getInitAngle();
                angle.vx -= ini.vx;
                angle.vy -= ini.vy;
                angle.vz -= ini.vz;
                pos -= control_[i].getInitPosition();
                angleSum.vx += angle.vx;
                angleSum.vy += angle.vy;
                angleSum.vz += angle.vz;
                posSum += pos;
            } else {
                control_[i].terminate();
            }
        }
        camera->m_camera0.setAngle(angleSum);
        camera->m_camera0.setPosition(posSum + basePos_);
        camera->m_camera0.calcRotXYZ();
    }
}

void twn::ControlBattleCameraPlaying::cleanup()
{
    no_ = -1;
}
