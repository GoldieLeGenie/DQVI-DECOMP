#pragma ipa file
#include "ov000/btl/BattleCamera.hpp"
#include "main/cmn/CameraControl.hpp"
#include "main/leveldata/CameraFile.hpp"

#pragma thumb on

inline unsigned int ExcelBinaryData::getRecordCount() { return record_; }

// DQ VI: the camera records are file names
static inline unsigned int getCameraFileCount()
{
    return dq6::level::CameraFile::binary_.getRecordCount();
}

static inline char* getCameraFile(int index)
{
    return (char*)dq6::level::CameraFile::binary_.getRecord(index, dq6::level::CameraFile::addr_,
                                                           dq6::level::CameraFile::filename_,
                                                           dq6::level::CameraFile::loadSwitch_);
}

inline dss::Fix32Vector3& cmn::CameraControl::getInitPosition() { return iniPosition_; }
inline dss::Vector3<short>& cmn::CameraControl::getInitAngle() { return iniAngle_; }

btl::BattleCamera::BattleCamera()
{
}

btl::BattleCamera::~BattleCamera()
{
}

namespace btl {
    namespace {
        cmn::CameraControl livecamera[16];
    }
}

btl::BattleCamera* btl::BattleCamera::getSingleton()
{
    static BattleCamera m_singleton;
    return &m_singleton;
}

void btl::BattleCamera::initialize()
{
    for (int i = 0; i < 16; i++) {
        livecamera[i].initialize();
    }
    normalCamera_.setup();
    dss::Fix32Vector3 position(0.0f, 0.69f, 6.82f);
    normalCamera_.setPosition(position);
    normalCamera_.setFOV(0x6c3, 0xe80);
    normalCamera_.setFar(0x400000);
    normalCamera_.setFOV2(0x32);
    normalCamera_.m_noUpdate = 1;
    dss::Fix32 scaleW;
    scaleW.value = 0x1000;
    normalCamera_.setScaleW(scaleW);
    reset();
    normalCamera_.applyCamera();
    iniCamera_.setup();
    iniCamera_.setPosition(position);
    iniCamera_.setFOV(0x6c3, 0xe80);
    iniCamera_.setFar(0x400000);
    iniCamera_.setFOV2(0x32);
    iniCamera_.m_noUpdate = 1;
    iniCamera_.setScaleW(scaleW);
    dss::Vector3<short> angle;
    dss::Fix32Vector3 position2;
    livecamera[0].readCameraData("inicamera", false);
    livecamera[0].moveCamera(position2, angle);
    iniCamera_.setPosition(position2);
    iniCamera_.setAngle(angle);
    iniCamera_.applyCamera();
    livecamera[0].terminate();
    setCameraAnimation(0x9b, 0, 0);
}

void btl::BattleCamera::terminate()
{
    for (int i = 0; i < 16; i++) {
        livecamera[i].terminate();
    }
}

void btl::BattleCamera::reset()
{
    dss::Vector3<short> angle;
    dss::Fix32Vector3 position;
    livecamera[0].readCameraData("inicamera", false);
    livecamera[0].moveCamera(position, angle);
    normalCamera_.setPosition(position);
    normalCamera_.setAngle(angle);
    livecamera[0].terminate();
    initposition_ = position;
    enable_ = 0;
}

void btl::BattleCamera::executeForMap()
{
    dss::Vector3<short> rot;
    dss::Fix32Vector3 posSum;
    if (enable_) {
        int moving = 0;
        for (int i = 0; i < 16; i++) {
            if (livecamera[i].isEnable()) {
                dss::Vector3<short> angle;
                dss::Fix32Vector3 position;
                livecamera[i].calc(position, angle);
                dss::Vector3<short>& iniAngle = livecamera[i].getInitAngle();
                angle.vx -= iniAngle.vx;
                angle.vy -= iniAngle.vy;
                angle.vz -= iniAngle.vz;
                position -= livecamera[i].getInitPosition();
                rot.vx += angle.vx;
                rot.vy += angle.vy;
                rot.vz += angle.vz;
                posSum += position;
                moving = 1;
            }
            else {
                livecamera[i].terminate();
            }
        }
        if (!moving) {
            reset();
        }
    }
    normalCamera_.setAngle(rot);
    normalCamera_.setPosition(posSum + initposition_);
    normalCamera_.applyCamera();
    for (int i = 0; i < 2; i++) {
        if (homing_[i].step_ != 0) {
            short angleY = homing_[i].calculation();
            dss::Vector3<short>& current = normalCamera_.getAngle();
            rot.vx = current.vx;
            rot.vy = current.vy;
            rot.vz = current.vz;
            rot.vy += angleY;
            normalCamera_.setAngle(rot);
        }
    }
    normalCamera_.applyCamera();
}

void btl::BattleCamera::draw()
{
}

void btl::BattleCamera::initCamera(int wait)
{
    for (int i = 0; i < 16; i++) {
        if (!livecamera[i].isEnable()) {
            livecamera[i].readCameraData(file_, true);
            livecamera[i].initCameraControl(normalCamera_.getPosition(), normalCamera_.getAngle());
            livecamera[i].wait_ = 0;
            break;
        }
    }
    for (int i = 0; i < 16; i++) {
        if (!livecamera[i].isEnable()) {
            livecamera[i].readCameraData(file2_, true);
            livecamera[i].initCameraControl(normalCamera_.getPosition(), normalCamera_.getAngle());
            livecamera[i].wait_ = wait;
            break;
        }
    }
    enable_ = 1;
}

void btl::BattleCamera::setCameraAnimation(unsigned short camera1, unsigned short camera2, unsigned short wait)
{
    if (camera1 >= getCameraFileCount()) {
        camera1 = 0xe;
    }
    if (camera2 >= getCameraFileCount()) {
        camera2 = 0xe;
    }
    dss::strcpy_s(file_, 0x20, getCameraFile(camera1));
    dss::strcpy_s(file2_, 0x20, getCameraFile(camera2));
    initCamera(wait);
}

int btl::BattleCamera::setHomingTarget(int drawCtrlId, int rotateTime, int waitTime)
{
    for (int i = 0; i < 2; i++) {
        if (homing_[i].step_ == 0) {
            homing_[i].setup(initposition_, drawCtrlId);
            homing_[i].setRotateTime(rotateTime);
            homing_[i].setWaitTime(waitTime);
            return i;
        }
    }
    return 0;
}

dss::Camera* btl::BattleCamera::getCamera()
{
    return &normalCamera_;
}
