#pragma thumb on
#include "ov002/curling/CurlingPhase.hpp"
#include "ov002/curling/CurlingCamera.hpp"
#include "ov002/curling/CurlingCollCheck.hpp"
#include "ov002/curling/CurlingShoot.hpp"
#include "ov002/curling/CurlingSlide.hpp"
#include "main/dss/DisplayManager.hpp"

namespace curling {

CurlingPhaseBasic::CurlingPhaseBasic()
{
}

CurlingPhaseBasic::~CurlingPhaseBasic()
{
}

void CurlingPhaseBasic::setup(int anim, bool wait)
{
    CurlingSlide::getSingleton()->setDisplay(true);
    CurlingPhaseBase::setup(anim, wait);
}

void CurlingPhaseBasic::execute(CurlingEntityCollection* collection)
{
    if ((getDisplayFrame() & 1) == 0) {
        collection->initCollInfo();
        collection->move();
        CurlingCollCheck::getSingleton()->collCheck();
        return;
    }
    CurlingShoot::getSingleton()->execute();
    CurlingSlide::getSingleton()->execute();
    collection->reaction();
    if (data_ov002_021392c8.getCourseType() == 3) {
        dss::Fix32 z(data_ov002_021392c8.noPinCheckZ_);
        if (z > data_ov002_02139458.pos_.vz) {
            CurlingCollCheck::getSingleton()->setNoCheckStoneToPin();
        }
    }
    dss::Fix32Vector3 pos(data_ov002_02139458.pos_);
    dss::Fix32Vector3 start(data_ov002_021392c8.targetPos_);
    dss::Fix32 end(data_ov002_021392c8.slideEnd_);
    if ((start - pos).vz >= end) {
        CurlingSlide::getSingleton()->setDisplay(false);
        CurlingSlide::getSingleton()->touchEnable_ = 0;
    }
    if (CurlingCamera::getSingleton()->isEndCamera() == true) {
        CurlingCamera::getSingleton()->setEndCamera();
    }
}

int CurlingPhaseBasic::isEnd(CurlingEntity* entity)
{
    if (dss::Fix32(data_ov002_02139458.speed_) == dss::Fix32(0L) != false) {
        return true;
    }
    return false;
}

}
