#pragma thumb on
#include "ov002/curling/CurlingEffectSprite.hpp"

namespace curling {

CurlingEffectStorage::CurlingEffectStorage()
{
}

CurlingEffectStorage::~CurlingEffectStorage()
{
}

void CurlingEffectStorage::initialize()
{
    for (unsigned int i = 0; i < SPRITE_MAX; i++) {
        sprites_[i].active_ = 0;
    }
}

void CurlingEffectStorage::terminate()
{
}

CurlingEffectBase* CurlingEffectStorage::getContainer(int type)
{
    if (type == 0) {
        for (unsigned int i = 0; i < SPRITE_MAX; i++) {
            if (sprites_[i].active_ == 0) {
                return &sprites_[i];
            }
        }
    }
    return 0;
}

}
