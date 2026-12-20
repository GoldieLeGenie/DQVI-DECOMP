#include "main/leveldata/LevelData.hpp"
#include "main/leveldata/EffectParam.hpp"
#include "main/leveldata/MonsterAnim.hpp"
#include "ov000/leveldata/AIParam.hpp"
#include "ov000/leveldata/MonsterSynchronize.hpp"
#include "ov000/leveldata/MonsterTransform.hpp"

#pragma thumb on

void dq6::level::LevelData::setupBattle()
{
    MonsterAnim::setup();
    EffectParam::setup();
    AIParam::setup();
    MonsterSynchronize::setup();
    MonsterTransform::setup();
}

void dq6::level::LevelData::cleanupBattle()
{
    MonsterAnim::cleanup();
    EffectParam::cleanup();
    AIParam::cleanup();
    MonsterSynchronize::cleanup();
    MonsterTransform::cleanup();
}
