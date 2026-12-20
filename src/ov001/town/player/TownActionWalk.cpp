#include "ov001/town/player/TownActionWalk.hpp"
#include "ov001/town/player/TownPlayerActionInfo.hpp"
#include "ov001/town/TownActionCalculate.hpp"
#include "ov001/town/TownCharacterManager.hpp"
#include "ov001/town/TownDamageFloor.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"

#pragma thumb on

inline void twn::TownPlayerActionInfo::setNormalNpcCollR(dss::Fix32 r)
{
    normalNpcCollR_ = r;
}

void twn::TownActionWalk::setupAction()
{
    g_TownPlayerActionInfo.kaifukuLock_ = 1;
    cmn::g_cmnPartyInfo.rideOnType_ = 0;
    dss::Fix32 rr = dss::Fix32(g_TownPlayerActionInfo.normalNpcR_) * dss::Fix32(g_TownPlayerActionInfo.normalNpcR_) * 4 + dss::Fix32((fx32)0x190);
    g_TownPlayerActionInfo.setNormalNpcCollR(rr);
}

void twn::TownActionWalk::endAction()
{
    TownDamageFloor::getSingleton().checkDamageFloor(position_, position_);
}

void twn::TownActionWalk::execute()
{
    g_TownPlayerActionInfo.fallRequest_ = 0;
    short nowIdx = dirIdx_;
    dss::Fix32Vector3 nowPos = position_;
    TownActionCalculate::normalMove(position_, dirIdx_, g_TownPlayerActionInfo.walkSpeed_);
    short nextIdx = dirIdx_;
    dss::Fix32Vector3 nextPos = position_;
    if (nowPos != nextPos) {
        cmn::g_cmnPartyInfo.playerMoved_ = 1;
    } else {
        cmn::g_cmnPartyInfo.playerMoved_ = 0;
    }
    nowPos.vy += dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
    nextPos.vy += dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
    TownCharacterManager::getSingleton()->characterColl(nowPos, nextPos, g_TownPlayerActionInfo.normalNpcR_);
    g_TownPlayerActionInfo.fallRequest_ = TownActionCalculate::townStageColl(nowPos, nextPos, g_TownPlayerActionInfo.walkCollR_, g_TownPlayerActionInfo.walkSearchR_, g_TownPlayerActionInfo.walkPreCollR_);
    g_TownPlayerActionInfo.execMove(nowPos, nextPos, nowIdx, nextIdx);
    nextPos.vy -= dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
    nowPos.vy -= dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
    position_ = nextPos;
    TownDamageFloor::getSingleton().checkDamageFloor(nowPos, nextPos);
    g_TownPlayerActionUtil.execSetDoorInfo();
    g_TownPlayerActionUtil.upKaidanLinkLock();
}
