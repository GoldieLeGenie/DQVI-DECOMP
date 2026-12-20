#pragma ipa file
#include "ov002/curling/CurlingCamera.hpp"
#include "ov002/curling/CurlingCourseState.hpp"
#include "ov002/curling/CurlingStage.hpp"
#include "main/dss/DisplayManager.hpp"

#pragma thumb on

inline void dss::DualCamera::setDistance(Fix32 distance)
{
    m_camera0.setDistance(distance);
    m_camera1.setDistance(distance);
}

inline void dss::DualCamera::setAngle(Vector3<short> angle)
{
    m_camera0.setAngle(angle);
}

inline void dss::DualCamera::setOffset(Fix32 offset)
{
    m_offset = offset;
}

inline void dss::DualCamera::setFOV2(int fovy)
{
    m_camera0.setFOV2(fovy);
    m_camera1.setFOV2(fovy);
}

inline void dss::DualCamera::setScaleW(Fix32 scaleW)
{
    m_camera0.setScaleW(scaleW);
    m_camera1.setScaleW(scaleW);
}

#pragma explicit_zero_data on
static short s_fov = 10;
static short s_dirOffset = 0x5b0;
static short s_angleZ = 0;
static short s_angleX = -0x216c;
static short s_angleY = 0;
#pragma explicit_zero_data reset
static const float CAMERA_DISTANCE = 39.55f;
static float s_moveBackF = 2.0f;
static const dss::Fix32Vector3 s_target(0, 0, 0);
static dss::Vector3<short> s_angle(s_angleX, s_angleY, s_angleZ);
static dss::Fix32 s_distance(CAMERA_DISTANCE);
static dss::Fix32 s_offset(2L);
static const dss::Fix32 s_moveBack(s_moveBackF);
namespace curling {

CurlingCamera::CurlingCamera()
{
}

CurlingCamera::~CurlingCamera()
{
}

CurlingCamera* CurlingCamera::getSingleton()
{
    static CurlingCamera m_singleton;
    return &m_singleton;
}

}


namespace curling {

void CurlingCamera::initialize()
{
    camera_.setup();
    camera_.setTarget(s_target, 0);
    camera_.setDistance(s_distance);
    camera_.setAngle(s_angle);
    camera_.setOffset(s_offset);
    camera_.m_dirOffset = s_dirOffset;
    camera_.m_cameraNo = 1;
    camera_.setFOV2(s_fov);
    camera_.setScaleW(dss::Fix32(0x100));
    endCamera_ = 0;
    linearMove_ = 0;
    moveFrame_ = 0;
    moveCount_ = 0;
    moveSpeed_ = 1;
    moveStart_.set(0, 0, 0);
    moveEnd_.set(0, 0, 0);
}

void CurlingCamera::terminate()
{
}

void CurlingCamera::execute()
{
    if (data_ov002_021392c8.phaseWait_ == 0) {
        dss::Fix32Vector3 target(data_ov002_02139458.pos_);
        target.vx = 0L;
        target.vz = target.vz - s_moveBack;
        camera_.setTarget(target, 0);
    }
}

void CurlingCamera::draw()
{
    if (CurlingStage::getSingleton()->fldStage_.m_fld.m_camera_no[0] == 0) {
        if (linearMove_ == 1) {
            dss::Fix32Vector3 pos = (moveStart_ * (moveFrame_ - moveCount_) + moveEnd_ * moveCount_) / moveFrame_;
            if (moveCount_ >= moveFrame_) {
                linearMove_ = 0;
                camera_.setTarget(moveEnd_, 0);
            } else {
                camera_.setTarget(pos, 0);
            }
            camera_.m_pursue = 1;
            camera_.applyCamera();
            moveCount_ += moveSpeed_;
        } else if (endCamera_ == 1) {
            camera_.setTarget(moveEnd_, 0);
            camera_.m_pursue = 1;
            camera_.applyCamera();
        } else {
            camera_.m_pursue = 1;
            camera_.applyCamera();
        }
    }
    dss::Camera* camera;
    if ((getDisplayFrame() & 1) == 0) {
        camera = &camera_.m_camera0;
    } else {
        camera = &camera_.m_camera1;
    }
    camera->calcLookDirection();
}

void CurlingCamera::setLinearMove(dss::Fix32Vector3& start, dss::Fix32Vector3& end, int frame)
{
    moveStart_ = start;
    moveEnd_ = end;
    moveEnd_.vz -= s_moveBack;
    moveFrame_ = frame;
    moveCount_ = 0;
    moveSpeed_ = 1;
    linearMove_ = 1;
}

void CurlingCamera::abortLinearMove()
{
    camera_.setTarget(moveEnd_, 0);
    linearMove_ = 0;
}

void CurlingCamera::setCameraFast(bool fast)
{
    if (fast) {
        moveSpeed_ = 2;
    } else {
        moveSpeed_ = 1;
    }
}

void CurlingCamera::setEndCamera()
{
    dss::Fix32Vector3 start(camera_.getTarget(0));
    dss::Fix32Vector3 end(start);
    end.vz += data_ov002_021392c8.getStopCameraDistance();
    setLinearMove(start, end, data_ov002_021392c8.getStopCameraFrame());
    endCamera_ = 1;
}

void CurlingCamera::resetMoveFlag()
{
    linearMove_ = 0;
    endCamera_ = 0;
}

bool CurlingCamera::isEndCamera()
{
    if (data_ov002_021392c8.isCameraEndMove() == false) {
        return false;
    }
    if (endCamera_ == 1) {
        return false;
    }
    if (data_ov002_02139458.pos_.vz > data_ov002_021392c8.getStopCameraPosZ()) {
        return false;
    }
    return true;
}

}
