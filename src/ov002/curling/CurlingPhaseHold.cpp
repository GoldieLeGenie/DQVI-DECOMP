#pragma thumb on
#include "ov002/curling/CurlingPhase.hpp"
#include "main/sound/SoundManager.hpp"

namespace curling {

CurlingPhaseHold::CurlingPhaseHold()
{
}

CurlingPhaseHold::~CurlingPhaseHold()
{
}

void CurlingPhaseHold::setup(int anim, bool wait)
{
    CurlingPhaseBase::setup(anim, wait);
    data_ov002_02139458.animation_ = 9;
    count_ = 0;
}

void CurlingPhaseHold::execute(CurlingEntityCollection* collection)
{
    if (count_ == 0 || count_ == 0x1e || count_ == 0x62) {
        SoundManager::playSe(0x15c, 0);
    }
    count_++;
}

int CurlingPhaseHold::isEnd(CurlingEntity* entity)
{
    return entity->data_->animationEnd_;
}

}
