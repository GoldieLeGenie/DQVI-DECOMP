#pragma thumb on
#include "ov002/curling/CurlingEffectBase.hpp"

namespace curling {

CurlingEffectBase::CurlingEffectBase()
{
    active_ = 0;
}

CurlingEffectBase::~CurlingEffectBase()
{
}

void CurlingEffectBase::setup(int effect)
{
    effect_ = effect;
    active_ = 1;
}

void CurlingEffectBase::cleanup()
{
    active_ = 0;
}

void CurlingEffectBase::execute()
{
}

void CurlingEffectBase::setPosition(dss::Fix32Vector3& pos)
{
    pos_ = pos;
}

bool CurlingEffectBase::isFinish()
{
    if (active_ == 0) {
        return true;
    }
    return false;
}

}
