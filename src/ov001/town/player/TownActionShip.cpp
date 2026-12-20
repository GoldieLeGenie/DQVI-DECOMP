#pragma ipa file
#include "ov001/town/player/TownActionShip.hpp"
#include "ov001/town/player/TownPlayerActionInfo.hpp"
#include "ov001/town/TownActionCalculate.hpp"
#include "ov001/town/TownDamageFloor.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov001/town/TownVehicleManager.hpp"
#include "main/cmn/CommonActionMoveToTarget.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/global/Global.hpp"
#include "main/status/StageTemporary.hpp"

#pragma thumb on

inline int FldCollision::getSurfacePolyNoByType(int type)
{
    return surfacePolyNo_[type];
}

inline int twn::TownStageManager::getHitPolyNoByType(int type)
{
    return coll_.getSurfacePolyNoByType(type);
}

inline void twn::TownStageManager::setAlpha(int id, int alpha)
{
    stage_.setAlpha(id, alpha);
}

inline void twn::TownStageManager::eraseObject(int uid, int flag)
{
    stage_.eraseObject(uid, flag);
}

inline void twn::TownStageManager::setPosByObjectID(int objID, dss::Fix32Vector3& pos)
{
    stage_.setPosByObjectID(objID, pos);
}

inline void twn::TownPlayerActionInfo::setNormalNpcCollR(dss::Fix32 r)
{
    normalNpcCollR_ = r;
}

void twn::TownActionShip::setupAction()
{
    TownStageManager* stage = TownStageManager::getSingleton();
    vehicle_ = &TownVehicleManager::getSingleton()->vehicle_;
    isActionEnd_ = 0;
    moveMode_ = GET_ON_SHIP;
    ctrSurfacePoly_ = -1;
    ctrSurfaceId_ = -1;
    namiAlpha_ = 0;
    shipObjectId_ = stage->getObjectIDfromMapUid(0x1f4);
    shipNamiObjectId_ = stage->getObjectIDfromMapUid(0x1f3);
    shipDirection_ = vehicle_->getDirection();
    shipPosition_ = vehicle_->getPosition();
    prevShipPosition_ = shipPosition_;
    prevShipDirection_ = shipDirection_;
    dss::Fix32 length = dss::Fix32(g_TownPlayerActionInfo.shipRadius_) + dss::Fix32(g_TownPlayerActionInfo.normalNpcR_);
    length = length * length + dss::Fix32((fx32)0x190);
    g_TownPlayerActionInfo.setNormalNpcCollR(length);
    if (g_TownPlayerActionInfo.climbUp_ != 0) {
        if (g_StageTemporary.battleReturnFlag_ == 0 && cmn::g_cmnPartyInfo.prevLocation_ == 0 && g_StageTemporary.returnGame_ == 0) {
            dss::Fix32 fix((fx32)0x1800);
            dss::Fix32Vector3 vec;
            TownActionCalculate::getDirByIdx(dirIdx_, vec);
            vec *= fix;
            position_ += vec;
        }
        position_.vy = shipPosition_.vy;
        prevShipDirection_ = dirIdx_;
        setShipPosition(position_);
        shipDirection_ = dirIdx_;
        stage->setAlpha(shipNamiObjectId_, 0x1f);
        moveMode_ = SHIP_MOVE;
    } else {
        dss::Fix32 searchL((fx32)0x159a);
        dss::Fix32Vector3 target = shipPosition_;
        cmn::gMoveToTarget.setAction(position_, target, TownPlayerAction::getOnOffSpeed, 1, 2, 5);
        moveMode_ = GET_ON_SHIP;
        padInput_ = 1;
        dockedatPos_ = shipPosition_;
        dss::Fix32Vector3 vec;
        TownActionCalculate::getDirByIdx(shipDirection_ + 0x4000, vec);
        dss::Fix32Vector3 pos = shipPosition_ + vec * searchL;
        dss::Fix32 retLen;
        int polyNo = 0;
        if (stage->getCrossPolygonOtherSurface(shipPosition_, pos, NULL, 0, polyNo, &retLen, 0) > 0) {
            dockedLen_ = retLen;
            dockedatPos_ = shipPosition_ - vec * dockedLen_;
        }
        pos = shipPosition_ - vec * searchL;
        if (stage->getCrossPolygonOtherSurface(shipPosition_, pos, NULL, 0, polyNo, &retLen, 0) > 0) {
            dockedLen_ = retLen;
            dockedatPos_ = shipPosition_ + vec * dockedLen_;
        }
    }
}

void twn::TownActionShip::endAction()
{
    dss::Fix32 rr = dss::Fix32(g_TownPlayerActionInfo.normalNpcR_) * dss::Fix32(g_TownPlayerActionInfo.normalNpcR_) * 4 + dss::Fix32((fx32)0x190);
    g_TownPlayerActionInfo.setNormalNpcCollR(rr);
}

void twn::TownActionShip::execute()
{
    switch (moveMode_) {
    case SHIP_MOVE:
        shipMove();
        break;
    case SHIP_MOVE_TO:
        cmn::gMoveToTarget.execute();
        setShipPosition(position_);
        setDirection(dirIdx_);
        if (cmn::gMoveToTarget.update() != -1) {
            padInput_ = 0;
            cmn::g_cmnPartyInfo.rideOnType_ = 2;
            prevShipPosition_ = shipPosition_;
            shipVec_ = shipPosition_ - prevShipPosition_;
            moveMode_ = SHIP_MOVE;
        }
        break;
    case SHIP_DOCKED_AT:
        cmn::gMoveToTarget.execute();
        setShipPosition(position_);
        setDirection(dockedDirIdx_);
        if (cmn::gMoveToTarget.update() != -1 && dss::abs<short>(dockedDirIdx_ - shipDirection_) <= 200) {
            shipDirection_ = dockedDirIdx_;
            prevShipPosition_ = shipPosition_;
            prevShipDirection_ = shipDirection_;
            cmn::gMoveToTarget.setAction(position_, targetPos_, TownPlayerAction::getOnOffSpeed, 1, 0, 5);
            TownPlayerManager::getSingleton().setPartyToFirst(position_);
            TownPlayerManager::getSingleton().resetDrawPartyCount();
            moveMode_ = GET_OFF_SHIP;
        }
        break;
    case GET_ON_SHIP:
        cmn::gMoveToTarget.execute();
        setShipNamiAlpha();
        if (cmn::gMoveToTarget.update() != -1) {
            moveMode_ = SHIP_MOVE_TO;
            cmn::gMoveToTarget.setAction(position_, dockedatPos_, TownPlayerAction::getOnOffSpeed, 0, 2, 5);
        }
        break;
    case GET_OFF_SHIP:
        cmn::gMoveToTarget.execute();
        setShipNamiAlpha();
        if (cmn::gMoveToTarget.update() != -1) {
            padInput_ = 0;
            cmn::g_cmnPartyInfo.rideOnType_ = 0;
            vehicle_->setMapId(g_Global.nextMapNameId);
            vehicle_->setPosition(shipPosition_);
            vehicle_->setDirection(shipDirection_);
            nextActionType_ = 0;
            isActionEnd_ = 1;
        }
        break;
    }
}

void twn::TownActionShip::setDirection(short playerDir)
{
    TownStageManager* stage = TownStageManager::getSingleton();
    prevShipDirection_ = shipDirection_;
    if (((playerDir < 0 ? -playerDir : playerDir) <= 0x3fff || (prevShipDirection_ < 0 ? -prevShipDirection_ : prevShipDirection_) <= 0x3fff)
        && ((playerDir - prevShipDirection_ < 0) ? -(playerDir - prevShipDirection_) : (playerDir - prevShipDirection_)) < 0x7fff) {
        short tempDir = playerDir / 12 + prevShipDirection_ / 12 * 11;
        shipDirection_ = tempDir;
        stage->setMapUidRot(0x1f4, shipDirection_);
        stage->setMapUidRot(0x1f3, shipDirection_);
    } else {
        unsigned short tempDir = (unsigned short)playerDir / 12 + (unsigned short)prevShipDirection_ / 12 * 11;
        shipDirection_ = tempDir;
        stage->setMapUidRot(0x1f4, shipDirection_);
        stage->setMapUidRot(0x1f3, shipDirection_);
    }
    vehicle_->setDirection(shipDirection_);
}

void twn::TownActionShip::setShipNamiAlpha()
{
    TownStageManager* stage = TownStageManager::getSingleton();
    dss::Fix32Vector3 vec;
    vec = shipPosition_ - prevShipPosition_;
    short idx = shipDirection_ - prevShipDirection_;
    int addAlpha;
    if (dss::abs<long>(vec.lengthsq().value) > 10 || dss::abs<short>(idx) > 200) {
        addAlpha = 2;
    } else {
        addAlpha = -2;
    }
    namiAlpha_ += addAlpha;
    namiAlpha_ = dss::min<int>(namiAlpha_, 0x1f);
    namiAlpha_ = dss::max<int>(namiAlpha_, 0);
    stage->setAlpha(shipNamiObjectId_, namiAlpha_);
}

void twn::TownActionShip::setShipPosition(dss::Fix32Vector3& pos)
{
    TownStageManager* stage = TownStageManager::getSingleton();
    stage->setPosByObjectID(shipObjectId_, pos);
    stage->setPosByObjectID(shipNamiObjectId_, pos);
    stage->setPosByObjectID(g_TownPlayerActionInfo.shipSubUid_, pos);
    shipPosition_ = pos;
    shipNamiPosition_ = pos;
    vehicle_->setPosition(shipPosition_);
}

void twn::TownActionShip::shipMove()
{
    TownStageManager* stage = TownStageManager::getSingleton();
    dss::Fix32Vector3 tempPos;
    dss::Fix32Vector3 nowPos;
    dss::Fix32Vector3 nextPos;
    prevShipPosition_ = shipPosition_;
    nowPos = position_;
    nextPos = nowPos;
    TownActionCalculate::normalMove(nextPos, dirIdx_, TownPlayerAction::shipSpeed);
    TownActionCalculate::townCharaColl(nowPos, nextPos, g_TownPlayerActionInfo.shipRadius_);
    TownActionCalculate::townShipStageColl(nowPos, nextPos, g_TownPlayerActionInfo.shipRadius_, g_TownPlayerActionInfo.shipRadius_, g_TownPlayerActionInfo.shipRadius_);
    nextPos.vy = nowPos.vy;
    setShipPosition(nextPos);
    setDirection(dirIdx_);
    setShipNamiAlpha();
    if (nowPos.vx != nextPos.vx || nowPos.vz != nextPos.vz) {
        ctrSurfacePoly_ = -1;
        ctrSurfaceId_ = -1;
    }
    position_ = nextPos;
    vehicle_->setMapId(g_Global.nextMapNameId);
    vehicle_->setPosition(shipPosition_);
    vehicle_->setDirection(shipDirection_);
    if (ctrSurfaceId_ == -1) {
        ctrSurfaceId_ = stage->getHitSurfaceIdByType(0xc);
        ctrSurfacePoly_ = stage->getHitPolyNoByType(0xc);
    }
    if (checkGetDown() != true) {
        g_TownPlayerActionUtil.execSetDoorInfo();
        TownDamageFloor::getSingleton().checkDamageFloor(nowPos, nextPos);
    }
}

/* as in DQ V TownActionShip::update: at -O4 the idx2 arithmetic is sunk past the first abs() call */
#pragma push
#pragma optimization_level 3
bool twn::TownActionShip::checkGetDown()
{
    shipVec_ = shipPosition_ - prevShipPosition_;
    dss::Fix32Vector3 surfaceDir;
    dss::Fix32Vector3 surfacePos;
    if (TownActionCalculate::checkGetDownShip(position_, dirIdx_, targetPos_, surfaceDir, surfacePos, g_TownPlayerActionInfo.vehicleGetDownR_) == true) {
        dss::Fix32 fixOne((fx32)0x1000);
        dss::Fix32Vector3 vec = shipPosition_ - surfacePos;
        vec.vy = 0L;
        dockedLen_ = surfaceDir * vec - fixOne;
        dockedatPos_ = position_ - surfaceDir * dockedLen_;
        short idx = 0;
        TownActionCalculate::getIdxByVec(idx, surfaceDir);
        short idx1 = idx + 0x4000 - shipDirection_;
        short idx2 = idx - 0x4000 - shipDirection_;
        short tIdx;
        if (dss::abs<short>(idx1) < dss::abs<short>(idx2)) {
            tIdx = idx + 0x4000;
        } else {
            tIdx = idx - 0x4000;
        }
        dockedDirIdx_ = tIdx;
        cmn::gMoveToTarget.setAction(shipPosition_, dockedatPos_, TownPlayerAction::getOnOffSpeed / 3, 0, 2, 5);
        padInput_ = 1;
        moveMode_ = SHIP_DOCKED_AT;
        return true;
    }
    return false;
}
#pragma pop

bool twn::TownActionShip::checkCharaTalk()
{
    if (ctrSurfaceId_ != -1) {
        dss::Fix32Vector3 pos;
        dss::Fix32Vector3 vec;
        TownActionCalculate::getDirByIdx(dirIdx_, vec);
        pos = position_ + vec;
        if (TownActionCalculate::checkIkadaTalk(pos, dirIdx_, ctrSurfaceId_, ctrSurfacePoly_, false) == true) {
            return true;
        }
    }
    return false;
}

void twn::TownActionShip::setShipDataByScript(int nameId, dss::Fix32Vector3& pos, short idx)
{
    TownStageManager* stage = TownStageManager::getSingleton();
    vehicle_->setMapId(nameId);
    vehicle_->setPosition(pos);
    vehicle_->setDirection(idx);
    if (nameId == g_Global.nextMapNameId) {
        shipPosition_ = pos;
        shipNamiPosition_ = pos;
        prevShipPosition_ = pos;
        shipDirection_ = idx;
        prevShipDirection_ = idx;
        shipObjectId_ = stage->getObjectIDfromMapUid(0x1f4);
        stage->setPosByObjectID(shipObjectId_, shipPosition_);
        stage->setPosByObjectID(g_TownPlayerActionInfo.shipSubUid_, pos);
    } else {
        stage->eraseObject(0x1f4, true);
        shipObjectId_ = -1;
    }
}
