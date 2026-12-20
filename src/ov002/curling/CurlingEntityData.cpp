#pragma thumb on
#include "ov002/curling/CurlingEntityData.hpp"

namespace curling {

CurlingEntityData::CurlingEntityData()
{
    free_ = 1;
}

CurlingEntityData::~CurlingEntityData()
{
}

void CurlingEntityData::setup()
{
    uid_ = 0;
    pos_.set(0, 0, 0);
    collType_ = 0;
    active_ = 0;
    free_ = 0;
    animationEnd_ = 0;
    pause_ = 0;
    nextAnimation_ = 0;
    hitEntity_ = 0;
    skipFrame_ = 0;
    momentum_.set(0, 0, 0);
    speed_ = 0L;
    friction_ = 0xf33;
    moveFrames_ = 0;
    pinMotion_ = 0;
    motionWait_ = 0;
    motionRepeat_ = 0;
    directionOffset_ = 0;
    pinHit_ = 0;
    hideRequest_ = 0;
    hitEntity_ = -1;
    animation_ = nextAnimation_;
}

void CurlingEntityData::cleanup()
{
    free_ = 1;
}

dss::Fix32Vector3 CurlingEntityData::getVelocity()
{
    return momentum_ * speed_;
}

void CurlingEntityData::slowDown()
{
    setMomentumScalar(speed_ * friction_);
}

void CurlingEntityData::slowDown2()
{
    setMomentumScalar(speed_ * (friction_ / 2));
}

void CurlingEntityData::setMomentumVector(dss::Fix32Vector3& momentum)
{
    momentum_ = momentum;
    momentum_.normalize();
}

void CurlingEntityData::addMomentumScalar(dss::Fix32 momentum)
{
    setMomentumScalar(speed_ + momentum);
}

}
