#pragma thumb on
#include "ov001/town/player/TownActionJump.hpp"
#include "ov001/town/player/TownActionBase.hpp"
#include "ov001/town/player/TownPlayerActionInfo.hpp"
#include "ov001/town/TownActionCalculate.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/fld/Coll.hpp"
#include "main/sound/SoundManager.hpp"

inline void FldCollision::clearSurfaceByType(int type)
{
    surfaceType_[type] = -1;
}

inline void twn::TownStageManager::clearHitSurfaceIdByType(int type)
{
    coll_.clearSurfaceByType(type);
}

static inline void setFallSpeed(dss::Fix32 speed)
{
    twn::g_TownPlayerActionInfo.fallSpeed_ = speed;
}

const dss::Fix32 twn::TownActionJump::jumpLength((fx32)0xccd);
const dss::Fix32 twn::TownActionJump::jumpRate((fx32)0x5000);

twn::TownActionJump::TownActionJump()
{
    jumpLength_ = jumpLength;
    jumpRate_ = jumpRate;
    jumpFrame_ = 60;
    mode_ = 0;
}

void twn::TownActionJump::setupAction()
{
    isActionEnd_ = 0;
    padInput_ = 1;
    mode_ = 0;
    surfaceId_ = TownStageManager::getSingleton()->getHitSurfaceIdByType(21);
    dss::Fix32Vector3 target = TownStageManager::getSingleton()->getHitSurfacePosByType(21);
    move_.setActionMove(position_, target);
    move_.setMoveSpeed(dss::Fix32(g_TownPlayerActionInfo.walkSpeed_));
    TownStageManager::getSingleton()->clearHitSurfaceIdByType(21);
    g_TownPlayerActionInfo.jumpLock_ = 1;
}

void twn::TownActionJump::endAction()
{
    int count = TownActionBase::partyDraw_->countReal_;
    for (int i = 0; i < count; i++) {
        TownActionBase::partyDraw_->partyCharacter_[i].setShadowFlag(1);
    }
}

void twn::TownActionJump::execute()
{
    switch (mode_) {
    case 0:
        move_.execMove(position_);
        if (move_.moveUpdate() == true) {
            setMoveNormal();
        }
        break;
    case 1: {
        dss::Fix32Vector3 nowPos = position_;
        dss::Fix32Vector3 nextPos = position_;
        move_.execMove(nextPos);
        position_ = nextPos;
        int ret = TownActionCalculate::townStageColl(nowPos, nextPos, dss::Fix32(g_TownPlayerActionInfo.walkCollR_),
                                                     dss::Fix32(g_TownPlayerActionInfo.walkSearchR_),
                                                     dss::Fix32(g_TownPlayerActionInfo.walkPreCollR_));
        if (TownStageManager::getSingleton()->getHitSurfaceIdByType(21) == -1) {
            g_TownPlayerActionInfo.jumpLock_ = 0;
        }
        if (move_.moveUpdate() == true) {
            if (ret == 1 || TownStageManager::getSingleton()->getHitSurfaceIdByType(11) != -1) {
                dss::Fix32 speed((fx32)0x333);
                g_TownPlayerActionInfo.fallRequest_ = 1;
                setFallSpeed(speed);
                int polyNo = TownStageManager::getSingleton()->coll_.floorPolygonNo_;
                if (coll_GetSurface(TownStageManager::getSingleton()->stage_.m_fld.m_coll, polyNo) == -1) {
                    cmn::g_cmnPartyInfo.playFallSe_ = 0;
                }
            } else if (TownStageManager::getSingleton()->getHitSurfaceIdByType(21) == -1) {
                TownActionBase::party_->setMoveFirstFlag(true);
                TownActionBase::partyDraw_->partyCharacter_[0].setShadowFlag(1);
                mode_ = 2;
            }
        }
        break;
    }
    case 2:
        if (TownActionBase::party_->getMoveFirstFlag() == false) {
            isActionEnd_ = 1;
            padInput_ = 0;
            nextActionType_ = 0;
        }
        break;
    }
}

void twn::TownActionJump::setMoveNormal()
{
    mode_ = 1;
    dss::Fix32Vector3 target = position_;
    if ((surfaceId_ & 0xffff) >= 100) { // the ROM moves the target along x
        target.vx += jumpLength_ * jumpRate_;
    } else {
        target.vx -= jumpLength_ * jumpRate_;
    }
    dss::Fix32Vector3 dir = target - position_;
    TownActionCalculate::getIdxByVec(dirIdx_, dir);
    move_.setJumpMove(position_, target, jumpFrame_);
    int count = TownActionBase::partyDraw_->countReal_;
    for (int i = 0; i < count; i++) {
        TownActionBase::partyDraw_->partyCharacter_[i].setShadowFlag(0);
    }
    SoundManager::playSe(0x4b6, 0);
}
