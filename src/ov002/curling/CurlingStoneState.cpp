#pragma thumb on
#include "ov002/curling/CurlingEntityData.hpp"
#include "nitro/fx/fx_trig.h"

curling::CurlingStoneState data_ov002_02139458;

namespace curling {

CurlingStoneState::CurlingStoneState()
{
}

CurlingStoneState::~CurlingStoneState()
{
}

void CurlingStoneState::setup()
{
    maxFirstMomentum_ = 0x4cd;
    minFirstMomentum_ = 0xf6;
    maxMomentum_ = 0x4cd;
    minMomentum_ = 0x7b;
    runSpeed_ = 0x266;
    walkSpeed_ = 0x148;
    unused_84 = 0x2d000;
    maxMagicLevel_ = 3;
    magicType_ = 0;
    magicType2_ = 0;
    magicLevel2_ = 0;
    magicLevel_ = 0;
    jumpAngle_ = 0;
    entityIndex_ = 0;
    launchFrameReached_ = 0;
    falling_ = 0;
    resultType_ = 0;
    jumpOffset_ = 0;
    fallSpeed_ = 0L;
    CurlingEntityData::setup();
}

void CurlingStoneState::strayCheck()
{
    dss::Fix32Vector3 dir(momentum_);
    dir.vy = 0L;
    dir.normalize();
    int z = -dir.vz.value;
    if (z < 0x800) {
        if (z < 0) {
            slowDown2();
        } else {
            slowDown();
        }
    }
}

void CurlingStoneState::turnDirection(int angle)
{
    dss::Fix32 cos;
    dss::Fix32 sin;
    unsigned short index = angle + 0x4000;
    cos.value = FX_CosIdx(index);
    sin.value = FX_SinIdx(index);
    momentum_.vx = momentum_.vx * sin + momentum_.vz * cos;
    momentum_.vz = momentum_.vx * cos * -1 + momentum_.vz * sin;
    momentum_.normalize();
}

void CurlingStoneState::setFirstMomentum(dss::Fix32Vector3& momentum)
{
    dss::Fix32 length = momentum.length();
    if (length > maxFirstMomentum_) {
        length = maxFirstMomentum_;
    } else if (length < minFirstMomentum_) {
        length = minFirstMomentum_;
    }
    setMomentumVector(momentum);
    setMomentumScalar(length);
}

void CurlingStoneState::setMomentumScalar(dss::Fix32 momentum)
{
    speed_ = momentum;
    if (speed_ > maxMomentum_) {
        speed_ = maxMomentum_;
    }
    if (speed_ <= minMomentum_) {
        speed_ = 0L;
    }
    if (speed_ > runSpeed_) {
        skipFrame_ = 2;
        return;
    }
    if (speed_ > walkSpeed_) {
        skipFrame_ = 3;
        return;
    }
    skipFrame_ = 0;
}

void CurlingStoneState::addMagicType(int type)
{
    magicLevel2_ += type;
    if (magicLevel2_ < 0) {
        magicLevel2_ = 0;
    }
    if (magicLevel2_ > maxMagicLevel_) {
        magicLevel2_ = maxMagicLevel_;
    }
}

dss::Fix32 CurlingStoneState::calcAttack()
{
    dss::Fix32 equip = calcEquipAttack();
    return speed_ + equip;
}

dss::Fix32 CurlingStoneState::calcEquipAttack()
{
    switch (magicType_) {
        case 0:
            return dss::Fix32(0);
        case 1:
            return dss::Fix32(0);
        case 2:
            return dss::Fix32(0x2000);
        case 3:
            return dss::Fix32(0x4000);
        case 4:
            return dss::Fix32(0x6000);
    }
    return dss::Fix32(0L);
}

}
