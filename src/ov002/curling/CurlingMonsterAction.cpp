#include "ov002/curling/CurlingBehavior.hpp"
#include "ov002/curling/CurlingCollCheck.hpp"
#include "ov002/curling/CurlingCourseState.hpp"
#include "ov002/curling/CurlingEffectManager.hpp"
#include "ov002/curling/CurlingStage.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/leveldata/CurlingLevelData.hpp"
#include "main/sound/SoundManager.hpp"

#pragma thumb on

inline dq6::level::CurlingMonster* dq6::level::CurlingMonster::getRecord(int index)
{
    return (CurlingMonster*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::CurlingPinMotion* dq6::level::CurlingPinMotion::getRecord(int index)
{
    return (CurlingPinMotion*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

namespace curling {

CurlingMonsterAction::CurlingMonsterAction()
{
}

CurlingMonsterAction::~CurlingMonsterAction()
{
}

void CurlingMonsterAction::exec(CurlingEntityData* data)
{
    if (data->hitEntity_ < 0) {
        return;
    }
    if (data->hitEntity_ == 0) {
        data->setMomentumScalar(dss::Fix32(0L));
    }
    int index = data_ov002_021392c8.getCourseParaFromId(data->uid_)->index;
    dq6::level::CurlingMonster* monster = dq6::level::CurlingMonster::getRecord(index);
    int hit;
    switch (monster->getKind()) {
        case 0:
            break;
        case 1:
            hit = bakudaniwaReaction();
            break;
        case 2:
            hit = pinMonsterReaction(data, dss::Fix32(monster->power));
            break;
        case 3:
            hit = attackMonsterReaction(dss::Fix32(monster->power));
            break;
        case 4:
            hit = magicMonsterReaction((signed char)((monster->flags1C & 0x18) >> 3), (signed char)((monster->flags1C & 0x60) >> 5));
            if (hit) {
                CurlingStage::getSingleton()->animLocation(data->uid_ + 0x4e2a, 2, 1);
                CurlingStage::getSingleton()->animLocation(data->uid_, 2, 1);
                CurlingStage::getSingleton()->addEraseBarrierUid(data->uid_);
                CurlingStage::getSingleton()->collEraseMapUid(data->uid_);
            }
            break;
    }
    if (data->active_ == 0) {
        return;
    }
    if (hit) {
        if (monster->getKind() != 2 && monster->getKind() != 4) {
            data->collType_ = 0;
        }
        if (monster->getKind() != 2) {
            if ((signed char)((monster->flags1C & 4) >> 2)) {
                data_ov002_021392c8.bustCount_++;
            }
            data_ov002_021392c8.addScore(monster->score);
            if (monster->effect != 0) {
                CurlingEffectManager::getSingleton()->setup(monster->effect, data->getPos(), false);
            }
            SoundManager::playSe(monster->se, 0);
            data->animation_ = (signed char)((monster->flags1E & 0xf0) >> 4);
            if ((signed char)((monster->flags1E & 0xf0) >> 4) == 0) {
                data->hideRequest_ = 1;
            }
            if (monster->getKind() != 4) {
                data->active_ = 0;
            }
        }
        dss::Fix32 momentum(monster->momentum);
        data_ov002_02139458.addMomentumScalar(momentum * -1);
        if ((signed char)(monster->flags1C & 1)) {
            data_ov002_02139458.magicType_ = 0;
        }
        if ((signed char)((monster->flags1C & 2) >> 1)) {
            int level = data_ov002_02139458.magicLevel2_ - 1;
            if (level <= 0) {
                level = 0;
                data_ov002_02139458.magicType2_ = 0;
            }
            data_ov002_02139458.magicLevel2_ = level;
        }
    } else if (data->hitEntity_ == 0) {
        data_ov002_02139458.setMomentumScalar(dss::Fix32(0L));
        data_ov002_02139458.animation_ = 0xb;
        data_ov002_02139458.resultType_ = 2;
        CurlingEffectManager::getSingleton()->setup(0x354, data_ov002_02139458.pos_, false);
        data->animation_ = (signed char)(monster->flags1D & 0xf);
        SoundManager::playSe(monster->se2, 0);
        if (monster->effect2 != 0) {
            CurlingEffectManager::getSingleton()->setup(monster->effect2, data->getPos(), false);
        }
        if (monster->getKind() == 1) {
            data->active_ = 0;
        }
    }
}

bool CurlingMonsterAction::bakudaniwaReaction()
{
    if (data_ov002_02139458.magicType_ == 1) {
        return true;
    }
    return false;
}

bool CurlingMonsterAction::pinMonsterReaction(CurlingEntityData* data, dss::Fix32 power)
{
    dss::Fix32 attack = data_ov002_02139458.calcAttack();
    if (power.value >= attack.value && data->hitEntity_ == 0) {
        return false;
    }
    CurlingCollCheck::getSingleton()->setPinMormentum(data->uid_, data->hitEntity_);
    if (data->pinHit_ == 0) {
        data->pinHit_ = 1;
        data->moveFrames_ = data_ov002_021392c8.pinMoveFrame_;
        int motion = 0;
        for (unsigned int i = 0; i < dq6::level::CurlingPinMotion::binary_.record_; i++) {
            if (dss::Fix32(data->speed_) >= dss::Fix32(dq6::level::CurlingPinMotion::getRecord(i)->power)) {
                motion = i;
            }
        }
        data->pinMotion_ = motion;
        if (dq6::level::CurlingPinMotion::getRecord(motion)->effect != 0) {
            CurlingEffectManager::getSingleton()->setup(dq6::level::CurlingPinMotion::getRecord(motion)->effect, data->getPos(), false);
        }
        SoundManager::playSe(dq6::level::CurlingPinMotion::getRecord(motion)->se, 0);
        dq6::level::CurlingMonster* monster = dq6::level::CurlingMonster::getRecord(data_ov002_021392c8.getCourseParaFromId(data->uid_)->index);
        if ((signed char)(dq6::level::CurlingPinMotion::getRecord(data->pinMotion_)->flags09 & 1)) {
            data_ov002_021392c8.addScore(monster->score + dq6::level::CurlingPinMotion::getRecord(motion)->score);
            data_ov002_021392c8.bustCount_++;
        } else {
            data_ov002_021392c8.addScore(dq6::level::CurlingPinMotion::getRecord(motion)->score);
        }
        data->motionWait_ = (signed char)((dq6::level::CurlingPinMotion::getRecord(motion)->flags09 & 0x78) >> 3);
        int base = (signed char)((dq6::level::CurlingPinMotion::getRecord(motion)->flags09 & 6) >> 1);
        int count = DssRand::rand((signed char)((dq6::level::CurlingPinMotion::getRecord(motion)->flags0A & 0xf0) >> 4) - base + 1);
        data->motionRepeat_ = count + (signed char)((dq6::level::CurlingPinMotion::getRecord(motion)->flags09 & 6) >> 1);
        int negative = 0;
        if (data->momentum_.vx < dss::Fix32(0L)) {
            negative = 1;
        }
        data->directionOffset_ = negative;
        if (data->motionWait_ == 0) {
            int rest = data->motionRepeat_;
            if (rest != 0) {
                int stop = (signed char)(dq6::level::CurlingPinMotion::getRecord(motion)->flags0A & 0xf);
                data->animation_ = stop + data->directionOffset_;
                data->motionRepeat_ = rest - 1;
            }
        }
    }
    return true;
}

bool CurlingMonsterAction::attackMonsterReaction(dss::Fix32 power)
{
    dss::Fix32 attack = data_ov002_02139458.calcAttack();
    if (power.value < attack.value) {
        return true;
    }
    return false;
}

bool CurlingMonsterAction::magicMonsterReaction(int type, int level)
{
    if (type == data_ov002_02139458.magicType2_ && level <= data_ov002_02139458.magicLevel2_) {
        return true;
    }
    return false;
}

}
