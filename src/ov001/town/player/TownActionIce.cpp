#include "ov001/town/player/TownActionIce.hpp"
#include "ov001/town/player/TownPlayerActionInfo.hpp"
#include "ov001/town/TownActionCalculate.hpp"
#include "ov001/town/TownDamageFloor.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"

#pragma thumb on

void twn::TownActionIce::setupAction()
{
    isActionEnd_ = 0;
    end_ = 0;
    padInput_ = 1;
    if (g_TownPlayerActionInfo.climbUp_ == 1) {
        count_ = cmn::g_cmnPartyInfo.iceCount_;
        startPos_ = cmn::g_cmnPartyInfo.iceStartPos_;
    } else {
        dirIdx_ = (dirIdx_ + (dirIdx_ < 0 ? -0x2000 : 0x2000)) / 0x4000;
        dirIdx_ = dirIdx_ << 14;
        count_ = 0;
        startPos_ = position_;
    }
    partyDraw_->setAnimation(0);
    g_TownPlayerActionInfo.ice_ = 1;
    cmn::g_cmnPartyInfo.isOnIce_ = 1;
}

void twn::TownActionIce::endAction()
{
    partyDraw_->setAnimation(1);
    g_TownPlayerActionInfo.ice_ = 0;
    cmn::g_cmnPartyInfo.isOnIce_ = 0;
    TownDamageFloor::getSingleton().checkDamageFloor(position_, position_);
}

void twn::TownActionIce::execute()
{
    dss::Fix32Vector3 nowPos = position_;
    dss::Fix32Vector3 nextPos;
    if (end_ == 0) {
        dss::Fix32Vector3 vec;
        TownActionCalculate::getVec4ByIdx(dirIdx_, vec);
        nextPos = position_ + vec * dss::Fix32(g_TownPlayerActionInfo.walkSpeed_);
        nextPos.vy += dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
        nowPos.vy += dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
        g_TownPlayerActionInfo.fallRequest_ = TownActionCalculate::townStageColl(nowPos, nextPos, g_TownPlayerActionInfo.walkCollR_, g_TownPlayerActionInfo.walkSearchR_, g_TownPlayerActionInfo.walkPreCollR_);
        if (nowPos.vx == nextPos.vx && nowPos.vz == nextPos.vz) {
            end_ = 1;
            count_ = 5;
        }
        nextPos.vy -= dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
        nowPos.vy -= dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
        position_ = nextPos;
    }
    if (TownStageManager::getSingleton()->getHitSurfaceIdByType(13) == -1) {
        end_ = 1;
        count_ = 5;
    }
    if (end_ == 1 && count_ >= 5) {
        padInput_ = 0;
        isActionEnd_ = 1;
        nextActionType_ = 0;
    }
    g_TownPlayerActionUtil.upKaidanLinkLock();
    if (g_TownPlayerActionUtil.execSetDoorInfo() != 1) {
        TownDamageFloor::getSingleton().checkDamageFloor(nowPos, nextPos);
        count_++;
    }
}

// The town damage colors (TownPlayerManager::getDamageColor) are packed in one .rodata section here (this TU is not
// "#pragma ipa file": with ipa each constant would get its own 4-aligned section).
const unsigned short twn::TownPartyDraw::colorYogan = 0x2959;
const unsigned short twn::TownPartyDraw::colorDoku = 0x48f2;
const unsigned short twn::TownPartyDraw::colorBarrier = 0x1e52;
