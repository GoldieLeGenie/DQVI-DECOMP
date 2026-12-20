#pragma thumb on
#include "ov002/curling/CurlingBehavior.hpp"
#include "ov002/curling/CurlingCourseState.hpp"
#include "ov002/curling/CurlingSlide.hpp"
#include "ov002/curling/CurlingStage.hpp"
#include "main/sound/SoundManager.hpp"
#include "nitro/fx/fx_trig.h"

namespace curling {

CurlingStampAction::CurlingStampAction()
{
}

CurlingStampAction::~CurlingStampAction()
{
}

void CurlingStampAction::exec(CurlingEntityData* data)
{
    if (data->hitEntity_ >= 0) {
        int index;
        if (data->uid_ == 0x75de) {
            index = 0;
        } else if (data->uid_ == 0x75e0) {
            index = 1;
        } else {
            index = 2;
        }
        dss::Fix32 power = dss::Fix32(data_ov002_02139458.speed_) * dss::Fix32(data_ov002_021392c8.stampRate_[index]) * dss::Fix32(CurlingSlide::getSingleton()->velocityRate_);
        int dir = data_ov002_021392c8.stampDir_;
        dss::Fix32Vector3 momentum(data_ov002_02139458.getMomentum());
        if (momentum.vx < dss::Fix32(0x800) && power > dss::Fix32(data_ov002_021392c8.stampPower_)) {
            momentum.vx = 0L;
            momentum.vy = 0L;
            data_ov002_02139458.setMomentumVector(momentum);
            momentum = data_ov002_02139458.getMomentum();
            dss::Fix32 cos;
            cos.value = FX_CosIdx(dir);
            dss::Fix32 sin;
            sin.value = FX_SinIdx(dir);
            data_ov002_02139458.fallSpeed_ = power * sin;
            data_ov002_02139458.setMomentumScalar(power * cos);
            data_ov002_02139458.falling_ = 1;
            CurlingSlide::getSingleton()->setDisplay(false);
            CurlingSlide::getSingleton()->touchEnable_ = 0;
            data_ov002_02139458.animation_ = 0xd;
            data_ov002_02139458.nextAnimation_ = 0xe;
            CurlingStage::getSingleton()->fldStage_.eventAnim(1, 0);
            SoundManager::stopBgm(0x1e);
            SoundManager::playSe(0x161, 0);
        } else {
            data_ov002_02139458.animation_ = 5;
            data_ov002_02139458.setMomentumScalar(dss::Fix32(0L));
            data_ov002_02139458.magicType_ = 0;
            data_ov002_02139458.active_ = 0;
            data_ov002_02139458.resultType_ = 3;
            SoundManager::playSe(0x163, 0);
        }
        data->collType_ = 0;
    }
}

}
