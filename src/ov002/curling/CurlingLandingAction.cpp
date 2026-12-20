#pragma thumb on
#include "ov002/curling/CurlingBehavior.hpp"
#include "ov002/curling/CurlingCourseState.hpp"
#include "ov002/curling/CurlingEffectManager.hpp"
#include "ov002/curling/CurlingStage.hpp"
#include "main/sound/SoundManager.hpp"

namespace curling {

CurlingLandingAction::CurlingLandingAction()
{
}

CurlingLandingAction::~CurlingLandingAction()
{
}

void CurlingLandingAction::exec(CurlingEntityData* data)
{
    if (data->hitEntity_ < 0) {
        return;
    }
    dss::Fix32Vector3 pos(data_ov002_02139458.pos_);
    pos.vy = data->pos_.vy;
    data_ov002_02139458.pos_ = pos;
    data_ov002_02139458.setMomentumScalar(dss::Fix32(0L));
    data_ov002_02139458.falling_ = 0;
    data_ov002_02139458.animation_ = 0xf;
    CurlingStage::getSingleton()->fldStage_.m_fld.SetMapUidPosFX32(0x75db, (VecFx32*)&pos);
    pos = data_ov002_02139458.pos_;
    pos.vz = pos.vz + dss::Fix32(data_ov002_02139458.jumpOffset_);
    data_ov002_021392c8.calcJumpScore(pos);
    CurlingEffectManager::getSingleton()->setup(0x359, data_ov002_02139458.pos_, false);
    data->collType_ = 0;
    SoundManager::playSe(0x162, 0);
}

}
