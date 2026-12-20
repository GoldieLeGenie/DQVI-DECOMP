#include "ov001/town/player/TownActionIkada.hpp"
#include "ov001/town/TownActionCalculate.hpp"
#include "ov001/town/TownDamageFloor.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov001/town/TownVehicleManager.hpp"
#include "ov001/town/player/TownActionBase.hpp"
#include "ov001/town/player/TownPlayerActionInfo.hpp"
#include "main/global/Global.hpp"
#include "main/cmn/CommonActionMoveToTarget.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/status/StageTemporary.hpp"

#pragma thumb on

inline void twn::TownStageManager::setPosByObjectID(int objID, dss::Fix32Vector3& pos)
{
    stage_.setPosByObjectID(objID, pos);
}

inline int twn::TownStageManager::getHitPolyNoByType(int type)
{
    return coll_.surfacePolyNo_[type];
}

inline int twn::TownStageManager::boxCollCompute(dss::Fix32Vector3& nowPos, dss::Fix32Vector3& nextPos, dss::Fix32 rad, dss::Fix32Vector3* retVec)
{
    return coll_.boxCompute(nowPos, nextPos, rad, retVec);
}

inline dss::Fix32 twn::TownPlayerActionInfo::getIkadaRadius()
{
    return ikadaRadius_;
}

inline void twn::TownPlayerManager::setScriptPlayer(int flag)
{
    *(int*)((char*)this + 0x1D08) = flag;
}

void twn::TownActionIkada::setupAction()
{
    ctrSurfacePoly_ = -1;
    ctrSurfaceId_ = -1;
    counter_ = 0;
    isActionEnd_ = 0;
    vehicle_ = &TownVehicleManager::getSingleton()->raft_;
    if (g_TownPlayerActionInfo.climbUp_ != 0) {
        setDefaultAction();
        return;
    }
    dss::Fix32Vector3 ikadaPos = vehicle_->getPosition();
    dss::Fix32Vector3 target = ikadaPos;
    cmn::gMoveToTarget.setAction(position_, target, TownPlayerAction::getOnOffSpeed, 1, 1, 6);
    moveMode_ = 1;
    padInput_ = 1;
    TownDamageFloor::getSingleton().clear();
}

void twn::TownActionIkada::setDefaultAction()
{
    if (g_StageTemporary.battleReturnFlag_ == 0 && cmn::g_cmnPartyInfo.prevLocation_ == 0) {
        dss::Fix32Vector3 vec;
        dss::Fix32 fix((fx32)0x4cd);
        TownActionCalculate::getDirByIdx(dirIdx_, vec);
        vec *= fix;
        position_ += vec;
    }
    dss::Fix32Vector3 ikadaPos = TownStageManager::getSingleton()->getMapUidPos(0x1ea);
    position_.vy = ikadaPos.vy;
    if (g_StageTemporary.battleReturnFlag_ == 0) {
        position_.vy = ikadaPos.vy;
    }
    setIkadaPosition(position_);
    moveMode_ = 0;
}

void twn::TownActionIkada::execute()
{
    switch (moveMode_) {
    case 0:
        ikadaMove();
        g_TownPlayerActionUtil.execSetDoorInfo();
        break;
    case 1:
    case 2:
        cmn::gMoveToTarget.execute();
        break;
    }
    dss::Fix32Vector3 targetPos;
    switch (moveMode_) {
    case 0:
        if (ctrSurfaceId_ == -1) {
            ctrSurfaceId_ = TownStageManager::getSingleton()->getHitSurfaceIdByType(12);
            ctrSurfacePoly_ = TownStageManager::getSingleton()->getHitPolyNoByType(12);
        }
        if (TownActionCalculate::checkIkadaTalk(position_, dirIdx_, ctrSurfaceId_, ctrSurfacePoly_, false) == true) {
            break;
        }
        {
            dss::Fix32Vector3 surfaceDir;
            dss::Fix32Vector3 surfacePos;
            if (TownActionCalculate::checkGetDownIkada(position_, dirIdx_, targetPos) == true || script_ == SCRIPT_GET_OFF) {
                if (script_ == SCRIPT_GET_OFF) {
                    targetPos = scriptTarget_;
                }
                TownActionBase::party_->setAllPotition(position_);
                TownActionBase::partyDraw_->resetDrawPartyCount();
                cmn::gMoveToTarget.setAction(position_, targetPos, TownPlayerAction::getOnOffSpeed, 1, 0, 6);
                moveMode_ = 2;
                padInput_ = 1;
                counter_ = 0;
            }
        }
        break;
    case 1:
        if (cmn::gMoveToTarget.update() != -1) {
            moveMode_ = 0;
            cmn::g_cmnPartyInfo.rideOnType_ = 2;
            padInput_ = 0;
            TownDamageFloor::getSingleton().clear();
            if (script_ == SCRIPT_GET_ON) {
                TownPlayerManager::getSingleton().setScriptPlayer(false);
                script_ = SCRIPT_NONE;
            }
        }
        break;
    case 2:
        if (counter_ == 10) {
            TownDamageFloor::getSingleton();
            cmn::WalkEffect::walkCount_ = 0;
        }
        counter_++;
        if (cmn::gMoveToTarget.update() != -1) {
            nextActionType_ = 0;
            isActionEnd_ = 1;
            cmn::g_cmnPartyInfo.rideOnType_ = 0;
            padInput_ = 0;
            vehicle_->setMapId(g_Global.nextMapNameId);
            if (script_ == SCRIPT_GET_OFF) {
                script_ = SCRIPT_NONE;
                TownPlayerManager::getSingleton().setScriptPlayer(false);
            }
        }
        break;
    }
}

void twn::TownActionIkada::ikadaMove()
{
    dss::Fix32Vector3 retVec;
    dss::Fix32Vector3 nowPos;
    dss::Fix32Vector3 nextPos;
    dss::Fix32Vector3 ikadaPos = position_;
    nowPos = ikadaPos;
    TownActionCalculate::normalMove(ikadaPos, dirIdx_, TownPlayerAction::shipSpeed);
    nextPos = ikadaPos;
    nowPos.vy += dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
    nextPos.vy += dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
    TownStageManager::getSingleton()->boxCollCompute(nowPos, nextPos, g_TownPlayerActionInfo.getIkadaRadius(), &retVec);
    nextPos = retVec;
    nextPos.vy = nowPos.vy - dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
    nowPos.vy = nowPos.vy - dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
    ikadaPos = nextPos;
    position_ = nextPos;
    if (nowPos.vx != nextPos.vx || nowPos.vz != nextPos.vz) {
        ctrSurfacePoly_ = -1;
        ctrSurfaceId_ = -1;
    }
    setIkadaPosition(ikadaPos);
    TownDamageFloor::getSingleton().checkDamageFloor(nowPos, nextPos);
    g_TownPlayerActionUtil.execSetDoorInfo();
}

void twn::TownActionIkada::setIkadaPosition(dss::Fix32Vector3& pos)
{
    TownStageManager::getSingleton()->setPosByObjectID(g_TownPlayerActionInfo.ikadaUid_, pos);
    vehicle_ = &TownVehicleManager::getSingleton()->raft_;
    vehicle_->setPosition(pos);
}
