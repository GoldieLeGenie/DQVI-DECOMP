#pragma ipa file
#include "ov001/town/TownDamageFloor.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/riseup/TownRiseupManager.hpp"
#include "ov001/town/TownActionCalculate.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/PartyMoveAction.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/StageTemporary.hpp"
#include "main/sound/SoundManager.hpp"

#pragma thumb on

const dss::Fix32 TownDamageFloor::puddleHeight_(0x19a);
const dss::Fix32 TownDamageFloor::puddleDistance_(0x4cd);

// DQ VI TownPlayerManager layout
inline cmn::PartyMoveAction& getTownPartyMove(twn::TownPlayerManager& manager)
{
    return *(cmn::PartyMoveAction*)((char*)&manager + 0x1A34);
}

inline int twn::TownRiseupStorage::getSpriteNum()
{
    return spriteCounter_;
}

inline int twn::TownRiseupManager::getSpriteNum()
{
    return riseupStorage_.getSpriteNum();
}

TownDamageFloor& TownDamageFloor::getSingleton()
{
    static TownDamageFloor townDamageFloor;
    return townDamageFloor;
}

void TownDamageFloor::setup()
{
    topStride_ = 16;
    partyStride_ = 8;
    check_ = false;
    if (g_StageTemporary.battleReturnFlag_ == 0 && cmn::g_cmnPartyInfo.prevLocation_ == 0) {
        clear();
    }
}

bool TownDamageFloor::checkBarrier()
{
    return twn::TownStageManager::getSingleton()->getHitSurfaceIdByType(3) != -1;
}

bool TownDamageFloor::checkPoison()
{
    return twn::TownStageManager::getSingleton()->getHitSurfaceIdByType(2) != -1;
}

bool TownDamageFloor::checkYogan()
{
    return twn::TownStageManager::getSingleton()->getHitSurfaceIdByType(14) != -1;
}

bool TownDamageFloor::checkPuddle()
{
    return twn::TownStageManager::getSingleton()->getHitSurfaceIdByType(9) != -1;
}

bool TownDamageFloor::checkHari()
{
    return twn::TownStageManager::getSingleton()->getHitSurfaceIdByType(20) != -1;
}

void TownDamageFloor::setPuddleEffect(int index)
{
    dss::Fix32Vector3 pos = getTownPartyMove(twn::TownPlayerManager::getSingleton()).getMemberPos(index);
    short idx = getTownPartyMove(twn::TownPlayerManager::getSingleton()).getMemberDir(index);
    dss::Fix32Vector3 vec;
    twn::TownActionCalculate::getDirByIdx(idx, vec);
    pos.vy = twn::TownStageManager::getSingleton()->getHitSurfacePosByType(9).vy;
    pos.vy += puddleHeight_;
    pos += vec * puddleDistance_;
    if (twn::TownRiseupManager::getSingleton().getSpriteNum() < 6) {
        twn::TownRiseupManager::getSingleton().setupSprite(0x38d, pos, 2, 0);
    }
    if (watCounter_ == -1) {
        watCounter_ = 0;
        nextWatSe_ = 0;
        SoundManager::playSe2(0x7e, 0);
    } else {
        nextWatSe_ = 1;
    }
}

void TownDamageFloor::setPartyMemberColor(int index, dq6::WalkEffectType type)
{
    unsigned short rgb = twn::TownPlayerManager::getSingleton().getDamageColor(type);
    unsigned int mode = status::g_Party.getAccessMode();
    status::g_Party.setDisplayMode();
    int count = status::g_Party.getCount();
    int temp = -1;
    for (int i = 0; i < count; i++) {
        if (index == status::g_Party.getPlayerIndex(i)) {
            temp = i;
            break;
        }
    }
    if (status::g_StageAttribute.isCarriageEnter() && status::g_Party.carriage_) {
        if (temp > 0) {
            temp += 2;
        }
    }
    twn::TownPlayerManager::getSingleton().setMemberColor(temp, rgb);
    if (isPlaySe() == true) {
        nextSe_ = 0;
        if (type == dq6::WALK_EFFECT_BARRIER || type == dq6::WALK_EFFECT_HARI) {
            SoundManager::playSe(0x13c, 0);
        } else if (type == dq6::WALK_EFFECT_POISON) {
            SoundManager::playSe(0x13b, 0);
        } else if (type == dq6::WALK_EFFECT_YOGAN) {
            SoundManager::playSe(0x13c, 0);
        } else if (type == dq6::WALK_EFFECT_PUDDLE) {
            SoundManager::playSe2(0x7e, 0);
        }
        seCounter_ = 0;
    } else {
        setNextSe(type);
    }
    status::g_Party.setAccessMode(mode);
}

void TownDamageFloor::checkDamageFloor(dss::Fix32Vector3& nowPos, dss::Fix32Vector3& nextPos)
{
    check_ = true;
    nowPos_ = nowPos;
    nextPos_ = nextPos;
}

void TownDamageFloor::checkEncount()
{
    if (check_ == true) {
        checkWalk(nowPos_, nextPos_);
    }
    check_ = false;
}
