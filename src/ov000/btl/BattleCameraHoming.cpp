#include "ov000/btl/BattleCameraHoming.hpp"
#include "ov018/btl/BattleMonsterDraw2.hpp"
#include "nitro/fx.hpp"
#include "nitro/fx/fx_atan.h"

#pragma thumb on

inline btl::BattleMonster& btl::BattleMonsterDraw2::getMonster(int index) { return monsters_[index]; }

btl::BattleCameraHoming::BattleCameraHoming()
{
    startTime_ = 30;
    waitTime_ = 60;
    restoreTime_ = 30;
    step_ = STEP_NONE;
}

btl::BattleCameraHoming::~BattleCameraHoming()
{
}

void btl::BattleCameraHoming::setup(dss::Fix32Vector3 target, int drawCtrlId)
{
    dss::Fix32Vector3 position;
    position = dss::Fix32Vector3(*BattleMonsterDraw2::getSingleton().getMonster(drawCtrlId).monsterDraw_.getPosition());
    VecFx32 dir;
    dir.x = position.vx.value - target.vx.value;
    dir.y = 0;
    dir.z = position.vz.value - target.vz.value;
    VEC_Normalize(&dir, &dir);
    rotAngle_ = FX_AtanIdx(FX_Divide(dir.x / 2, dir.z));
    count_ = 0;
    step_ = STEP_NONE;
}

short btl::BattleCameraHoming::calcHomingTarget()
{
    short angle = count_ * rotAngle_ / startTime_;
    count_++;
    if (count_ == startTime_) {
        step_ = STEP_WAIT;
        count_ = 0;
    }
    return angle;
}

short btl::BattleCameraHoming::waitHomingTarget()
{
    short angle = rotAngle_;
    count_++;
    if (count_ == waitTime_) {
        step_ = STEP_RESTORE;
        count_ = 0;
    }
    return angle;
}

short btl::BattleCameraHoming::restoreHomingTarget()
{
    short angle = rotAngle_ * (restoreTime_ - count_) / restoreTime_;
    count_++;
    if (count_ == restoreTime_) {
        step_ = STEP_NONE;
    }
    return angle;
}

short btl::BattleCameraHoming::calculation()
{
    switch (step_) {
    case STEP_NONE:
        break;
    case STEP_START:
        return calcHomingTarget();
    case STEP_WAIT:
        return waitHomingTarget();
    case STEP_RESTORE:
        return restoreHomingTarget();
    }
}

void btl::BattleCameraHoming::setRotateTime(int time)
{
    startTime_ = time;
    restoreTime_ = time;
}

void btl::BattleCameraHoming::setWaitTime(int time)
{
    waitTime_ = time;
}
