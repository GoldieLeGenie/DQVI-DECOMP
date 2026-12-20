#pragma ipa file
#pragma thumb on
#include "ov001/town/player/TownActionClimb.hpp"
#include "ov001/town/player/TownActionBase.hpp"
#include "ov001/town/player/TownPlayerActionInfo.hpp"
#include "ov001/town/TownActionCalculate.hpp"
#include "ov001/town/TownDamageFloor.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "main/cmn/CommonActionMoveToTarget.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/dss/Matrix43.hpp"
#include "main/fld/Coll.hpp"

inline void FldCollision::setHitSurfaceByType(int type, int id)
{
    surfaceType_[type] = id;
}

inline void twn::TownStageManager::setHitSurfaceIdByType(int type, int id)
{
    coll_.setHitSurfaceByType(type, id);
}

inline int twn::TownStageManager::getCollPolyByPolyNo(int polyNo, COLL_POLY* coll)
{
    return stage_.collGetPoly(polyNo, coll);
}

inline bool twn::TownStageManager::getPolyPos(dss::Fix32Vector3* pos, int polyNo)
{
    return stage_.collGetPolygonPos(polyNo, pos);
}

inline int twn::TownPlayerManager::getPadInput()
{
    return *(int*)((char*)this + 0x15D8);   // DQ VI: player_ (0x1554) padInput_
}

inline int twn::TownPlayerManager::getDirInput()
{
    return *(int*)((char*)this + 0x15DC);   // DQ VI: player_ (0x1554) dirInput_
}

void twn::TownActionClimb::setupAction()
{
    isActionEnd_ = 0;
    dirIdx_ = (short)0x8000;
    if (cmn::g_cmnPartyInfo.isClimbing_ == 1) {
        TownStageManager::getSingleton()->setHitSurfaceIdByType(23, cmn::g_cmnPartyInfo.climbSurfaceId_);
    }
    if (TownActionBase::party_->getMoveFirstFlag() == true) {
        dss::Fix32Vector3 pos = position_;
        pos.vz.value -= 0x1000;
        int surface[4] = {-1};
        for (int i = 0; i < 4; i++) {
            surface[i] = -1;
        }
        int polyNo[4] = {-1};
        for (int i = 0; i < 4; i++) {
            polyNo[i] = -1;
        }
        TownStageManager::getSingleton()->setCrossSurfaceAll(position_, pos, surface, polyNo, 4, 1);
        for (int i = 0; i < 4; i++) {
            if (surface[i] != -1 && (surface[i] & 0xffff0000) == 0x170000) {
                dss::Fix32Vector3 polyPos;
                if (TownStageManager::getSingleton()->getPolyPos(&polyPos, polyNo[i])) {
                    position_.vz = polyPos.vz + dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
                }
            }
        }
        mode_ = 3;
        padInput_ = 1;
        TownActionBase::partyDraw_->shadow_ = 1;
    } else if (g_TownPlayerActionInfo.climbUp_ != 0) {
        dss::Fix32 speed = dss::Fix32(g_TownPlayerActionInfo.walkSpeed_) / 2;
        dss::Fix32Vector3 target = TownStageManager::getSingleton()->getHitSurfacePosByType(23);
        target.vz += dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
        target.vy = position_.vy;
        target.vy.value -= 0x800;
        cmn::gMoveToTarget.setAction(position_, target, speed, 0, 0, 0);
        mode_ = 2;
        padInput_ = 1;
    } else {
        dss::Fix32Vector3 pos = position_;
        pos.vz.value -= 0x1000;
        int surface[4] = {-1};
        for (int i = 0; i < 4; i++) {
            surface[i] = -1;
        }
        int polyNo[4] = {-1};
        for (int i = 0; i < 4; i++) {
            polyNo[i] = -1;
        }
        TownStageManager::getSingleton()->setCrossSurfaceAll(position_, pos, surface, polyNo, 4, 1);
        for (int i = 0; i < 4; i++) {
            if (surface[i] != -1 && (surface[i] & 0xffff0000) == 0x10000) {
                for (int j = 0; j < 4; j++) {
                    int type = surface[j];
                    int kind = type & 0xffff0000;
                    if (type != -1 && kind == 0x170000) {
                        COLL_POLY coll;
                        TownStageManager::getSingleton()->getCollPolyByPolyNo(polyNo[j], &coll);
                        if (position_.vy.value < (coll.bbox[0].y + coll.bbox[1].y) / 2) {
                            position_.vy += TownPlayerAction::rageSurfaceR;
                        } else {
                            position_.vy -= TownPlayerAction::rageSurfaceR;
                        }
                        position_.vz.value = (coll.bbox[0].z + coll.bbox[1].z) / 2;
                        position_.vz += dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
                        break;
                    }
                }
                break;
            }
        }
        mode_ = 0;
        TownActionBase::partyDraw_->shadow_ = 1;
    }
    TownActionBase::partyDraw_->setAnimation(0);
    g_TownPlayerActionInfo.fallRequest_ = 0;
    g_TownPlayerActionInfo.climbUp_ = 0;
    cmn::g_cmnPartyInfo.isClimbing_ = 1;
    g_TownPlayerActionInfo.climbEndSteps_ = 0;
    g_TownPlayerActionInfo.climbEndShadow_ = 1;
}

void twn::TownActionClimb::execute()
{
    switch (mode_) {
    case 3:
        if (TownActionBase::party_->getMoveFirstFlag() == false) {
            mode_ = 0;
            padInput_ = 0;
        }
        break;
    case 0:
        normalMove();
        break;
    case 2:
        cmn::gMoveToTarget.execute();
        dirIdx_ = (short)0x8000;
        if (cmn::gMoveToTarget.update() != -1) {
            TownActionBase::partyDraw_->shadow_ = 1;
            mode_ = 0;
            padInput_ = 0;
        }
        break;
    case 1: {
        cmn::gMoveToTarget.execute();
        short dir = dirIdx_;
        if (cmn::gMoveToTarget.update() != -1) {
            dirIdx_ = dir;
            padInput_ = 0;
            nextActionType_ = 0;
            isActionEnd_ = 1;
        }
        break;
    }
    }
    if (cmn::g_cmnPartyInfo.position_ != cmn::g_cmnPartyInfo.startPos_) {
        TownActionBase::partyDraw_->setAnimation(1);
    } else {
        TownActionBase::partyDraw_->setAnimation(0);
    }
    g_TownPlayerActionInfo.climbEndSteps_ = 0;
}

dss::Fix32Vector3 twn::TownActionClimb::getMoveVector(unsigned short dirIdx)
{
    dss::Fix32Vector3 vec;
    vec.vx.value = 0;
    vec.vy.value = 0x1000;
    vec.vz.value = 0;
    dss::Matrix43 mtx;
    mtx.setRotZ(-dirIdx);
    vec = mtx * vec;
    vec.vz = 0L;
    return vec;
}

void twn::TownActionClimb::endAction()
{
    TownDamageFloor::getSingleton().checkDamageFloor(position_, position_);
    TownPlayerManager::getSingleton().setShadowExec(false);
    cmn::g_cmnPartyInfo.isClimbing_ = 0;
    g_TownPlayerActionInfo.clearActionInfo();
}

void twn::TownActionClimb::normalMove()
{
    dss::Fix32Vector3 move;
    dss::Fix32Vector3 nowPos = position_;
    dss::Fix32Vector3 nextPos = position_;
    if (TownPlayerManager::getSingleton().getPadInput() != 0) {
        move = getMoveVector(TownPlayerManager::getSingleton().getDirInput());
        move *= dss::Fix32(g_TownPlayerActionInfo.walkSpeed_);
        nextPos += move;
    }
    g_TownPlayerActionInfo.climbPosZ_ = dss::Fix32(position_.vz);
    position_.vy = nextPos.vy;
    int ret = TownActionCalculate::townStageColl(nowPos, nextPos, dss::Fix32(g_TownPlayerActionInfo.walkCollR_),
                                                 dss::Fix32(g_TownPlayerActionInfo.walkSearchR_),
                                                 dss::Fix32(g_TownPlayerActionInfo.walkPreCollR_));
    position_.vx = nextPos.vx;
    cmn::g_cmnPartyInfo.climbSurfaceId_ = TownStageManager::getSingleton()->getHitSurfaceIdByType(23);
    int surface[4] = {-1};
    for (int i = 0; i < 4; i++) {
        surface[i] = -1;
    }
    dss::Fix32Vector3 pos = position_;
    pos.vz.value -= 0x1000;
    TownStageManager::getSingleton()->setCrossSurfaceAll(position_, pos, surface, 4, 1);
    TownDamageFloor::getSingleton().checkDamageFloor(position_, position_);
    int wall = 0;
    for (int i = 0; i < 4; i++) {
        if ((surface[i] & 0xffff0000) == 0x170000) {
            if (surface[i] & 2) {
                dss::Fix32Vector3 top = position_;
                top.vz -= dss::Fix32(g_TownPlayerActionInfo.walkCollR_) * 2;
                top.vy += dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
                dss::Fix32 height;
                dss::Fix32Vector3 floor = TownStageManager::getSingleton()->compute(top, top, dss::Fix32(g_TownPlayerActionInfo.walkCollR_),
                                                                                    dss::Fix32(g_TownPlayerActionInfo.walkSearchR_),
                                                                                    dss::Fix32(g_TownPlayerActionInfo.walkPreCollR_), height);
                if (TownStageManager::getSingleton()->coll_.floorPolygonNo_ != -1) {
                    if (height > TownPlayerAction::rageSurfaceR * -1 && move.vy > dss::Fix32(0L)) {
                        top = floor;
                        top.vy += height - dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
                        dss::Fix32 speed = dss::Fix32(g_TownPlayerActionInfo.walkSpeed_) / 2;
                        cmn::gMoveToTarget.setAction(position_, top, speed, 0, 0, 0);
                        padInput_ = 1;
                        mode_ = 1;
                        return;
                    }
                }
            } else {
                wall = 1;
            }
        }
    }
    g_TownPlayerActionInfo.fallRequest_ = 0;
    if (wall == 0 && move.vy > dss::Fix32(0L)) {
        position_ = nowPos;
        return;
    }
    if (wall == 0 && ret == 1) {
        g_TownPlayerActionInfo.fallRequest_ = 1;
        return;
    }
    if (ret == 0) {
        bool getOff = wall == 0 || (move.vy < dss::Fix32(0L) && dss::abs<long>(nowPos.vy.value - nextPos.vy.value) <= 0x200);
        if (getOff && TownStageManager::getSingleton()->coll_.floorPolygonNo_ != -1) {
            position_.vy = nowPos.vy;
            dss::Fix32Vector3 target = nextPos;
            target.vz += dss::Fix32(g_TownPlayerActionInfo.walkCollR_) / 2;
            target.vy -= dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
            dss::Fix32 speed = dss::Fix32(g_TownPlayerActionInfo.walkSpeed_) / 2;
            cmn::gMoveToTarget.setAction(position_, target, speed, 0, 0, 0);
            padInput_ = 1;
            mode_ = 1;
            return;
        }
    }
    TownDamageFloor::getSingleton().checkDamageFloor(cmn::g_cmnPartyInfo.startPos_, position_);
    if (cmn::g_cmnPartyInfo.startPos_ != position_) {
        g_TownPlayerActionInfo.setAllMoveInfo();
    }
}
