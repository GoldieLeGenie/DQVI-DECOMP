#pragma thumb on
#include "ov002/curling/CurlingBehavior.hpp"
#include "ov002/curling/CurlingCourseState.hpp"
#include "ov002/curling/CurlingStage.hpp"

static int s_fallCount;

namespace curling {

static inline void searchFloor(CurlingStage* stage, dss::Fix32Vector3& point, dss::Fix32 height, dss::Fix32Vector3& pos)
{
    stage->fldStage_.collSearchFloorPoly(point, height, pos);
}

static inline void setFallSpeed(dss::Fix32 speed)
{
    data_ov002_02139458.fallSpeed_ = speed;
}

CurlingStoneMove::CurlingStoneMove()
{
}

CurlingStoneMove::~CurlingStoneMove()
{
}

void CurlingStoneMove::exec(CurlingEntityData* data)
{
    dss::Fix32Vector3& pos = data->getPos();
    pos = pos + data->getVelocity();
    if (data_ov002_02139458.falling_ == 0) {
        if (dss::Fix32(data->speed_) != dss::Fix32(0L)) {
            dss::Fix32Vector3 slope;
            if (data_ov002_021392c8.slopeDir_ == 0x4000) {
                slope.vx = dss::Fix32(data_ov002_021392c8.slope_);
            } else {
                slope.vx = dss::Fix32(data_ov002_021392c8.slope_) * -1;
            }
            pos = pos + slope;
        }
        dss::Fix32Vector3 point(pos);
        point.vy += dss::Fix32(data->radius_);
        searchFloor(CurlingStage::getSingleton(), point, dss::Fix32(0L), pos);
        s_fallCount = 0;
    } else {
        pos.vy = pos.vy + dss::Fix32(data_ov002_02139458.fallSpeed_);
        dss::Fix32 speed = dss::Fix32(data_ov002_02139458.fallSpeed_) - dss::Fix32(data_ov002_021392c8.gravity_);
        setFallSpeed(speed);
        s_fallCount++;
    }
}

}
