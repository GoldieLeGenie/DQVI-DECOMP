#pragma ipa file
#include "ov001/town/player/TownActionKaidanDown.hpp"
#include "ov001/town/player/TownPlayerActionInfo.hpp"
#include "ov001/town/TownActionCalculate.hpp"
#include "ov001/town/TownCharacterManager.hpp"
#include "ov001/town/TownDamageFloor.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/CommonCalculate.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/fld/Coll.hpp"
#include "main/global/StageLink.hpp"

#pragma thumb on

inline int FldCollision::getCollID()
{
    return id_;
}

inline void FldCollision::clearSurfaceByType(int type)
{
    surfaceType_[type] = -1;
}

inline int fld::FLDObject::CollGetPolyNoBySurface(int surface_id, int start)
{
    return coll_GetPolyNoBySurface(m_coll, surface_id, start);
}

inline void fld::FLDObject::CollEraseObjId(int obj_id)
{
    coll_EraseObjId(m_coll, obj_id);
}

inline void fld::FLDObject::CollResetObjId(int obj_id)
{
    coll_ResetObjId(m_coll, obj_id);
}

inline int FldStage::collGetObjId(int polygonNo)
{
    return coll_GetObjId(m_fld.m_coll, polygonNo);
}

inline void FldStage::eraseCollision(int objectID)
{
    m_fld.CollEraseObjId(objectID);
}

inline void FldStage::resetCollision(int objectID)
{
    m_fld.CollResetObjId(objectID);
}

inline int twn::TownStageManager::getWallCollId()
{
    return coll_.getCollID();
}

inline int twn::TownStageManager::getObjectID(int polygonNo)
{
    return stage_.collGetObjId(polygonNo);
}

inline int twn::TownStageManager::getCommonID(int objectID)
{
    if (objectID == -1) {
        return -1;
    }
    return stage_.m_fld.GetMapObjCommonId(objectID);
}

inline int twn::TownStageManager::collGetPolyIDbySurfaceID(int surfaceID)
{
    return stage_.m_fld.CollGetPolyNoBySurface(surfaceID, 0);
}

inline void twn::TownStageManager::eraseCollision(int objectID)
{
    stage_.eraseCollision(objectID);
}

inline void twn::TownStageManager::resetCollision(int objectID)
{
    stage_.resetCollision(objectID);
}

inline short twn::TownStageManager::getObjectRotIdx(int objectId)
{
    return stage_.getObjectRotIdxY(objectId);
}

inline int twn::TownStageManager::getCollPolyByPolyNo(int polyNo, COLL_POLY* coll)
{
    return stage_.collGetPoly(polyNo, coll);
}

inline void twn::TownStageManager::computeCollFloor(dss::Fix32Vector3& pos, dss::Fix32 rad, dss::Fix32Vector3 fixPos)
{
    coll_.computeCollFloor(pos, rad, fixPos);
}

inline void twn::TownStageManager::clearHitSurfaceIdByType(int type)
{
    coll_.clearSurfaceByType(type);
}

const dss::Fix32 twn::TownActionKaidanDown::kaidanSideFix((fx32)0x19a);
const dss::Fix32 twn::TownActionKaidanDown::startSearchLen((fx32)0x1333);

void twn::TownActionKaidanDown::setupAction()
{
    isActionEnd_ = 0;
    upKaidan_.objectId = downKaidan_.objectId = -1;
    kaidanBackWall_ = false;
    side1Wall_ = false;
    side2Wall_ = false;
    downKaidanFixY_ = 0L;
    int polyNo = g_TownPlayerActionInfo.kaidanPolyNo_;
    int objectNo = g_TownPlayerActionInfo.kaidanObjId_;
    TownStageManager::getSingleton()->eraseCollision(objectNo);
    int id = util::StageLink::getTownExitIndex();
    id = TownStageManager::getSingleton()->collGetPolyIDbySurfaceID(id);
    COLL_POLY coll;
    TownStageManager::getSingleton()->getCollPolyByPolyNo(id, &coll);
    kaidanArea_[0] = FldStage::getFx32Vector3(coll.bbox[0]);
    kaidanArea_[1] = FldStage::getFx32Vector3(coll.bbox[1]);
    kaidanMaxH_.value = kaidanArea_[1].vy.value - 1000;
    dss::Fix32Vector3 pos;
    TownStageManager::getSingleton()->getObjectPos(objectNo, polyNo, &pos);
    g_TownPlayerActionUtil.setKaidanByObject(downKaidan_, objectNo, pos);
    dss::Fix32Vector3 target = pos - downKaidan_.normal * startSearchLen;
    int num = TownStageManager::getSingleton()->checkCrossNum(pos, target, true);
    if (num >= 1) {
        kaidanBackWall_ = true;
    }
    side1Wall_ = setSideFix(downKaidan_.pos1, downKaidan_.pos2, pos, side1WallLine_, side1WallNormal_);
    side2Wall_ = setSideFix(downKaidan_.pos2, downKaidan_.pos1, pos, side2WallLine_, side2WallNormal_);
    short idx = TownStageManager::getSingleton()->getObjectRotIdx(objectNo);
    dirIdx_ = idx - 0x4000;
    g_TownPlayerActionInfo.climbUp_ = 0;
}

void twn::TownActionKaidanDown::execute()
{
    dss::Fix32Vector3 nowPos = position_;
    TownActionCalculate::normalMove(position_, dirIdx_, g_TownPlayerActionInfo.walkSpeed_);
    dss::Fix32Vector3 nextPos = position_;
    if (nowPos != nextPos) {
        cmn::g_cmnPartyInfo.playerMoved_ = 1;
    } else {
        cmn::g_cmnPartyInfo.playerMoved_ = 0;
    }
    nowPos.vy += dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
    nextPos.vy += dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
    TownCharacterManager::getSingleton()->characterColl(nowPos, nextPos, g_TownPlayerActionInfo.normalNpcR_);
    TownActionCalculate::townStageColl(nowPos, nextPos, g_TownPlayerActionInfo.walkCollR_, g_TownPlayerActionInfo.walkSearchR_, g_TownPlayerActionInfo.walkPreCollR_);
    nextPos.vy -= dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
    nowPos.vy -= dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
    setPlayerFixPosition(nowPos, nextPos);
    position_ = nextPos;
    TownDamageFloor::getSingleton().checkDamageFloor(nowPos, nextPos);
    cmn::g_BasicMapLink.moveLink_ = 1;
    upKaidan_.objectId = -1;
    int polyNo = TownStageManager::getSingleton()->getWallCollId();
    int objectNo = TownStageManager::getSingleton()->getObjectID(polyNo);
    if (objectNo != -1) {
        int commonId = TownStageManager::getSingleton()->getCommonID(objectNo);
        if (commonId == 0x1194 || commonId == 0x1195) {
            dss::Fix32Vector3 pos;
            TownStageManager::getSingleton()->getObjectPos(objectNo, polyNo, &pos);
            g_TownPlayerActionUtil.setKaidanByObject(upKaidan_, objectNo, pos);
        }
    }
    if (cmn::CommonCalculate::simpleAreaInCheck(kaidanArea_[0], kaidanArea_[1], position_) == false) {
        TownStageManager::getSingleton()->resetCollision(downKaidan_.objectId);
        downKaidan_.objectId = -1;
        dss::Fix32Vector3 pos(position_);
        pos.vy = kaidanMaxH_;
        pos.vy.value -= 500;
        TownStageManager::getSingleton()->computeCollFloor(pos, g_TownPlayerActionInfo.walkCollR_, position_);
        TownStageManager::getSingleton()->clearHitSurfaceIdByType(9);
        g_TownPlayerActionInfo.kaidanObjId_ = -1;
        nextActionType_ = 0;
        isActionEnd_ = 1;
    }
}

bool twn::TownActionKaidanDown::setSideFix(dss::Fix32Vector3& pos1, dss::Fix32Vector3& pos2, dss::Fix32Vector3& center, dss::Fix32Vector3& sideLine, dss::Fix32Vector3& sideNormal)
{
    bool sideWall = false;
    dss::Fix32Vector3 normal = pos1 - pos2;
    normal.vy = 0L;
    normal.normalize();
    dss::Fix32Vector3 target = center + normal * startSearchLen;
    int num = TownStageManager::getSingleton()->checkCrossNum(center, target, true);
    if (num >= 1) {
        sideWall = true;
        sideLine = center + normal * kaidanSideFix;
        sideNormal = normal;
    }
    return sideWall;
}

void twn::TownActionKaidanDown::setPlayerFixPosition(dss::Fix32Vector3& oldPos, dss::Fix32Vector3& newPos)
{
    downKaidanFixY_ = newPos.vy - kaidanMaxH_;
    if (side1Wall_ == true) {
        if (TownActionCalculate::checkLineOver(newPos, side1WallLine_, side1WallNormal_) == true) {
            dss::Fix32Vector3 vec = newPos - oldPos;
            dss::Fix32 val = side1WallNormal_ * vec;
            newPos -= side1WallNormal_ * val;
        }
    }
    if (side2Wall_ == true) {
        if (TownActionCalculate::checkLineOver(newPos, side2WallLine_, side2WallNormal_) == true) {
            dss::Fix32Vector3 vec = newPos - oldPos;
            dss::Fix32 val = side2WallNormal_ * vec;
            newPos -= side2WallNormal_ * val;
        }
    }
    if (downKaidanFixY_ >= dss::Fix32(0L)) {
        if (kaidanBackWall_ == true) {
            newPos = oldPos;
        }
        newPos.vy = kaidanMaxH_;
    }
}
