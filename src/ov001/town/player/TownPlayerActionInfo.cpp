#pragma ipa file
#include "ov001/town/player/TownPlayerActionInfo.hpp"
#include "ov001/town/player/TownActionKaidan.hpp"
#include "ov001/town/TownActionCalculate.hpp"
#include "ov001/town/TownExtraMapObjManager.hpp"
#include "ov001/town/TownFurniture.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov001/town/TownVehicleManager.hpp"
#include "ov001/town/TownWindowSystem.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/fld/Coll.hpp"
#include "main/global/Global.hpp"
#include "main/global/StageLink.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/StageTemporary.hpp"

#pragma thumb on

namespace twn {
    // DQ VI (iOS twn::TownGimmickManager), layout not known yet
    struct TownGimmickManager {
        static TownGimmickManager& getSingleton();
        int getNextAction();
    };
}

inline int FldCollision::getFloorMapUid()
{
    return floorMapUid_;
}

inline int FldCollision::getFloorSurfaceId()
{
    return floorSurfaceId_;
}

inline void FldCollision::clearSurfaceByType(int type)
{
    surfaceType_[type] = -1;
}

inline int fld::FLDObject::CollGetPolyNoBySurface(int surface_id, int start)
{
    return coll_GetPolyNoBySurface(m_coll, surface_id, start);
}

inline int FldStage::collGetObjId(int polygonNo)
{
    return coll_GetObjId(m_fld.m_coll, polygonNo);
}

inline int twn::TownStageManager::getSearchObjectId()
{
    return coll_.getSearchObjectId();
}

inline int twn::TownStageManager::getSearchPolyNo()
{
    return coll_.getSearchPolyNo();
}

inline int twn::TownStageManager::getFloorMapUid()
{
    return coll_.getFloorMapUid();
}

inline int twn::TownStageManager::getFloorSurfaceId()
{
    return coll_.getFloorSurfaceId();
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

inline int twn::TownStageManager::getMapObjUid(int obj_id)
{
    return stage_.m_fld.GetMapObjUid(obj_id);
}

inline int twn::TownStageManager::collGetPolyIDbySurfaceID(int surfaceID)
{
    return stage_.m_fld.CollGetPolyNoBySurface(surfaceID, 0);
}

inline int twn::TownStageManager::getCollPolyByPolyNo(int polyNo, COLL_POLY* coll)
{
    return stage_.collGetPoly(polyNo, coll);
}

inline int twn::TownStageManager::getObjWallPolyNo(int objectId, int No)
{
    return stage_.getObjWallPolyNo(objectId, No);
}

inline void twn::TownStageManager::clearHitSurfaceIdByType(int type)
{
    coll_.clearSurfaceByType(type);
}

inline void twn::TownStageManager::setPosByObjectID(int objID, dss::Fix32Vector3& pos)
{
    stage_.setPosByObjectID(objID, pos);
}

inline void twn::TownStageManager::eraseObject(int uid, int flag)
{
    stage_.eraseObject(uid, flag);
}

inline void twn::TownStageManager::setAlpha(int id, int alpha)
{
    stage_.setAlpha(id, alpha);
}

twn::TownPlayerActionInfo twn::g_TownPlayerActionInfo;

const dss::Fix32 twn::TownPlayerActionInfo::walkSpeed(0x19a);
const dss::Fix32 twn::TownPlayerActionInfo::walkCollR(0x59a);
const dss::Fix32 twn::TownPlayerActionInfo::normalNpcCollR(0x666);
const dss::Fix32 twn::TownPlayerActionInfo::walkSearchR(0x666);
const dss::Fix32 twn::TownPlayerActionInfo::walkPreCollR(0x800);
const dss::Fix32 twn::TownPlayerActionInfo::ikadaR(0x948);
const dss::Fix32 twn::TownPlayerActionInfo::vehicleGetDownR(0x785);
const dss::Fix32 twn::TownPlayerActionInfo::vehicleGetOnR(0xf0a);
const dss::Fix32 twn::TownPlayerActionInfo::shipR(0x159a);
const dss::Fix32 twn::TownPlayerActionInfo::moveSpaSpeed(0x66);
const dss::Fix32 twn::TownPlayerActionInfo::fallSpeed(0x225);
const dss::Fix32 twn::TownPlayerActionInfo::defaultDistance(0x666);


twn::TownPlayerActionInfo::TownPlayerActionInfo()
{
    walkSpeed_ = walkSpeed;
    walkCollR_ = walkCollR;
    walkPreCollR_ = walkPreCollR;
    normalNpcR_ = normalNpcCollR;
    walkSearchR_ = walkSearchR;
    ikadaRadius_ = ikadaR;
    vehicleGetDownR_ = vehicleGetDownR;
    getOnRadius_ = vehicleGetOnR;
    shipRadius_ = shipR;
    moveSpaSpeed_ = moveSpaSpeed;
    fallSpeed_ = fallSpeed;
    defaultDistance_ = defaultDistance;
    normalNpcCollR_ = normalNpcR_ * normalNpcR_ * 4 + dss::Fix32(0x190);
    fallRequest_ = 0;
    fallFromAction_ = 0;
    falling_ = 0;
    jumpLock_ = 0;
    spa_ = 0;
    ice_ = 0;
    ruraFailed_ = 0;
    unused_7c = 0;
    eventDoorCount_ = 0;
    surfaceId5_ = -1;
    surfaceId12_ = -1;
    searchObjectId_ = -1;
    searchPolyNo_ = -1;
    floorMapUid_ = -1;
    floorSurfaceId_ = -1;
    kaidanObjId_ = -1;
    kaidanPolyNo_ = -1;
    ikadaUid_ = -1;
    shipUid_ = -1;
    shipSubUid_ = -1;
    doorObjectId_ = -1;
}

void twn::TownPlayerActionInfo::initialize()
{
    walkSpeed_ = walkSpeed;
    walkCollR_ = walkCollR;
    walkPreCollR_ = walkPreCollR;
    normalNpcR_ = normalNpcCollR;
    walkSearchR_ = walkSearchR;
    ikadaRadius_ = ikadaR;
    vehicleGetDownR_ = vehicleGetDownR;
    getOnRadius_ = vehicleGetOnR;
    shipRadius_ = shipR;
    moveSpaSpeed_ = moveSpaSpeed;
    fallSpeed_ = fallSpeed;
    defaultDistance_ = defaultDistance;
    normalNpcCollR_ = normalNpcR_ * normalNpcR_ * 4 + dss::Fix32(0x190);
    fallRequest_ = 0;
    fallFromAction_ = 0;
    falling_ = 0;
    jumpLock_ = 0;
    spa_ = 0;
    ice_ = 0;
    ruraFailed_ = 0;
    climbEndShadow_ = 0;
    unused_7c = 0;
    eventDoorCount_ = 0;
    surfaceId5_ = -1;
    surfaceId12_ = -1;
    searchObjectId_ = -1;
    searchPolyNo_ = -1;
    floorMapUid_ = -1;
    floorSurfaceId_ = -1;
    kaidanObjId_ = -1;
    kaidanPolyNo_ = -1;
    ikadaUid_ = -1;
    shipUid_ = -1;
    shipSubUid_ = -1;
    doorObjectId_ = -1;
    climbEndSteps_ = 0;
    climbPosZ_ = 0L;
}

void twn::TownPlayerActionInfo::setAllMoveInfo()
{
    surfaceId5_ = TownStageManager::getSingleton()->getHitSurfaceIdByType(5);
    surfaceId12_ = TownStageManager::getSingleton()->getHitSurfaceIdByType(12);
    searchObjectId_ = TownStageManager::getSingleton()->getSearchObjectId();
    searchPolyNo_ = TownStageManager::getSingleton()->getSearchPolyNo();
    floorMapUid_ = TownStageManager::getSingleton()->getFloorMapUid();
    floorSurfaceId_ = TownStageManager::getSingleton()->getFloorSurfaceId();
}

void twn::TownPlayerActionInfo::clearActionInfo()
{
    surfaceId12_ = -1;
    surfaceId5_ = -1;
    searchPolyNo_ = -1;
    searchObjectId_ = -1;
}

void twn::TownPlayerActionInfo::execMove(const dss::Fix32Vector3& nowPos, const dss::Fix32Vector3& nextPos, short nowIdx, short nextIdx)
{
    prevFloorSurfaceId_ = floorSurfaceId_;
    prevFloorMapUid_ = floorMapUid_;
    if (nowIdx != nextIdx) {
        surfaceId12_ = -1;
        surfaceId5_ = -1;
        searchPolyNo_ = -1;
        searchObjectId_ = -1;
    }
    if (nowPos != nextPos) {
        surfaceId12_ = -1;
        surfaceId5_ = -1;
        searchPolyNo_ = -1;
        searchObjectId_ = -1;
        floorMapUid_ = 0;
        floorSurfaceId_ = -1;
    }
    if (surfaceId12_ == -1) {
        surfaceId12_ = TownStageManager::getSingleton()->getHitSurfaceIdByType(12);
    }
    if (surfaceId5_ == -1) {
        surfaceId5_ = TownStageManager::getSingleton()->getHitSurfaceIdByType(5);
    }
    if (searchObjectId_ == -1) {
        searchObjectId_ = TownStageManager::getSingleton()->getSearchObjectId();
        searchPolyNo_ = TownStageManager::getSingleton()->getSearchPolyNo();
    }
    if (floorMapUid_ == 0) {
        floorMapUid_ = TownStageManager::getSingleton()->getFloorMapUid();
    }
    if (floorSurfaceId_ == -1) {
        floorSurfaceId_ = TownStageManager::getSingleton()->getFloorSurfaceId();
    }
    if (TownStageManager::getSingleton()->getHitSurfaceIdByType(4) == -1) {
        kaifukuLock_ = 0;
    }
    switch (TownGimmickManager::getSingleton().getNextAction()) {
    case 1:
        gimmick_ = 1;
        break;
    case 2:
        fallRequest_ = 1;
        break;
    }
}

void twn::TownPlayerActionInfo::setEventDoor(int uid, DOOR_OPEN_TYPE type)
{
    for (int i = 0; i < eventDoorCount_; i++) {
        if (uid == eventDoor_[i].uid) {
            eventDoor_[i].type = type;
            return;
        }
    }
    eventDoor_[eventDoorCount_].uid = uid;
    eventDoor_[eventDoorCount_].type = type;
    eventDoorCount_++;
}

twn::TownPlayerActionInfo::DOOR_OPEN_TYPE twn::TownPlayerActionInfo::getEventDoorType(int uid)
{
    for (int i = 0; i < eventDoorCount_; i++) {
        if (uid == eventDoor_[i].uid) {
            return eventDoor_[i].type;
        }
    }
    return DOOR_NONE;
}

twn::TownPlayerActionInfo::~TownPlayerActionInfo()
{
}
