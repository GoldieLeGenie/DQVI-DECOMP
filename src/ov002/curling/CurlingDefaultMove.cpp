#pragma thumb on
#include "ov002/curling/CurlingBehavior.hpp"

namespace curling {

CurlingDefaultMove::CurlingDefaultMove()
{
}

CurlingDefaultMove::~CurlingDefaultMove()
{
}

void CurlingDefaultMove::exec(CurlingEntityData* data)
{
    if (dss::Fix32(data->speed_) != dss::Fix32(0L)) {
        dss::Fix32Vector3& pos = data->getPos();
        pos = pos + data->getVelocity();
        if (data->moveFrames_ == 0) {
            data->setMomentumScalar(dss::Fix32(0L));
        } else {
            data->moveFrames_--;
        }
    }
}

}
