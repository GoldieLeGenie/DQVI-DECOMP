#pragma thumb on
#include "ov002/curling/CurlingPhase.hpp"
#include "ov002/curling/CurlingCamera.hpp"
#include "main/dss/MainHeap.hpp"
#include "main/leveldata/CurlingLevelData.hpp"

inline dq6::level::CurlingCource* dq6::level::CurlingCource::getRecord(int index)
{
    return (CurlingCource*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

namespace curling {

CurlingPhaseShow::CurlingPhaseShow()
{
}

CurlingPhaseShow::~CurlingPhaseShow()
{
}

void CurlingPhaseShow::setup(int anim, bool wait)
{
    dq6::level::CurlingCource* cource = dq6::level::CurlingCource::getRecord(data_ov002_021392c8.courseIndex_);
    dss::Fix32Vector3 start(0, 0, cource->cameraStartZ);
    dss::Fix32Vector3 end(0, 0, 0);
    CurlingCamera::getSingleton()->setLinearMove(start, end, 0x1a4);
    CurlingPhaseBase::setup(anim, wait);
    count_ = 0;
    tapCount_ = 0;
    touching_ = 0;
    skip_ = 0;
    fastFrame_ = 0x3c;
    tapFrame_ = 0x2d;
    tapMax_ = 2;
}

void CurlingPhaseShow::execute(CurlingEntityCollection* collection)
{
    if (g_TouchPanel.touch_) {
        if (tapCount_ == 0 && touching_ == 0) {
            count_ = 0;
        }
        touching_ = 1;
    } else {
        CurlingCamera::getSingleton()->setCameraFast(false);
        if (touching_) {
            touching_ = 0;
            if (++tapCount_ == tapMax_) {
                skip_ = 1;
            }
        }
    }
    if (++count_ >= tapFrame_) {
        tapCount_ = 0;
    }
    if (count_ >= fastFrame_ && touching_) {
        CurlingCamera::getSingleton()->setCameraFast(true);
    }
}

int CurlingPhaseShow::isEnd(CurlingEntity* entity)
{
    if (CurlingCamera::getSingleton()->linearMove_ == 0) {
        return true;
    }
    if (skip_) {
        CurlingCamera::getSingleton()->abortLinearMove();
        return true;
    }
    return false;
}

}
