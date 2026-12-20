#include "ov001/town/player/TownActionRura.hpp"
#include "ov001/town/player/TownActionBase.hpp"
#include "ov001/town/TownCamera.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov001/town/riseup/TownRiseupManager.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/CommonActionMoveToTarget.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/dss/VramTransferManager.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/StageTemporary.hpp"
#include "ov001/town/player/TownPlayerActionInfo.hpp"

#pragma thumb on

inline void twn::TownStageManager::computeCollFloor(dss::Fix32Vector3& pos, dss::Fix32 rad, dss::Fix32Vector3 fixPos)
{
    coll_.computeCollFloor(pos, rad, fixPos);
}

// DQ VI TownPartyDraw fields (the header still has the DQ V layout)
inline void twn::TownPartyDraw::setShadowExec(bool flag)
{
    *(int*)((char*)this + 0x148C) = flag;
}

inline void twn::TownPartyDraw::setEffectPos(dss::Fix32Vector3& pos)
{
    *(dss::Fix32Vector3*)((char*)this + 0x14B0) = pos;
}

inline void twn::TownPartyDraw::setEffectPosFlag(bool flag)
{
    *(int*)((char*)this + 0x1494) = flag;
}

// DQ VI TownCamera::endCameraReset_ is at 0x148 (the header still has the DQ V layout)
inline void setEndCameraReset(TownCamera* camera, bool flag)
{
    *(int*)((char*)camera + 0x148) = flag;
}

void twn::TownActionRura::setupAction()
{
    isActionEnd_ = 0;
    counter_ = 0;
    dss::Fix32Vector3 target = position_;
    startPos_ = position_;
    tempPos_ = position_;
    target.vy += dss::Fix32((fx32)0x14000);
    short prev_dirIdx = dirIdx_;
    cmn::gMoveToTarget.setAction(position_, target, TownPlayerAction::ruraSpeed, 1, 0, 8);
    dirIdx_ = prev_dirIdx;
    TownCamera::getSingleton()->setCameraLock(true);
    padInput_ = 1;
    TownActionBase::partyDraw_->setExcute(false);
    TownActionBase::partyDraw_->resetDrawPartyCount();
    TownActionBase::partyDraw_->setShadowExec(true);
    TownActionBase::partyDraw_->setEffectPos(position_);
    TownActionBase::partyDraw_->setEffectPosFlag(true);
    if (cmn::g_cmnPartyInfo.rideOnType_ == 2) {
        TownActionBase::party_->setAllPotition(position_);
    }
    g_StageTemporary.exitSEEnable_ = 0;
    SoundManager::playSe(0x23b, 0);
    cmn::g_cmnPartyInfo.menuAction_ = 0;
}

void twn::TownActionRura::execute()
{
    position_ = tempPos_;
    cmn::gMoveToTarget.execute();
    dss::Fix32Vector3 temp = position_;
    TownStageManager::getSingleton()->computeCollFloor(temp, g_TownPlayerActionInfo.walkCollR_, temp);
    TownActionBase::partyDraw_->setEffectPos(position_);
    tempPos_ = position_;
    position_ = startPos_;
    if (counter_ == 0) {
        if (g_VramTransferManager.texVramFree_ >= 0x1000) {
            sprite_ = true;
        } else {
            sprite_ = false;
        }
    }
    if (counter_ % 12 == 0 && sprite_) {
        TownRiseupManager::getSingleton().setupSprite(RULA_EFFECT, tempPos_, false, 0);
    }
    if (cmn::gMoveToTarget.update() != -1) {
        cmn::g_cmnPartyInfo.menuAction_ = 3;
        cmn::g_BasicMapLink.setRuraLink();
        g_StageTemporary.idoLinkInFlag_ = 0;
        g_StageTemporary.idoLinkOutFlag_ = 0;
        cmn::g_cmnPartyInfo.rideOnType_ = 0;
        setEndCameraReset(TownCamera::getSingleton(), true);
    }
    counter_++;
}
