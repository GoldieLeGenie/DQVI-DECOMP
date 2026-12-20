#pragma thumb on
#include "ov002/curling/CurlingPhase.hpp"

namespace curling {

CurlingPhaseWait::CurlingPhaseWait()
{
}

CurlingPhaseWait::~CurlingPhaseWait()
{
}

void CurlingPhaseWait::setup(int anim, bool wait)
{
    count_ = 0;
    CurlingPhaseBase::setup(anim, wait);
}

void CurlingPhaseWait::execute(CurlingEntityCollection* collection)
{
    count_++;
}

int CurlingPhaseWait::isEnd(CurlingEntity* entity)
{
    if (count_ >= 0x3c) {
        return true;
    }
    return false;
}

}
