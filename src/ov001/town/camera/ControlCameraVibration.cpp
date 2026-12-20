#pragma ipa file
#pragma thumb on
#include "ov001/town/camera/ControlCameraVibration.hpp"

void twn::ControlCameraVibration::setup(int no)
{
    no_ = no;
    moveLock_ = 1;
    isEnd_ = 1;
    counter_ = 0;
    endFrame_ = 0;
    intervalCounter_ = 0;
    interval_ = 0;
    fadeInFrame_ = 0;
    fadeOutFrame_ = 0;
}

void twn::ControlCameraVibration::execute(dss::DualCamera* camera)
{
    if (isEnd_ != 1) {
        switch (type_) {
        case 0:
            randomExecute(camera);
            break;
        case 1:
        case 2:
        case 3:
            moveVibMotion(camera);
            break;
        }
    }
}

void twn::ControlCameraVibration::cleanup()
{
    no_ = -1;
}

void twn::ControlCameraVibration::setVibration(int type, int count, dss::DualCamera* camera)
{
    target_ = camera->m_camera0.getTarget();
    position_ = camera->m_camera0.getPosition();
    subPosition_ = camera->m_camera1.getTarget();
    subPosition_ = camera->m_camera1.getPosition();
    counter_ = 0;
    endFrame_ = 0;
    intervalCounter_ = 0;
    interval_ = 0;
    fadeInFrame_ = 0;
    fadeOutFrame_ = 0;
    type_ = type;
    isEnd_ = 0;
    switch (type_) {
    case 0:
        endFrame_ = count * 6;
        interval_ = 2;
        break;
    case 1:
        amp_.value = 1000;
        endFrame_ = count * 8;
        fadeInFrame_ = 15;
        fadeOutFrame_ = endFrame_ - 15;
        break;
    case 2:
        amp_.value = 2000;
        endFrame_ = count * 8;
        fadeInFrame_ = 15;
        fadeOutFrame_ = endFrame_ - 15;
        break;
    case 3:
        amp_.value = 500;
        endFrame_ = count * 8;
        fadeInFrame_ = 15;
        fadeOutFrame_ = endFrame_ - 15;
        break;
    }
}

void twn::ControlCameraVibration::moveVibMotion(dss::DualCamera* camera)
{
    int phase = counter_ % 8;
    int sign;
    if (phase < 4) {
        sign = 1;
    } else {
        sign = -1;
    }
    int step = phase % 4;
    if (step >= 2) {
        step = 4 - step;
    }
    dss::Fix32Vector3& upRef = camera->m_camera0.m_up;
    dss::Fix32Vector3 up = upRef;
    up.normalize();
    dss::Fix32Vector3 amp = up * amp_ * 4 / 8;
    dss::Fix32Vector3 move = amp * (sign * step) / 2;
    if (counter_ < fadeInFrame_) {
        move = move * counter_ / fadeInFrame_;
    } else if (counter_ > fadeOutFrame_) {
        move = move * (endFrame_ - counter_) / (endFrame_ - fadeOutFrame_);
    }
    setCameraPos(camera, move);
    if (counter_ >= endFrame_) {
        isEnd_ = 1;
    }
    counter_++;
}

void twn::ControlCameraVibration::setCameraPos(dss::DualCamera* camera, dss::Fix32Vector3& move)
{
    if (moveLock_ == 1) {
        dss::Fix32Vector3 pos = camera->m_camera0.getPosition() + move;
        dss::Fix32Vector3 target = camera->m_camera0.getTarget() + move;
        camera->m_camera0.setPosition(pos);
        camera->m_camera0.setTarget(target);
        if (camera->m_calcCamera1 == 0) {
            dss::Fix32Vector3 subPos = camera->m_camera1.getPosition() + move;
            dss::Fix32Vector3 subTarget = camera->m_camera1.getTarget() + move;
            camera->m_camera1.setPosition(subPos);
            camera->m_camera1.setTarget(subTarget);
        }
    } else {
        dss::Fix32Vector3 pos = position_ + move;
        dss::Fix32Vector3 target = target_ + move;
        camera->m_camera0.setPosition(pos);
        camera->m_camera0.setTarget(target);
        if (camera->m_calcCamera1 == 0) {
            dss::Fix32Vector3 subPos = subPosition_ + move;
            dss::Fix32Vector3 subTarget = subTarget_ + move;
            camera->m_camera1.setPosition(subPos);
            camera->m_camera1.setTarget(subTarget);
        }
    }
}

void twn::ControlCameraVibration::randomExecute(dss::DualCamera* camera)
{
    int idx = counter_ % 6;
    int sideTable[6] = {1, -2, 1, 1, -2, 1};
    int upTable[6] = {1, 0, -1, -1, 0, 1};
    dss::Fix32Vector3 dir = camera->m_camera0.getTarget() - camera->m_camera0.getPosition();
    dss::Fix32Vector3& upRef = camera->m_camera0.m_up;
    dss::Fix32Vector3 up = upRef;
    dss::Fix32Vector3 side = dir % up;
    side.normalize();
    up.normalize();
    dss::Fix32Vector3 move = (side * sideTable[idx] + up * upTable[idx]) * dss::Fix32((fx32)0x10a);
    setCameraPos(camera, move);
    if (++intervalCounter_ >= interval_) {
        if (++counter_ > endFrame_) {
            isEnd_ = 1;
        }
        intervalCounter_ = 0;
    }
}

void twn::ControlCameraVibration::setMoveLock(bool flag)
{
    moveLock_ = flag;
}
