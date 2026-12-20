#pragma thumb on
#include "ov001/town/player/TownActionFall.hpp"
#include "ov001/town/player/TownActionBase.hpp"
#include "ov001/town/player/TownPlayerActionInfo.hpp"
#include "ov001/town/TownActionCalculate.hpp"
#include "ov001/town/TownCamera.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/CommonActionMoveToTarget.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/StageTemporary.hpp"

inline int FldCollision::getSurfacePolyNoByType(int type)
{
    return surfacePolyNo_[type];
}

inline int twn::TownStageManager::getHitPolyNoByType(int type)
{
    return coll_.getSurfacePolyNoByType(type);
}

inline void FldCollision::clearSurfaceByType(int type)
{
    surfaceType_[type] = -1;
}

inline void twn::TownStageManager::clearHitSurfaceIdByType(int type)
{
    coll_.clearSurfaceByType(type);
}

inline void FldCollision::setHitSurfaceByType(int type, int id)
{
    surfaceType_[type] = id;
}

inline void twn::TownStageManager::setHitSurfaceIdByType(int type, int id)
{
    coll_.setHitSurfaceByType(type, id);
}

inline void twn::TownStageManager::searchFloorSurface(dss::Fix32Vector3& oldPos, dss::Fix32 radius, dss::Fix32 judgeLen, dss::Fix32Vector3& retVec)
{
    coll_.searchFloorSurface(oldPos, radius, judgeLen, retVec);
}

void twn::TownActionFall::setupAction()
{
    isActionEnd_ = 0;
    partyMove_ = 0;
    padInput_ = 1;
    sePlay_ = 1;
    if (cmn::g_cmnPartyInfo.playFallSe_ == 0) {
        sePlay_ = 0;
    }
    cmn::g_cmnPartyInfo.playFallSe_ = 1;
    if (g_TownPlayerActionInfo.climbUp_ != 0) {
        setDefaultAction();
    } else {
        setCollFall();
    }
    if (g_TownPlayerActionInfo.fallFromAction_ != 0) {
        counter_ = 3;
        g_TownPlayerActionInfo.fallFromAction_ = 0;
    }
    g_TownPlayerActionInfo.falling_ = 1;
    g_TownPlayerActionInfo.fallRequest_ = 1;
    TownStageManager::getSingleton()->eraseSurface(0x170002);
}

void twn::TownActionFall::endAction()
{
    padInput_ = 0;
    TownActionBase::partyDraw_->setAnimation(1);
    TownActionBase::partyDraw_->shadow_ = 0;
    g_TownPlayerActionInfo.fallRequest_ = 0;
    g_TownPlayerActionInfo.falling_ = 0;
    g_StageTemporary.exitSEEnable_ = 1;
    g_StageTemporary.setFallFlag(false);
    TownCamera::getSingleton()->setCameraLock(0);
    TownStageManager::getSingleton()->resetSurface(0x170002);
}

void twn::TownActionFall::setDefaultAction()
{
    counter_ = 0;
    moveMode_ = 0;
    dss::Fix32 height;
    cameraPos_ = position_;
    cameraPos_ = TownStageManager::getSingleton()->compute(cameraPos_, cameraPos_, dss::Fix32(g_TownPlayerActionInfo.walkCollR_),
                                                           dss::Fix32(g_TownPlayerActionInfo.walkCollR_),
                                                           dss::Fix32(g_TownPlayerActionInfo.walkPreCollR_), height);
    cameraPos_.vy += height - TownPlayerAction::fixR;
    TownCamera::getSingleton()->camera_.m_camera0.setTarget(cameraPos_);
    cmn::gMoveToTarget.setAction(position_, cameraPos_, dss::Fix32(g_TownPlayerActionInfo.fallSpeed_), 1, 0, 0);
    TownCamera::getSingleton()->setCameraLock(1);
    TownActionBase::partyDraw_->shadow_ = 1;
    TownActionBase::partyDraw_->setAnimation(0);
}

void twn::TownActionFall::setCollFall()
{
    moveMode_ = 1;
    counter_ = 0;
    g_StageTemporary.setFallFlag(true);
    g_StageTemporary.exitSEEnable_ = 0;
    TownActionBase::partyDraw_->shadow_ = 1;
    TownActionBase::partyDraw_->setAnimation(0);
    TownActionBase::party_->setMoveFirstFlag(true);
}

void twn::TownActionFall::execute()
{
    switch (moveMode_) {
    case 0:
        exexFallStart();
        break;
    case 1:
        execFallColl();
        break;
    }
    int polyNo = TownStageManager::getSingleton()->getHitPolyNoByType(23);
    if (TownStageManager::getSingleton()->getHitSurfaceIdByType(23) == -1 || g_TownPlayerActionUtil.isPolyInsideAxisX(polyNo, position_) == false) {
        g_TownPlayerActionInfo.falling_ = 0;
    }
    if (TownStageManager::getSingleton()->getExitIndex() != -1) {
        g_StageTemporary.setFallFlag(true);
        cmn::g_BasicMapLink.moveLink_ = 0;
        padInput_ = 0;
    }
    counter_++;
}

void twn::TownActionFall::setFixXZ()
{
    dss::Fix32Vector3 dir;
    dss::Fix32Vector3 side;
    TownActionCalculate::getDirByIdx(dirIdx_, dir);
    TownActionCalculate::getDirByIdx(dirIdx_ + 0x4000, side);
    dss::Fix32 speed = g_TownPlayerActionInfo.walkSpeed_;
    position_ += dir * speed;
    dss::Fix32Vector3 target = position_ + dir * speed * 6;
    int polyNo;
    if (TownStageManager::getSingleton()->checkCrossNumEraseSurface(position_, target, 0x10000, 1, polyNo) != 0) {
        vecXZ_.set(0, 0, 0);
    } else {
        vecXZ_ = dir * speed / 2;
    }
    int surface = TownStageManager::getSingleton()->getHitSurfaceIdByType(0);
    target = position_ + side * dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
    target.vy += dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
    TownStageManager::getSingleton()->clearHitSurfaceIdByType(0);
    dss::Fix32Vector3 floor;
    dss::Fix32 judgeLen((fx32)0xccd);
    TownStageManager::getSingleton()->searchFloorSurface(target, dss::Fix32(g_TownPlayerActionInfo.walkCollR_), judgeLen, floor);
    if (TownStageManager::getSingleton()->getHitSurfaceIdByType(0) == 0) {
        vecXZ_ -= side * speed;
    }
    target = position_ - side * dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
    target.vy += dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
    TownStageManager::getSingleton()->clearHitSurfaceIdByType(0);
    TownStageManager::getSingleton()->searchFloorSurface(target, dss::Fix32(g_TownPlayerActionInfo.walkCollR_), judgeLen, floor);
    if (TownStageManager::getSingleton()->getHitSurfaceIdByType(0) == 0) {
        vecXZ_ += side * speed;
    }
    TownStageManager::getSingleton()->setHitSurfaceIdByType(0, surface);
    g_TownPlayerActionInfo.fallRequest_ = 1;
}

void twn::TownActionFall::exexFallStart()
{
    if (sePlay_ == 1) {
        SoundManager::playSe(0x138, 0);
        sePlay_ = 0;
    }
    if (counter_ > 8) {
        cmn::gMoveToTarget.execute();
    }
    dss::Fix32Vector3 pos = position_;
    pos.vy += TownPlayerAction::fixR;
    dss::Fix32 height;
    TownStageManager::getSingleton()->compute(pos, pos, dss::Fix32(g_TownPlayerActionInfo.walkCollR_),
                                              dss::Fix32(g_TownPlayerActionInfo.walkCollR_),
                                              dss::Fix32(g_TownPlayerActionInfo.walkCollR_) * 2, height);
    if (TownStageManager::getSingleton()->getHitSurfaceIdByType(11) != -1) {
        setCollFall();
        counter_ = 3;
    }
    if (cmn::gMoveToTarget.update() != -1) {
        g_StageTemporary.setFallFlag(false);
        nextActionType_ = 0;
        isActionEnd_ = 1;
        padInput_ = 0;
    }
    counter_++;
}

void twn::TownActionFall::execFallColl()
{
    if (counter_ == 0) {
        setFixXZ();
    }
    if (counter_ < 3) {
        position_ += vecXZ_;
        return;
    }
    if (counter_ == 3) {
        if (sePlay_ == 1) {
            SoundManager::playSe(0x138, 0);
        }
        return;
    }
    dss::Fix32Vector3 pos = position_;
    pos.vy += TownPlayerAction::fixR;
    dss::Fix32 height;
    TownStageManager::getSingleton()->compute(pos, pos, dss::Fix32(g_TownPlayerActionInfo.walkCollR_),
                                              dss::Fix32(g_TownPlayerActionInfo.walkSearchR_),
                                              dss::Fix32(g_TownPlayerActionInfo.walkCollR_) * 2, height);
    int surface = TownStageManager::getSingleton()->getHitSurfaceIdByType(0);
    if (surface != -1) {
        if (!(height < dss::Fix32(g_TownPlayerActionInfo.fallSpeed_) * -1)) {
            goto landed;
        }
    }
    position_.vy -= dss::Fix32(g_TownPlayerActionInfo.fallSpeed_);
    return;
landed:
    position_.vy += height;
    if (partyMove_ == 0) {
        TownActionBase::party_->setMoveFirstFlag(true);
        partyMove_ = 1;
        return;
    }
    if (TownActionBase::party_->getMoveFirstFlag() == false) {
        if (surface != -1) {
            g_StageTemporary.setFallFlag(false);
        }
        padInput_ = 0;
        nextActionType_ = 0;
        isActionEnd_ = 1;
    }
}
