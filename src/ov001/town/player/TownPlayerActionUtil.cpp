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

// The weak dss::max<int>/dss::min<int> copies of this overlay (0x02143c88/0x02143c90): main has its own copies
// (Camera.cpp) and mwldarm keeps one weak copy for the whole link, so they are written as plain functions here.
extern "C" int dss_max_int_ov001(int a, int b);
extern "C" int dss_min_int_ov001(int a, int b);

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

twn::TownPlayerActionUtil twn::g_TownPlayerActionUtil;

void twn::TownPlayerActionUtil::setKaidanByObject(TownKaidan& kaidan, int id, dss::Fix32Vector3& pos)
{
    TownStageManager* stage = TownStageManager::getSingleton();
    COLL_POLY poly;
    int polyNo = stage->getObjWallPolyNo(id, 2);
    kaidan.objectId = id;
    stage->getCollPolyByPolyNo(polyNo, &poly);
    kaidan.center = pos;
    kaidan.pos1 = FldStage::getFx32Vector3(poly.vertex[0]);
    kaidan.pos2 = FldStage::getFx32Vector3(poly.vertex[2]);
    kaidan.normal = FldStage::getFx32Vector3(poly.normal);
}

int twn::TownPlayerActionUtil::getDoorType(int commonId)
{
    switch (commonId) {
    case 0x1130:
    case 0x1131:
    case 0x1132:
    case 0x1133:
    case 0x1134:
    case 0x1135:
    case 0x1136:
        return 1;
    case 0x1138:
    case 0x1139:
    case 0x113a:
    case 0x113b:
    case 0x113c:
    case 0x113d:
    case 0x113e:
    case 0x113f:
    case 0x1140:
    case 0x1141:
    case 0x1142:
    case 0x1143:
        return 2;
    case 0x1137:
        return 3;
    }
    return 0;
}

dq6::KEY_TYPE twn::TownPlayerActionUtil::getHaveKeyType()
{
    if (status::PartyStatusUtility::isHaveItem(0xfd) == 1) {
        return dq6::KEY_SAIGO;
    }
    if (status::PartyStatusUtility::isHaveItem(0xfc) == 1) {
        return dq6::KEY_MAHOU;
    }
    if (status::PartyStatusUtility::isHaveItem(0xfb) == 1) {
        return dq6::KEY_TOUZOKU;
    }
    return dq6::KEY_NONE;
}

dq6::KEY_TYPE twn::TownPlayerActionUtil::getDoorKeyType(int commonId)
{
    switch (commonId) {
    case 0x1130:
    case 0x1133:
    case 0x1134:
    case 0x1135:
    case 0x1136:
    case 0x1138:
    case 0x113b:
    case 0x113c:
    case 0x113d:
    case 0x113e:
    case 0x113f:
    case 0x1140:
    case 0x1142:
        return dq6::KEY_NONE;
    case 0x1131:
    case 0x1139:
        return dq6::KEY_TOUZOKU;
    case 0x1132:
    case 0x113a:
        return dq6::KEY_MAHOU;
    case 0x1137:
    case 0x1143:
        return dq6::KEY_SAIGO;
    case 0x1141:
        return dq6::KEY_ROUYA;
    }
    return dq6::KEY_NONE;
}

int twn::TownPlayerActionUtil::getDoorObjectIdBySurface()
{
    TownStageManager* stage = TownStageManager::getSingleton();
    int objectId = -1;
    int surfaceId1 = stage->getHitSurfaceIdByType(1);
    if (surfaceId1 != -1 || stage->getHitSurfaceIdByType(7) != -1) {
        dss::Fix32Vector3 surfaceNVec;
        dss::Fix32Vector3 surfacePos;
        if (surfaceId1 != -1) {
            surfaceNVec = stage->getHitSurfaceDirByType(1);
            surfacePos = stage->getHitSurfacePosByType(1);
        } else {
            surfaceNVec = stage->getHitSurfaceDirByType(7);
            surfacePos = stage->getHitSurfacePosByType(7);
        }
        dss::Fix32 length(0x1800);
        dss::Fix32Vector3 pos1 = surfacePos + surfaceNVec;
        dss::Fix32Vector3 pos2 = surfacePos - surfaceNVec * length;
        int polyNo = -1;
        const int surfaceNum = 2;
        int surface[surfaceNum] = {0x10000, 0x70000};
        stage->getCrossPolygonOtherSurface(pos1, pos2, surface, surfaceNum, polyNo, NULL, false);
        objectId = stage->getObjectID(polyNo);
    }
    return objectId;
}

int twn::TownPlayerActionUtil::getDoorObjectId()
{
    TownStageManager* stage = TownStageManager::getSingleton();
    int objectId = getDoorObjectIdBySurface();
    bool surface = true;
    if (objectId == -1) {
        surface = false;
        objectId = stage->getSearchObjectId();
    }
    if (objectId == -1) {
        return -1;
    }
    int commonId = stage->getCommonID(objectId);
    int doorType = getDoorType(commonId);
    if (doorType == 0) {
        return -1;
    }
    int mapUid = stage->getMapObjUid(objectId);
    if (mapUid == 0) {
        return -1;
    }
    COLL_POLY poly;
    int pret = stage->getCollPolyByPolyNo(stage->getSearchPolyNo(), &poly);
    if (surface == false && pret == true && doorType != 3) {
        dss::Fix32Vector3 vec1 = FldStage::getFx32Vector3(poly.normal);
        dss::Fix32Vector3 idx = stage->getMapUidRot(mapUid);
        dss::Fix32Vector3 vec2;
        TownActionCalculate::getDirByIdx(idx.vy.value, vec2);
        if (dss::abs<long>((vec1 * vec2).value) <= 0xb50) {
            return -1;
        }
    }
    if (g_TownPlayerActionInfo.getEventDoorType(mapUid) == TownPlayerActionInfo::DOOR_LOCK) {
        objectId = -1;
    }
    return objectId;
}

void twn::TownPlayerActionUtil::setupShipObject()
{
    TownStageManager* stage = TownStageManager::getSingleton();
    g_TownPlayerActionInfo.shipUid_ = stage->getObjectIDfromMapUid(500);
    g_TownPlayerActionInfo.shipSubUid_ = stage->getObjectIDfromMapUid(0x1f2);
    cmn::VehicleBase* ship = &TownVehicleManager::getSingleton()->vehicle_;
    if (g_TownPlayerActionInfo.shipUid_ == -1) {
        return;
    }
    if (cmn::g_cmnPartyInfo.rideOnType_ != 2) {
        dss::Fix32Vector3 pos;
        if (ship->getMapId() == 0) {
            pos = stage->getMapUidPos(500);
            short dir = stage->getMapUidRot(500).vy.value;
            ship->setMapId(g_Global.nextMapNameId);
            ship->setPosition(pos);
            ship->setDirection(dir);
            stage->setMapUidRot(0x1f3, dir);
        }
        int mapNameId = g_Global.nextMapNameId;
        int shipMapId = ship->getMapId();
        if (shipMapId == mapNameId) {
            pos = ship->getPosition();
            short dir = ship->getDirection();
            stage->setMapUidRot(500, dir);
            stage->setPosByObjectID(g_TownPlayerActionInfo.shipUid_, pos);
            stage->setPosByObjectID(g_TownPlayerActionInfo.shipSubUid_, pos);
            stage->setMapUidRot(0x1f3, dir);
        } else {
            stage->eraseObject(500, 1);
            stage->eraseObject(0x1f3, 1);
            stage->eraseObject(0x1f2, 1);
            g_TownPlayerActionInfo.shipUid_ = -1;
        }
        stage->setAlpha(stage->getObjectIDfromMapUid(0x1f3), 0);
    } else {
        dss::Fix32Vector3 pos;
        pos = stage->getMapUidPos(500);
        short dir = stage->getMapUidRot(500).vy.value;
        ship->setMapId(g_Global.nextMapNameId);
        ship->setPosition(pos);
        ship->setDirection(dir);
        stage->setMapUidRot(0x1f3, dir);
    }
}

void twn::TownPlayerActionUtil::setupIkadaObject()
{
    TownStageManager* stage = TownStageManager::getSingleton();
    g_TownPlayerActionInfo.ikadaUid_ = stage->getObjectIDfromMapUid(0x1ea);
    cmn::VehicleBase* raft = &TownVehicleManager::getSingleton()->raft_;
    if (g_TownPlayerActionInfo.ikadaUid_ == -1 || cmn::g_cmnPartyInfo.rideOnType_ == 2) {
        return;
    }
    dss::Fix32Vector3 pos;
    if (raft->getMapId() == 0) {
        pos = stage->getMapUidPos(0x1ea);
        raft->setMapId(g_Global.nextMapNameId);
        raft->setPosition(pos);
    }
    int mapNameId = g_Global.nextMapNameId;
    int raftMapId = raft->getMapId();
    if (raftMapId == mapNameId) {
        pos = raft->getPosition();
        stage->setPosByObjectID(g_TownPlayerActionInfo.ikadaUid_, pos);
    } else {
        stage->eraseObject(0x1ea, 1);
        g_TownPlayerActionInfo.ikadaUid_ = -1;
    }
}

int twn::TownPlayerActionUtil::execSetDoorInfo()
{
    TownStageManager* stage = TownStageManager::getSingleton();
    int objectId = getDoorObjectId();
    int ret = 0;
    if (objectId == -1) {
        g_TownPlayerActionInfo.doorObjectId_ = -1;
        return ret;
    }
    int mapUid = stage->getMapObjUid(objectId);
    int commonId = stage->getCommonID(objectId);
    if (g_TownPlayerActionInfo.doorObjectId_ == -1) {
        int messId = 0;
        dq6::KEY_TYPE haveKey = getHaveKeyType();
        dq6::KEY_TYPE doorKey = getDoorKeyType(commonId);
        TownPlayerActionInfo::DOOR_OPEN_TYPE type = g_TownPlayerActionInfo.getEventDoorType(mapUid);
        if (type == TownPlayerActionInfo::DOOR_NOT_OPEN_EVENT) {
            stage->clearHitSurfaceIdByType(1);
            stage->clearHitSurfaceIdByType(7);
            messId = g_TownPlayerActionInfo.eventMess_;
        } else if (doorKey == dq6::KEY_ROUYA) {
            if (status::PartyStatusUtility::isHaveItem(0xf9) == 1) {
                g_TownPlayerActionInfo.doorAction_ = 1;
            } else {
                messId = 0xc45a2;
                stage->clearHitSurfaceIdByType(1);
                stage->clearHitSurfaceIdByType(7);
            }
        } else if (doorKey > haveKey) {
            if (haveKey == dq6::KEY_NONE) {
                messId = 0xc45a0;
            } else {
                messId = 0xc45a2;
            }
            stage->clearHitSurfaceIdByType(1);
            stage->clearHitSurfaceIdByType(7);
        } else if (doorKey <= haveKey || type == TownPlayerActionInfo::DOOR_OPEN_EVENT) {
            g_TownPlayerActionInfo.doorAction_ = 1;
        }
        if (messId != 0) {
            TownWindowSystem::getSingleton().openSystemMessage(messId, 1);
            cmn::PartyTalk& talk = cmn::PartyTalk::getSingleton();
            talk.resetPreMessage();
            talk.setPreMessageNo(messId);
        }
        ret = 1;
    } else {
        dq6::KEY_TYPE haveKey = getHaveKeyType();
        dq6::KEY_TYPE doorKey = getDoorKeyType(commonId);
        TownPlayerActionInfo::DOOR_OPEN_TYPE type = g_TownPlayerActionInfo.getEventDoorType(mapUid);
        if (isOpenDoor(haveKey, doorKey, type) == true) {
            ret = 1;
            g_TownPlayerActionInfo.doorAction_ = ret;
        } else {
            stage->clearHitSurfaceIdByType(1);
            stage->clearHitSurfaceIdByType(7);
        }
    }
    g_TownPlayerActionInfo.doorObjectId_ = objectId;
    return ret;
}

bool twn::TownPlayerActionUtil::isOpenDoor(dq6::KEY_TYPE haveKey, dq6::KEY_TYPE doorKey, TownPlayerActionInfo::DOOR_OPEN_TYPE type)
{
    if (type == TownPlayerActionInfo::DOOR_NOT_OPEN_EVENT) {
        return false;
    }
    if (doorKey == dq6::KEY_ROUYA) {
        if (status::PartyStatusUtility::isHaveItem(0xf9)) {
            return true;
        }
        return false;
    }
    if (doorKey > haveKey) {
        return false;
    }
    if (doorKey <= haveKey || type == TownPlayerActionInfo::DOOR_OPEN_EVENT) {
        return true;
    }
    return false;
}

void twn::TownPlayerActionUtil::setupDoorObject()
{
    TownStageManager* stage = TownStageManager::getSingleton();
    if (g_StageTemporary.battleReturnFlag_ == 1 || cmn::g_cmnPartyInfo.prevLocation_ == 1) {
        return;
    }
    dss::Fix32Vector3 pos1(cmn::g_cmnPartyInfo.position_);
    pos1.vx.value += 0x46;
    pos1.vz.value += 0x46;
    pos1.vy.value += 0x64;
    short dir = cmn::g_cmnPartyInfo.dirIdx_;
    dss::Fix32Vector3 vec;
    TownActionCalculate::getDirByIdx(dir, vec);
    dss::Fix32 length(0x1800);
    dss::Fix32Vector3 pos2 = pos1 - vec * length;
    int exitIndex = util::StageLink::getTownExitIndex();
    stage->collGetPolyIDbySurfaceID(exitIndex);
    int polyNo;
    int surface[2] = {0x10000, 0x70000};
    stage->getCrossPolygonOtherSurface(pos1, pos2, surface, 2, polyNo, NULL, false);
    if (polyNo != -1) {
        int objectNo = stage->getObjectID(polyNo);
        if (objectNo != -1) {
            int commonId = stage->getCommonID(objectNo);
            int doorType = getDoorType(commonId);
            if (doorType != 0) {
                dq6::KEY_TYPE doorKey = getDoorKeyType(commonId);
                if (doorKey != dq6::KEY_ROUYA) {
                    if (doorKey > getHaveKeyType()) {
                        return;
                    }
                } else if (status::PartyStatusUtility::isHaveItem(0xf9) == 0) {
                    return;
                }
                int mapUid = stage->getMapObjUid(objectNo);
                if (mapUid != 0) {
                    if (doorType == 2) {
                        int objectNo2 = TownActionCalculate::searchPairWdoor(objectNo, NULL, NULL);
                        int mapUid2 = stage->getMapObjUid(objectNo2);
                        TownFurnitureManager::getSingleton()->openDoor(mapUid);
                        TownFurnitureManager::getSingleton()->openDoor(mapUid2);
                        stage->eraseObject(mapUid, 1);
                        stage->eraseObject(mapUid2, 1);
                    } else {
                        TownFurnitureManager::getSingleton()->openDoor(mapUid);
                        stage->eraseObject(mapUid, 1);
                    }
                }
            }
        }
    }
}

bool twn::TownPlayerActionUtil::isKaidanDown()
{
    TownStageManager* stage = TownStageManager::getSingleton();
    dss::Fix32 len(0x1333);
    int surface[2];
    surface[0] = 0x10000;
    surface[1] = 0x70000;
    int polyNo;
    dss::Fix32 dist;
    dss::Fix32Vector3 end(cmn::g_cmnPartyInfo.position_);
    dss::Fix32Vector3 start(cmn::g_cmnPartyInfo.position_);
    end.vz += len;
    stage->getCrossPolygonOtherSurface(start, end, surface, 2, polyNo, NULL, false);
    int objectId = stage->getObjectID(polyNo);
    int commonId = stage->getCommonID(objectId);
    if (commonId == 0x1194 || commonId == 0x1195) {
        int exitIndex = util::StageLink::getTownExitIndex();
        if (exitIndex == -1) {
            return false;
        }
        int exitPoly = stage->collGetPolyIDbySurfaceID(exitIndex);
        if (exitPoly == -1) {
            return false;
        }
        COLL_POLY poly;
        stage->getCollPolyByPolyNo(exitPoly, &poly);
        if (poly.normal.y < 0x165 || poly.normal.y > 0xff0) {
            return false;
        }
        g_TownPlayerActionInfo.kaidanPolyNo_ = polyNo;
        g_TownPlayerActionInfo.kaidanObjId_ = objectId;
        return true;
    }
    return false;
}

void twn::TownPlayerActionUtil::upKaidanLinkLock()
{
    TownStageManager* stage = TownStageManager::getSingleton();
    dss::Fix32Vector3 surfaceNVec;
    int surfaceId = stage->getHitSurfaceIdByType(1);
    if (surfaceId != -1) {
        surfaceNVec = stage->getHitSurfaceDirByType(1);
    } else {
        surfaceId = stage->getHitSurfaceIdByType(7);
        if (surfaceId != -1) {
            surfaceNVec = stage->getHitSurfaceDirByType(7);
        }
    }
    if (surfaceId != -1) {
        dss::Fix32Vector3 up(0.0f, 1.0f, 0.0f);
        dss::Fix32 max(0xd9a);
        dss::Fix32 min(0x400);
        surfaceNVec.normalize();
        dss::Fix32 dot = surfaceNVec * up;
        if (dot > min && dot < max) {
            cmn::g_BasicMapLink.moveLink_ = 1;
        }
    }
}

int twn::TownPlayerActionUtil::getInpasMapObj()
{
    TownStageManager* stage = TownStageManager::getSingleton();
    int mapUid = stage->getMapObjUid(g_TownPlayerActionInfo.searchObjectId_);
    dss::Fix32Vector3 pos;
    if (mapUid != 0) {
        stage->getObjectPos(g_TownPlayerActionInfo.searchObjectId_, g_TownPlayerActionInfo.searchPolyNo_, &pos);
        if (TownActionCalculate::directionCheckByPosition(cmn::g_cmnPartyInfo.position_, pos, cmn::g_cmnPartyInfo.dirIdx_, 0xc42) == true) {
            return mapUid;
        }
    } else {
        mapUid = TownExtraMapObjManager::getSingleton().checkFloorMapUid(cmn::g_cmnPartyInfo.position_);
    }
    return mapUid;
}

void twn::TownPlayerActionUtil::setIkadaDataByScript(int name, dss::Fix32Vector3& pos)
{
    TownStageManager* stage = TownStageManager::getSingleton();
    cmn::VehicleBase* raft = &TownVehicleManager::getSingleton()->raft_;
    raft->setMapId(name);
    raft->setPosition(pos);
    if (name == g_Global.nextMapNameId) {
        g_TownPlayerActionInfo.ikadaUid_ = stage->getObjectIDfromMapUid(0x1ea);
        stage->setPosByObjectID(g_TownPlayerActionInfo.ikadaUid_, pos);
    } else {
        stage->eraseObject(0x1ea, 1);
        g_TownPlayerActionInfo.ikadaUid_ = -1;
    }
}

bool twn::TownPlayerActionUtil::isPolyInsideAxisX(int polyNo, dss::Fix32Vector3& pos)
{
    COLL_POLY poly;
    if (TownStageManager::getSingleton()->getCollPolyByPolyNo(polyNo, &poly) == -1) {
        return false;
    }
    if (dss_min_int_ov001(poly.bbox[0].x, poly.bbox[1].x) > pos.vx.value || dss_max_int_ov001(poly.bbox[0].x, poly.bbox[1].x) < pos.vx.value) {
        return false;
    }
    return true;
}

extern "C" int dss_max_int_ov001(int a, int b)
{
    return (a > b) ? a : b;
}

extern "C" int dss_min_int_ov001(int a, int b)
{
    return (a < b) ? a : b;
}
