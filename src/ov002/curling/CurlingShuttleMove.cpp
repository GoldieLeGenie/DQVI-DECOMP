#pragma thumb on
#include "ov002/curling/CurlingBehavior.hpp"
#include "ov002/curling/CurlingStage.hpp"
#include "main/leveldata/CurlingLevelData.hpp"

inline dq6::level::CurlingRockLocation* dq6::level::CurlingRockLocation::getRecord(int index)
{
    return (CurlingRockLocation*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

namespace curling {

CurlingShuttleMove::CurlingShuttleMove()
{
}

CurlingShuttleMove::~CurlingShuttleMove()
{
}

void CurlingShuttleMove::exec(CurlingEntityData* data)
{
    if (dss::Fix32(data->speed_) != dss::Fix32(0L)) {
        dss::Fix32Vector3 left;
        dss::Fix32Vector3 right;
        for (unsigned int i = 0; i < dq6::level::CurlingRockLocation::binary_.record_; i++) {
            int uid = dq6::level::CurlingRockLocation::getRecord(i)->uid;
            if (uid == data->uid_) {
                left = CurlingStage::getSingleton()->getMapUidPos(dq6::level::CurlingRockLocation::getRecord(i)->left);
                right = CurlingStage::getSingleton()->getMapUidPos(dq6::level::CurlingRockLocation::getRecord(i)->right);
                break;
            }
        }
        dss::Fix32Vector3& pos = data->getPos();
        if (pos.vx < left.vx || pos.vx > right.vx) {
            dss::Fix32Vector3 momentum(data->getMomentum());
            momentum = momentum * -1;
            data->setMomentumVector(momentum);
            if (momentum.vx < dss::Fix32(0L)) {
                data->animation_ = 1;
            } else {
                data->animation_ = 0;
            }
        }
        pos = pos + data->getVelocity();
    }
}

}
