#include "ov002/curling/CurlingBehavior.hpp"
#include "ov002/curling/CurlingStage.hpp"
#include "main/sound/SoundManager.hpp"

#pragma thumb on

namespace curling {

CurlingWallAction::CurlingWallAction()
{
}

CurlingWallAction::~CurlingWallAction()
{
}

void CurlingWallAction::exec(CurlingEntityData* data)
{
    if (data->hitEntity_ < 0) {
        return;
    }
    dss::Fix32Vector3 normal;
    dss::Fix32Vector3 velocity = data_ov002_02139458.getVelocity();
    CurlingStage::getSingleton()->collGetPolyNormal(data->uid_, (VecFx32*)&normal);
    dss::Fix32Vector3 vertex;
    CurlingStage::getSingleton()->collGetPolyVertex(data->uid_, 0, (VecFx32*)&vertex);
    dss::Fix32 dist = normal.vx * vertex.vx + normal.vy * vertex.vy + normal.vz * vertex.vz;
    dss::Fix32 push = dss::Fix32(data_ov002_02139458.radius_) - (normal * data_ov002_02139458.pos_ - dist);
    data_ov002_02139458.pos_ = data_ov002_02139458.pos_ + normal * push;
    if (velocity * normal < dss::Fix32(0L)) {
        normal = normal * -1;
    }
    dss::Fix32 dot;
    dot = velocity * normal;
    velocity = velocity + normal * (dot * -2);
    data_ov002_02139458.setMomentumVector(velocity);
    data_ov002_02139458.animation_ = 1;
    data_ov002_02139458.slowDown();
    SoundManager::playSe(0x15e, 0);
}

}
