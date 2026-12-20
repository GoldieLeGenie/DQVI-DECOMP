#pragma thumb on
#include "ov002/curling/CurlingPhase.hpp"

namespace curling {

CurlingPhaseBase::CurlingPhaseBase()
{
}

CurlingPhaseBase::~CurlingPhaseBase()
{
}

void CurlingPhaseBase::setup(int anim, bool wait)
{
    if (anim != -1) {
        data_ov002_02139458.nextAnimation_ = anim;
    }
    data_ov002_021392c8.phaseWait_ = wait;
}

}
