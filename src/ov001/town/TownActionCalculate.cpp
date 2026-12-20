#pragma ipa file
#include "ov001/town/TownActionCalculate.hpp"
#include "ov001/leveldata/FurnitureParam.hpp"
#include "ov001/town/TownCamera.hpp"
#include "ov001/town/TownCharacterManager.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov001/town/stage/TownExtraCollManager.hpp"
#include "main/cmn/CommonCalculate.hpp"
#include "main/dss/Camera.hpp"
#include "main/dss/Matrix43.hpp"
#include <nitro/fx/fx_atan.h>
#include "ov001/town/player/TownPlayerActionInfo.hpp"

#pragma thumb on

inline dq6::level::FurnitureParam* dq6::level::FurnitureParam::getRecord(int index)
{
    return (FurnitureParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline unsigned short dq6::level::FurnitureParam::getCommonId()
{
    return *(unsigned short*)&type;
}

inline unsigned int ExcelBinaryData::getRecordCount()
{
    return record_;
}

inline int FldCollision::getCollID()
{
    return id_;
}

inline int FldStage::collGetObjId(int polygonNo)
{
    return coll_GetObjId(m_fld.m_coll, polygonNo);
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

inline int twn::TownStageManager::getMapObjUid(int obj_id)
{
    return stage_.m_fld.GetMapObjUid(obj_id);
}

inline int twn::TownStageManager::getSurfaceByPolygonNo(int polyNo)
{
    return coll_GetSurface(stage_.m_fld.m_coll, polyNo);
}

inline short twn::TownStageManager::getObjectRotIdx(int objectId)
{
    return stage_.getObjectRotIdxY(objectId);
}

inline int twn::TownStageManager::getFrontPoly(int polyNo, int objNo)
{
    return coll_.getFrontPoly(polyNo, objNo);
}

inline bool twn::TownStageManager::getPolyPos(dss::Fix32Vector3* pos, int polyNo)
{
    return stage_.collGetPolygonPos(polyNo, pos);
}

inline int TownCamera::isRotateL()
{
    return *(int*)((char*)this + 0x11C);    // DQ VI offset of flagRotateL
}

inline int TownCamera::isRotateR()
{
    return *(int*)((char*)this + 0x120);    // DQ VI offset of flagRotateR
}

inline void twn::TownCharacterBase::setAreaCheck(bool flag)
{
    areaCheck_ = flag;
}

inline void TownCharacterManager::setAreaCheck(bool flag)
{
    twn::TownCharacterBase::setAreaCheck(flag);
}

inline int twn::TownPlayerAction::getPadInput()
{
    return padInput_;
}

inline int twn::TownPlayerAction::getDirInput()
{
    return dirInput_;
}

inline int twn::TownPlayerManager::getPadInput()
{
    return *(int*)((char*)this + 0x15D8);   // DQ VI: player_ (0x1554) padInput_
}

inline int twn::TownPlayerManager::getDirInput()
{
    return *(int*)((char*)this + 0x15DC);   // DQ VI: player_ (0x1554) dirInput_
}

const dss::Fix32 twn::TownActionCalculate::NORMAL_MOVE_THRESHOLD_SQ((fx32)5);
const dss::Fix32 twn::TownActionCalculate::HIT_AFTER_MOVE_THRESHOLD_SQ((fx32)0x23);

bool twn::TownActionCalculate::IntersectRaySphere(dss::Fix32Vector3& p, dss::Fix32Vector3& d, dss::Fix32Vector3& sc, dss::Fix32 r, dss::Fix32& t, dss::Fix32Vector3& q)
{
    dss::Fix32Vector3 m = p - sc;
    dss::Fix32 b = m * d;
    dss::Fix32 c = m * m - r * r;
    if (c > dss::Fix32(0L) && b > dss::Fix32(0L)) {
        return false;
    }
    dss::Fix32 discr = b * b - c;
    if (discr < dss::Fix32(0L)) {
        return false;
    }
    t = 0L;
    t -= b;
    t -= discr.sqrt();
    if (t < dss::Fix32(0L)) {
        t = 0L;
    }
    q = p + d * t;
    return true;
}

bool twn::TownActionCalculate::crossCheck(dss::Fix32Vector3& nowPos, dss::Fix32Vector3& nextPos, const dss::Fix32Vector3& target, dss::Fix32 radius, dss::Fix32 radius2, int cos)
{
    dss::Fix32Vector3 vec = target - nextPos;
    dss::Fix32 r = radius + radius2;
    if (vec.lengthsq() < r * r) {
        vec.normalize();
        dss::Fix32Vector3 ret;
        dss::Fix32Vector3 dir = nextPos - nowPos;
        dir.normalize();
        dss::Fix32 dot = dir * vec;
        dss::Fix32 t;
        if (dot.value > cos) {
            if (IntersectRaySphere(nowPos, dir, const_cast<dss::Fix32Vector3&>(target), r, t, ret)) {
                if (nextPos.length(ret) <= radius2) {
                    nextPos = ret;
                } else {
                    nextPos = nowPos;
                }
            }
        } else {
            nextPos = target - vec * r;
        }
        return true;
    }
    return false;
}

bool twn::TownActionCalculate::checkFarTalk(dss::Fix32Vector3& nowPos, int surfaceId, int objectId, int searchPoly, dss::Fix32 ctrLen)
{
    TownStageManager* stage = TownStageManager::getSingleton();
    dss::Fix32Vector3 vecN;
    bool farTalk = false;
    int polyNo = -1;
    int commonId = stage->getCommonID(objectId);
    if (surfaceId != -1) {
        vecN = stage->getHitSurfaceDirByType(12);
        vecN = vecN * -1;
        ctrLen.value += 600;
        farTalk = true;
    } else if (commonId != -1) {
        dss::Fix32Vector3 objPos;
        dss::Fix32Vector3 objDir;
        dss::Fix32Vector3 vec;
        switch (commonId) {
        case 0x2c8:
        case 0x2ca: {
            stage->getObjectPos(objectId, searchPoly, &objPos);
            int objIdx = stage->getObjectRotIdx(objectId);
            getDirByIdx(objIdx, objDir);
            vec = TownPlayerManager::getSingleton().getPosition() - objPos;
            vec.vy = 0L;
            vec.normalize();
            if (vec * objDir <= dss::Fix32((fx32)0x800)) {
                return false;
            }
            break;
        }
        case 0x2c6:
        case 0x2c7:
        case 0x2cd: {
            int objIdx = stage->getObjectRotIdx(objectId);
            getDirByIdx(objIdx, objDir);
            int playerIdx = TownPlayerManager::getSingleton().getDirection();
            if (dss::abs<int>(objIdx - playerIdx) < 0x4000) {
                return false;
            }
            stage->getObjectPos(objectId, searchPoly, &objPos);
            vec = TownPlayerManager::getSingleton().getPosition() - objPos;
            if (vec * objDir <= dss::Fix32(0L)) {
                return false;
            }
            break;
        }
        }
        if (stage->getSearchPolyDirection(vecN) == true) {
            vecN *= -1;
        } else {
            commonId = -1;
            vecN.set(0, 0, 0);
        }
        switch (commonId) {
        case 0x6a6:
        case 0x6a8:
            farTalk = true;
            ctrLen.value += 1000;
            break;
        case 0x1137:
            farTalk = true;
            break;
        case 0x320:
        case 0x6a4:
        case 0x6a5:
        case 0x6a7:
            TownCharacterManager::getSingleton()->checkObjectInTalk(objectId);
            polyNo = stage->getFrontPoly(searchPoly, objectId);
            break;
        case 0x1f4:
        case 0x258:
        case 0x259:
        case 0x25a:
        case 0x25b:
        case 0x25c:
        case 0x2c6:
        case 0x2c7:
        case 0x2c8:
        case 0x2ca:
        case 0x2cd:
        case 0x106a:
        case 0x13f0:
            TownCharacterManager::getSingleton()->checkObjectInTalk(objectId);
            break;
        }
    }
    return TownCharacterManager::getSingleton()->checkFarTalk(nowPos, vecN, ctrLen, polyNo, farTalk);
}

void twn::TownActionCalculate::townCharaColl(dss::Fix32Vector3& nowPos, dss::Fix32Vector3& nextPos, dss::Fix32 r)
{
    TownCharacterManager::getSingleton()->setAreaCheck(true);
    TownCharacterManager::getSingleton()->characterColl(nowPos, nextPos, r);
}

int twn::TownActionCalculate::townStageColl(dss::Fix32Vector3& nowPos, dss::Fix32Vector3& nextPos, dss::Fix32 radius, dss::Fix32 srufaceRad, dss::Fix32 preR)
{
    TownStageManager* stage = TownStageManager::getSingleton();
    int ret = 0;
    dss::Fix32 height;
    dss::Fix32Vector3 temp;
    dss::Fix32Vector3 vec;
    temp = stage->compute(nowPos, nextPos, radius, srufaceRad, preR, height);
    nextPos = temp;
    if (height < TownPlayerAction::fallH * -1) {
        ret = 1;
    } else {
        nextPos.vy += height;
    }
    vec = nextPos - nowPos;
    if (vec.lengthsq() < NORMAL_MOVE_THRESHOLD_SQ) {
        nextPos = nowPos;
    } else {
        int collId = stage->getWallCollId();
        if (collId != -1) {
            int objectId = stage->getObjectID(collId);
            if (isSearchItem(stage->getCommonID(objectId)) == true) {
                nextPos = nowPos;
            }
            if (stage->getHitSurfaceIdByType(12) != -1 || stage->getHitSurfaceIdByType(5) != -1) {
                if (vec.lengthsq() < HIT_AFTER_MOVE_THRESHOLD_SQ) {
                    nextPos = nowPos;
                }
            }
        }
    }
    return ret;
}

bool twn::TownActionCalculate::isSearchItem(int commonId)
{
    switch (commonId) {
    case 0x13ec:
    case 0x13ed:
    case 0x13ee:
    case 0x13ef:
        return true;
    }
    int count = dq6::level::FurnitureParam::binary_.getRecordCount();
    for (int i = 0; i < count; i++) {
        if (commonId == dq6::level::FurnitureParam::getRecord(i)->getCommonId()) {
            return true;
        }
    }
    return false;
}

void twn::TownActionCalculate::townShipStageColl(dss::Fix32Vector3& nowPos, dss::Fix32Vector3& nextPos, dss::Fix32 radius, dss::Fix32 surfaceRad, dss::Fix32 preR)
{
    TownStageManager* stage = TownStageManager::getSingleton();
    dss::Fix32 height;
    dss::Fix32Vector3 temp;
    temp = stage->compute(nowPos, nextPos, radius, surfaceRad, preR, height);
    nextPos = temp;
    nextPos.vy += height;
}

bool twn::TownActionCalculate::directionCheckByPosition(dss::Fix32Vector3& pos, dss::Fix32Vector3& target, short idx, int value)
{
    dss::Fix32Vector3 dir;
    dss::Fix32Vector3 vec;
    getDirByIdx(idx, dir);
    vec = target - pos;
    vec.vy = 0L;
    vec.normalize();
    return (vec * dir).value >= value;
}

void twn::TownActionCalculate::getDirByIdx(short dirIdx, dss::Fix32Vector3& dir)
{
    cmn::CommonCalculate::getDirByIdx(dirIdx, dir);
}

void twn::TownActionCalculate::getVec4ByIdx(short dirIdx, dss::Fix32Vector3& retDir)
{
    retDir.set(0, 0, 0);
    if (dirIdx > -0x2000 && dirIdx <= 0x2000) {
        retDir.vz.value = 0x1000;
    } else if (dirIdx > 0x2000 && dirIdx <= 0x6000) {
        retDir.vx.value = 0x1000;
    } else if (dirIdx < -0x2000 && dirIdx >= -0x6000) {
        retDir.vx.value = -0x1000;
    } else {
        retDir.vz.value = -0x1000;
    }
}

void twn::TownActionCalculate::getIdxByVec(short& idx, dss::Fix32Vector3& dir)
{
    if (dir.vx == dss::Fix32(0L) && dir.vz == dss::Fix32(0L)) {
        return;
    }
    idx = FX_Atan2Idx(dir.vx.value, dir.vz.value);
}

int twn::TownActionCalculate::searchPairWdoor(int objectId, dss::Fix32Vector3* door1, dss::Fix32Vector3* door2)
{
    TownStageManager* stage = TownStageManager::getSingleton();
    bool ret = false;
    dss::Fix32 wDoorlength((fx32)0x2000);
    int retObjId = -1;
    dss::Fix32Vector3 vec;
    dss::Fix32Vector3 posDoor1;
    dss::Fix32Vector3 posDoor2;
    int commonId1 = stage->getCommonID(objectId);
    int mapUid1 = stage->getMapObjUid(objectId);
    stage->getObjectPos(objectId, 0, &posDoor1);
    int objectId2 = stage->getObjectIDfromMapUid(mapUid1 - 1);
    int commonId2 = stage->getCommonID(objectId2);
    if (commonId1 == commonId2) {
        stage->getObjectPos(objectId2, 0, &posDoor2);
        vec = posDoor2 - posDoor1;
        short idx;
        getIdxByVec(idx, vec);
        dss::Fix32Vector3 rot = stage->getMapUidRot(mapUid1);
        if (dss::abs<int>(idx - (short)((short)rot.vy.value - 0x4000)) < 1000 && vec.lengthsq() < wDoorlength * wDoorlength) {
            retObjId = objectId2;
            ret = true;
        }
    }
    if (!ret) {
        objectId2 = stage->getObjectIDfromMapUid(mapUid1 + 1);
        commonId2 = stage->getCommonID(objectId2);
        if (commonId1 == commonId2) {
            stage->getObjectPos(objectId2, 0, &posDoor2);
            vec = posDoor2 - posDoor1;
            if (vec.lengthsq() < wDoorlength * wDoorlength) {
                retObjId = objectId2;
            }
        }
    }
    if (door1) {
        *door1 = posDoor1;
    }
    if (door2) {
        *door2 = posDoor2;
    }
    return retObjId;
}

bool twn::TownActionCalculate::checkTalking(dss::Fix32Vector3& pos, short dirIdx, int objectId)
{
    if (TownCamera::getSingleton()->isRotateL()) {
        return false;
    }
    if (TownCamera::getSingleton()->isRotateR()) {
        return false;
    }
    if (objectId != -1) {
        int charaNo;
        int type = TownExtraCollManager::getSingleton().isExtraCollChara(objectId, charaNo);
        if (type == 2 || type == 0) {
            TownCharacterManager::getSingleton()->setTalked(charaNo, true);
            TownCharacterManager::getSingleton()->setTalkedArea(charaNo, true);
            return true;
        }
    }
    if (TownCharacterManager::getSingleton()->checkTalkingNearCharacter(pos, dirIdx, -1) == true) {
        return true;
    }
    return false;
}

bool twn::TownActionCalculate::checkIkadaTalk(dss::Fix32Vector3 pos, short dirIdx, int surfaceId, int polyId, bool menuSearch)
{
    TownStageManager* stage = TownStageManager::getSingleton();
    dss::Fix32 len((fx32)0x14cd);
    if (TownCamera::getSingleton()->isRotateL()) {
        return false;
    }
    if (TownCamera::getSingleton()->isRotateR()) {
        return false;
    }
    dss::Fix32Vector3 vec;
    dss::Fix32Vector3 target;
    getDirByIdx(dirIdx, vec);
    target = pos + vec * len;
    if (surfaceId != -1) {
        dss::Fix32Vector3 dir;
        stage->getPolyDirection(dir, polyId);
        if (((dir * vec) * -1).value < 0xb50) {
            return false;
        }
        if (TownCharacterManager::getSingleton()->checkIkadaTalk(target, dir) == true) {
            return true;
        }
    }
    return false;
}

void twn::TownActionCalculate::normalMove(dss::Fix32Vector3& position, short& dirIdx, dss::Fix32 speed)
{
    TownStageManager* stage = TownStageManager::getSingleton();
    int padInput = TownPlayerManager::getSingleton().getPadInput();
    if (padInput) {
        int dirInput = (unsigned short)TownPlayerManager::getSingleton().getDirInput();
        if (stage->getHitSurfaceIdByType(13) != -1) {
            dirInput = (short)((short)((dirInput + (dirInput < 0 ? -0x2000 : 0x2000)) / 0x4000) * 0x4000);
        }
        dss::Fix32Vector3 direction(TownCamera::getSingleton()->camera_.m_camera0.getDirection());
        direction.vy = 0L;
        direction.normalize();
        dss::Matrix43 mat;
        mat.setRotY(-dirInput);
        direction = mat * direction;
        direction.vy = 0L;
        position = position + direction * speed;
        dirIdx = 0x8000 - dirInput + TownCamera::getSingleton()->camera_.m_camera0.getAngle().vy;
        dirIdx = (unsigned short&)dirIdx;
    }
}

bool twn::TownActionCalculate::checkGetOnShipAndIkada(const dss::Fix32Vector3& nextPos, const dss::Fix32Vector3& pos, short dirIdx, dss::Fix32 length)
{
    bool ret = false;
    dss::Fix32 dot((fx32)0xa66);
    dss::Fix32Vector3 vec = pos - nextPos;
    dss::Fix32Vector3 playerDir;
    getDirByIdx(dirIdx, playerDir);
    vec.vy.value = 0;
    if (vec.lengthsq() < length * length) {
        vec.normalize();
        playerDir.normalize();
        if (playerDir * vec > dot) {
            ret = true;
        }
    }
    return ret;
}

bool twn::TownActionCalculate::checkGetDownShip(dss::Fix32Vector3& nextPos, short dirIdx, dss::Fix32Vector3& targetPos, dss::Fix32Vector3& surfaceDir, dss::Fix32Vector3& surfacePos, dss::Fix32 downL)
{
    TownStageManager* stage = TownStageManager::getSingleton();
    bool ret = false;
    dss::Fix32 len((fx32)0x2333);
    dss::Fix32Vector3 vec;
    dss::Fix32Vector3 playerDir;
    dss::Fix32Vector3 checkPos;
    dss::Fix32 length;
    if (stage->getHitSurfaceIdByType(10) == -1) {
        return false;
    }
    getDirByIdx(dirIdx, playerDir);
    int surfacePoly = stage->getWallCollId();
    if (surfacePoly == -1) {
        return false;
    }
    int surfaceId = stage->getSurfaceByPolygonNo(surfacePoly);
    if (surfaceId == -1 || (surfaceId & 0xffff0000) != 0xa0000) {
        return false;
    }
    stage->getPolyDirection(surfaceDir, surfacePoly);
    stage->getPolyPos(&surfacePos, surfacePoly);
    if (!stage->isPolyFacePosition(surfacePoly, nextPos, len)) {
        return false;
    }
    surfaceDir.normalize();
    playerDir.normalize();
    if ((surfaceDir * playerDir).value > -0x800) {
        return false;
    }
    vec = nextPos - surfacePos;
    vec.vy = 0L;
    length = vec * surfaceDir;
    length.value = dss::abs<long>(length.value);
    length += downL;
    checkPos = nextPos + (surfaceDir * -1) * length;
    dss::Fix32 fy;
    dss::Fix32Vector3 tempPos;
    dss::Fix32Vector3 tnext;
    tnext = nextPos;
    tnext.vy += dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
    checkPos.vy += dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
    dss::Fix32 height(checkPos.vy);
    if (stage->checkCrossPolygon(tnext, checkPos, surfacePoly) == false) {
        return false;
    }
    targetPos = checkPos;
    tempPos = stage->compute(targetPos, targetPos, g_TownPlayerActionInfo.walkCollR_, g_TownPlayerActionInfo.walkCollR_, g_TownPlayerActionInfo.walkPreCollR_, fy);
    tnext = nextPos;
    tnext.vy = tempPos.vy;
    if (tempPos.vx == targetPos.vx && tempPos.vz == targetPos.vz) {
        townCharaColl(tempPos, tempPos, g_TownPlayerActionInfo.normalNpcR_);
        if (tempPos.vx == targetPos.vx && tempPos.vz == targetPos.vz) {
            tnext.vy = targetPos.vy = height;
            int polyNo;
            if (stage->checkCrossNumEraseSurface(tnext, targetPos, 0xc0000, true, polyNo) == 2) {
                targetPos.vy += fy - dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
                ret = true;
            }
        }
    }
    return ret;
}

int twn::TownActionCalculate::getParamDir4ByIdx(short idx)
{
    if (idx <= 0x2000 && idx >= -0x2000) {
        return 0;
    }
    if (idx >= 0x2000 && idx <= 0x6000) {
        return 1;
    }
    if (idx >= -0x6000 && idx <= -0x2000) {
        return 3;
    }
    return 2;
}

dss::Fix32Vector3 twn::TownActionCalculate::getParamVec(unsigned char dir)
{
    dss::Fix32Vector3 retDir;
    retDir.set(0, 0, 0);
    switch (dir) {
    case 0:
        retDir.vz.value = 0x1000;
        break;
    case 1:
        retDir.vx.value = 0x1000;
        break;
    case 2:
        retDir.vz.value = -0x1000;
        break;
    case 3:
        retDir.vx.value = -0x1000;
        break;
    }
    return retDir;
}

short twn::TownActionCalculate::getIdxByParam(unsigned char dir)
{
    return cmn::CommonCalculate::getIdxByParam(dir);
}

bool twn::TownActionCalculate::checkLineOver(dss::Fix32Vector3& pos, dss::Fix32Vector3& linePos, dss::Fix32Vector3 normal)
{
    bool ret = false;
    dss::Fix32Vector3 vec = pos - linePos;
    dss::Fix32 dot = vec * normal;
    if (dot >= dss::Fix32(0L)) {
        ret = true;
    }
    return ret;
}

void twn::TownActionCalculate::setAngle(char axisNo, short idx, dss::Vector3<short>& angle)
{
    angle.set(0, 0, 0);
    switch (axisNo) {
    case 0:
        angle.vx = idx;
        break;
    case 1:
        angle.vy = idx;
        break;
    case 2:
        angle.vz = idx;
        break;
    }
}

bool twn::TownActionCalculate::checkGetDownIkada(dss::Fix32Vector3& nextPos, short dirIdx, dss::Fix32Vector3& targetPos)
{
    TownStageManager* stage = TownStageManager::getSingleton();
    bool ret = false;
    dss::Fix32 downL((fx32)0x6b8);
    dss::Fix32Vector3 vec;
    dss::Fix32Vector3 playerDir;
    dss::Fix32Vector3 surfacePos;
    dss::Fix32Vector3 surfaceDir;
    dss::Fix32Vector3 checkPos;
    dss::Fix32 length;
    if (stage->getHitSurfaceIdByType(10) == -1) {
        return false;
    }
    getDirByIdx(dirIdx, playerDir);
    surfaceDir = stage->getHitSurfaceDirByType(10);
    surfacePos = stage->getHitSurfacePosByType(10);
    int surfacePoly = stage->getWallCollId();
    surfaceDir.normalize();
    playerDir.normalize();
    if ((surfaceDir * -1) * playerDir < dss::Fix32((fx32)0xddb)) {
        return false;
    }
    vec = nextPos - surfacePos;
    vec.vy = 0L;
    length = vec * surfaceDir;
    length.value = dss::abs<long>(length.value);
    length += downL;
    checkPos = nextPos + (surfaceDir * -1) * length;
    dss::Fix32 fy;
    dss::Fix32Vector3 tempPos;
    dss::Fix32Vector3 tnext;
    tnext = nextPos;
    tnext.vy += dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
    checkPos.vy += dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
    dss::Fix32 height(checkPos.vy);
    if (stage->checkCrossPolygon(tnext, checkPos, surfacePoly) == false) {
        return false;
    }
    targetPos = checkPos;
    tempPos = stage->compute(targetPos, targetPos, g_TownPlayerActionInfo.walkCollR_, g_TownPlayerActionInfo.walkCollR_, dss::Fix32(g_TownPlayerActionInfo.walkCollR_) * 2, fy);
    tnext = nextPos;
    tnext.vy = tempPos.vy;
    if (tempPos == targetPos) {
        townCharaColl(tempPos, tempPos, g_TownPlayerActionInfo.normalNpcR_);
        tnext.vy = targetPos.vy = height;
        int polyNo;
        if (stage->checkCrossNumEraseSurface(tnext, targetPos, 0xc0000, true, polyNo) == 2) {
            targetPos.vy += fy - dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
            ret = true;
        }
    }
    return ret;
}

int twn::TownActionCalculate::getMoveFrame(dss::Fix32Vector3 start, dss::Fix32Vector3 end, int speed)
{
    dss::Fix32Vector3 vec = end - start;
    speed = speed * TownCharacterManager::defaultSpeed.value / 0x1000;
    return vec.length().value / speed;
}

void twn::TownActionCalculate::angleCalc(dss::DualCamera* camera)
{
    dss::Vector3<short>& cameraAngle = camera->m_camera0.getAngle();
    dss::Vector3<short> angle(cameraAngle.vx, cameraAngle.vy, cameraAngle.vz);
    dss::Fix32Vector3 vec = camera->m_camera0.getTarget() - camera->m_camera0.getPosition();
    camera->m_camera0.setDistance(vec.length());
    dss::Fix32Vector3 tvec = vec * -1;
    if (tvec.vz > dss::Fix32(0L)) {
        getIdxByVec(angle.vy, tvec);
    } else if (tvec.vx < dss::Fix32(0L)) {
        tvec.vz *= -1;
        tvec.vx *= -1;
        getIdxByVec(angle.vy, tvec);
        angle.vy += 0x8000;
    } else {
        getIdxByVec(angle.vy, tvec);
    }
    tvec.vy = 0L;
    tvec.vz = tvec.length() * (vec.vz > dss::Fix32(0L) ? -1 : 1);
    tvec.vx = vec.vy * -1;
    if (tvec.vz >= dss::Fix32(0L)) {
        getIdxByVec(angle.vx, tvec);
        angle.vx *= -1;
    } else if (tvec.vx < dss::Fix32(0L)) {
        tvec.vz *= -1;
        getIdxByVec(angle.vx, tvec);
    } else {
        tvec.vz *= -1;
        getIdxByVec(angle.vx, tvec);
        angle.vx *= -1;
    }
    camera->m_camera0.setAngle(angle);
    camera->m_camera0.getDirection() = vec;
}
