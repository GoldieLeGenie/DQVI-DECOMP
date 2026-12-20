#pragma thumb on
#include "ov002/curling/CurlingPhase.hpp"
#include "ov002/curling/CurlingCollCheck.hpp"
#include "ov002/curling/CurlingShoot.hpp"
#include "ov002/curling/CurlingSlide.hpp"
#include "main/cmn/CommonParticleEmitter.hpp"
#include "main/dss/DisplayManager.hpp"

namespace curling {

CurlingPhaseJump::CurlingPhaseJump()
{
}

CurlingPhaseJump::~CurlingPhaseJump()
{
}

void CurlingPhaseJump::setup(int anim, bool wait)
{
    CurlingSlide::getSingleton()->setDisplay(true);
    CurlingPhaseBase::setup(anim, wait);
    alpha_ = 0x3e;
    wait_ = 2;
}

void CurlingPhaseJump::execute(CurlingEntityCollection* collection)
{
    if (getDisplayFrame() & 1) {
        collection->initCollInfo();
        collection->move();
        CurlingShoot::getSingleton()->execute();
        CurlingSlide::getSingleton()->execute();
        CurlingCollCheck::getSingleton()->collCheck();
        collection->reaction();
        if (alpha_ != 0 && data_ov002_021392c8.stoneErased_ != 0) {
            alpha_--;
            cmn::CommonParticleEmitter::getSingleton()->loopBack_ = 0;
            cmn::CommonParticleEmitter::getSingleton()->setAlpha(alpha_ / 2);
        }
        if (data_ov002_02139458.falling_) {
            jumped_ = 1;
        }
    }
}

int CurlingPhaseJump::isEnd(CurlingEntity* entity)
{
    if (dss::Fix32(data_ov002_02139458.speed_) == dss::Fix32(0L)) {
        if (data_ov002_02139458.resultType_) {
            return true;
        }
        if (jumped_ == 0) {
            return true;
        }
        if (data_ov002_02139458.animationEnd_) {
            if (wait_ <= 0) {
                return true;
            }
            return false;
        }
        wait_--;
        return false;
    }
    return false;
}

}
