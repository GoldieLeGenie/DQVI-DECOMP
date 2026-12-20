#pragma thumb on
#include "ov002/curling/CurlingPhase.hpp"
#include "ov002/curling/CurlingShoot.hpp"

namespace curling {

CurlingPhaseAppear::CurlingPhaseAppear()
{
}

CurlingPhaseAppear::~CurlingPhaseAppear()
{
}

void CurlingPhaseAppear::setup(int anim, bool wait)
{
    count_ = 0;
    CurlingPhaseBase::setup(anim, wait);
    data_ov002_02139458.animation_ = 1;
    dss::Fix32 length = (data_ov002_02139458.pos_ - data_ov002_021392c8.startPos_).length();
    frame_ = length.value / dss::Fix32(data_ov002_02139458.speed_).value;
}

void CurlingPhaseAppear::execute(CurlingEntityCollection* collection)
{
    collection->move();
    CurlingShoot::getSingleton()->execute();
    count_++;
}

int CurlingPhaseAppear::isEnd(CurlingEntity* entity)
{
    if (count_ >= frame_) {
        return true;
    }
    return false;
}

}
