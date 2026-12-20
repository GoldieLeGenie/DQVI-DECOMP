#pragma ipa file
#include "ov001/town/TownStageManager.hpp"
#include "ov001/town/TownCamera.hpp"
#include "ov001/town/shop/TownCurseSpotLight.hpp"
#include "ov001/town/stage/TownExtraCollManager.hpp"
#include "ov001/town/TownExtraMapObjManager.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownSystem.hpp"
#include "ov001/town/player/TownPlayerActionInfo.hpp"
#include "ov001/leveldata/FurnitureParam.hpp"
#include "main/cmn/CommonEffectLocation.hpp"
#include "main/cmn/CommonParticleEmitter.hpp"
#include "main/global/Global.hpp"
#include "main/global/StageLink.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/StageTemporary.hpp"
#include "main/town/MapObjGridMove.hpp"
#include "main/fld/Coll.hpp"
#include "main/data/FileLoader.hpp"

#pragma thumb on


inline int twn::MapObjectAnimation::getMapUid()
{
    return mapUid_;
}

inline void twn::MapObjectAnimation::setMapUid(int uid)
{
    mapUid_ = uid;
}

inline void twn::MapObjectAnimation::start()
{
    playIndex_ = 0;
}

inline bool twn::MapObjectAnimation::isStop()
{
    return playIndex_ == -1;
}

inline int twn::MapObjectAnimation::getPlayNo()
{
    return animNo_[playIndex_];
}

inline int twn::TownStageManager::getCommonID(int objectID)
{
    if (objectID == -1) {
        return -1;
    }
    return stage_.m_fld.GetMapObjCommonId(objectID);
}

inline int twn::TownStageManager::IsCommonAnimationEnd(int obj_uid)
{
    return stage_.IsCommonAnimationEnd(obj_uid);
}

inline dq6::level::FurnitureParam* dq6::level::FurnitureParam::getRecord(int index)
{
    return (FurnitureParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline unsigned short dq6::level::FurnitureParam::getCommonId()
{
    return *(unsigned short*)&type;
}

inline void twn::TownPlayerManager::setSearchObject(int object)
{
    *(int*)((char*)this + 0x1D14) = object;
}

static const char* path = "data/map";

twn::TownStageManager::TownStageManager()
{
}

twn::TownStageManager::~TownStageManager()
{
}

twn::TownStageManager* twn::TownStageManager::getSingleton()
{
    static TownStageManager m_singleton;
    return &m_singleton;
}

void twn::TownStageManager::initialize()
{
    stage_.setSepiarEnable(g_StageTemporary.sepiaFlag_);
    coll_.resetEraseSurface();
    coll_.searchClear();
    coll_.animObjectCheck_ = &animObjectCheck_;
    if (g_Global.nextMapNameId == 0x5d8) {
        renderDraw_ = 1;
        stage_.initialize((Render*)((char*)&TownSystem::getSingleton() + 4));
    } else {
        renderDraw_ = 0;
    }
    stage_.setPath(path);
    stage_.load(g_Global.ceremonyMapName_);
    allocFlag_ = 1;
    stopScript_ = 0;
    TownExtraCollManager::getSingleton().setup();
    status::g_StageAttribute.setup(g_Global.nextMapNameId, g_Global.areaNo_);
    g_StageTemporary.exitSEEnable_ = 1;
    g_StageTemporary.playExitSE_ = 0;
    if (status::g_StageAttribute.isKeepModelTexture()) {
        stage_.setup(false);
    } else {
        stage_.setup();
    }
    stage_.setFldColl(&coll_);
    TownCamera::getSingleton()->setLimitL(stage_.getCameraLimitL());
    TownCamera::getSingleton()->setLimitR(stage_.getCameraLimitR());
    for (int i = 0; i < 4; i++) {
        softEraseObjId_[i] = -1;
    }
    softEraseNum_ = 0;
    cmn::CommonEffectLocation::getSingleton().initialize();
    if (g_StageTemporary.battleReturnFlag_ == 0) {
        for (int i = 0; i < 2; i++) {
            g_GridMove[i].initialize();
        }
    }
}

void twn::TownStageManager::terminate()
{
    textureEffect_.cleanup();
    cmn::CommonEffectLocation::getSingleton().terminate();
    stage_.cleanup();
    status::g_StageAttribute.cleanup();
}

void twn::TownStageManager::execute()
{
    textureEffect_.execute();
    cmn::CommonEffectLocation::getSingleton().execute();
    execSoftErase();
    execObjectAnimPlay();
    TownCurseSpotLight::getSingleton().execute();
}

void twn::TownStageManager::draw()
{
    if (renderDraw_ == 0) {
        stage_.draw();
    }
    textureEffect_.draw();
}

bool twn::TownStageManager::isStageExist(char* name)
{
    char fileName[128];
    dss::sprintf_s(fileName, sizeof(fileName), "%s/%s.lz", path, name);
    if (dss::g_File.isExist(fileName, dss::File::Switching) != 0) {
        return true;
    }
    return false;
}

dss::Fix32Vector3 twn::TownStageManager::compute(dss::Fix32Vector3& oldPos, dss::Fix32Vector3& newPos, dss::Fix32 r, dss::Fix32 searchSurface, dss::Fix32 preR, dss::Fix32& height)
{
    coll_.playerIdx_ = TownPlayerManager::getSingleton().getDirection();
    return coll_.compute(oldPos, newPos, r, searchSurface, preR, height);
}

int twn::TownStageManager::getObjectIDfromMapUid(int uid)
{
    int* id = stage_.GetMapUidObj(uid);
    return *id;
}

dss::Fix32Vector3 twn::TownStageManager::getMapUidPos(int uid)
{
    dss::Fix32Vector3 ret;
    VecFx32 vec = stage_.getUidPos(uid);
    ret.vx.value = vec.x;
    ret.vy.value = vec.y;
    ret.vz.value = vec.z;
    return ret;
}

dss::Fix32Vector3 twn::TownStageManager::getMapUidRot(int uid)
{
    int* obj_id = stage_.GetMapUidObj(uid);
    dss::Fix32Vector3& rot = *(dss::Fix32Vector3*)stage_.m_fld.GetMapObjRotFX32(*obj_id);
    return rot;
}

dss::Fix32Vector3 twn::TownStageManager::getRiseupPos(int uid, int type)
{
    dss::Fix32Vector3 pos;
    int* index = stage_.GetMapUidObj(uid);
    pos = getMapUidPos(uid);
    if (type != 0x38) {
        int count = stage_.pool_counter;
        for (int i = 0; i < count; i++) {
            if (getCommonID(index[i]) == dq6::level::FurnitureParam::getRecord(type)->getCommonId()) {
                getObjectPos(index[i], 0, &pos);
                return pos;
            }
        }
    } else if (!TownExtraMapObjManager::getSingleton().getPosition(uid, pos)) {
        pos = TownPlayerManager::getSingleton().getPosition();
    }
    return pos;
}

void twn::TownStageManager::setMapUidRot(int uid, short angle)
{
    dss::Fix32Vector3 rot;
    rot.vy.value = angle;
    stage_.m_fld.SetMapUidRotFX32(uid, (VecFx32*)&rot);
}

bool twn::TownStageManager::getObjectPos(int objectID, int polyNo, dss::Fix32Vector3* pos)
{
    return coll_.getObjectPos(objectID, polyNo, pos);
}

void twn::TownStageManager::pause(int flag)
{
    if (flag) {
        stage_.m_fld.m_flag |= 4;
    } else {
        stage_.m_fld.m_flag &= ~4;
    }
    cmn::CommonParticleEmitter::getSingleton()->stop_ = flag;
}

void twn::TownStageManager::setObjectDraw(int id, int num, int flag)
{
    if (num == 1) {
        stage_.repop(id);
    }
    stage_.animLocation(id, num, flag);
}

int twn::TownStageManager::getLinkMapNameId()
{
    if (getExitIndex() != -1) {
        int mapId = g_Global.nextMapNameId;
        int nameId = util::StageLink::searchLink(mapId, getExitIndex());
        if (nameId != 0) {
            return nameId;
        }
    }
    return 0;
}

bool twn::TownStageManager::setExitPosition(dss::Fix32Vector3* pos, int index)
{
    return coll_.setExitPosition(pos, index);
}

void twn::TownStageManager::eraseCollPoly(int polyNo)
{
    coll_.setPolyFlag(polyNo);
}

void twn::TownStageManager::eraseSurface(int id)
{
    coll_EraseSurface(stage_.m_fld.m_coll, id);
}

void twn::TownStageManager::resetSurface(int id)
{
    coll_ResetSurface(stage_.m_fld.m_coll, id);
}

bool twn::TownStageManager::addBoxCollision(dss::Fix32Vector3& center, short dir, dss::Fix32Vector3& vec, int& extraId)
{
    COLL_ADD_RESULT_TYPE ret = stage_.addBoxCollistion(center, dir, vec, extraId, allocFlag_);
    switch (ret) {
    case MEMORY_ALLOC_ERROR:
    case ALLOC_MAX_OVER_ERROR:
    case NUM_MAX_OVER_ERROR:
        return false;
    }
    return true;
}

dss::Fix32Vector3 twn::TownStageManager::getSurfaceDir(int surfaceId)
{
    dss::Fix32Vector3 retVec;
    COLL_POLY coll;
    int polyNo = coll_GetPolyNoBySurface(stage_.m_fld.m_coll, surfaceId, 0);
    stage_.collGetPoly(polyNo, &coll);
    retVec = FldStage::getFx32Vector3(coll.normal);
    return retVec;
}

bool twn::TownStageManager::checkCrossPolygon(dss::Fix32Vector3 pos0, dss::Fix32Vector3 pos1, int polyNo)
{
    VecFx32 tpos0, tpos1;
    tpos0 = FldStage::getVecFx32(pos0);
    tpos1 = FldStage::getVecFx32(pos1);
    return coll_.checkCrossPolygon(tpos0, tpos1, polyNo);
}

int twn::TownStageManager::checkCrossNumCheckUnder(dss::Fix32Vector3& start, dss::Fix32Vector3& end, bool flag)
{
    VecFx32 tpos0, tpos1;
    tpos0 = FldStage::getVecFx32(start);
    tpos1 = FldStage::getVecFx32(end);
    return coll_.checkCrossNumCheckUnder(tpos0, tpos1, flag);
}

int twn::TownStageManager::checkCrossNum(dss::Fix32Vector3& start, dss::Fix32Vector3& end, bool flag)
{
    VecFx32 tpos0, tpos1;
    tpos0 = FldStage::getVecFx32(start);
    tpos1 = FldStage::getVecFx32(end);
    return coll_.checkCrossNum(tpos0, tpos1, flag);
}

int twn::TownStageManager::checkCrossNumEraseSurface(dss::Fix32Vector3& start, dss::Fix32Vector3& end, int mask, int flag, int& polyNo)
{
    VecFx32 tpos0, tpos1;
    tpos0 = FldStage::getVecFx32(start);
    tpos1 = FldStage::getVecFx32(end);
    return coll_.checkCrossNumEraseSurface(tpos0, tpos1, mask, flag, polyNo);
}

void twn::TownStageManager::setCrossSurfaceAll(dss::Fix32Vector3& start, dss::Fix32Vector3& end, int* surface, int max, int flag)
{
    VecFx32 tpos0, tpos1;
    tpos0 = FldStage::getVecFx32(start);
    tpos1 = FldStage::getVecFx32(end);
    coll_.getCrossSurface(tpos0, tpos1, surface, max, flag);
}

void twn::TownStageManager::setCrossSurfaceAll(dss::Fix32Vector3& start, dss::Fix32Vector3& end, int* surface, int* polyNo, int max, int flag)
{
    VecFx32 tpos0, tpos1;
    tpos0 = FldStage::getVecFx32(start);
    tpos1 = FldStage::getVecFx32(end);
    coll_.getCrossSurfaceAndPoly(tpos0, tpos1, surface, polyNo, max, flag);
}

bool twn::TownStageManager::getSearchPolyDirection(dss::Fix32Vector3& dir)
{
    return getPolyDirection(dir, coll_.getSearchPolyNo());
}

bool twn::TownStageManager::getPolyDirection(dss::Fix32Vector3& dir, int polyNo)
{
    COLL_POLY coll;
    if (TownStageManager::getSingleton()->stage_.collGetPoly(polyNo, &coll) == -1) {
        return false;
    }
    dir.vx.value = coll.normal.x;
    dir.vy.value = coll.normal.y;
    dir.vz.value = coll.normal.z;
    return true;
}

int twn::TownStageManager::getHitSurfaceIdByType(int type)
{
    return coll_.getSurfaceByType(type);
}

dss::Fix32Vector3 twn::TownStageManager::getHitSurfaceDirByType(int type)
{
    dss::Fix32Vector3 retVec;
    retVec.set(0, 0, 0);
    int polyNo = coll_.surfacePolyNo_[type];
    getPolyDirection(retVec, polyNo);
    return retVec;
}

void twn::TownStageManager::setSoftErase(int objectId)
{
    if (softEraseNum_ < 4) {
        softEraseObjId_[softEraseNum_] = objectId;
        softEraseNum_++;
    }
}

void twn::TownStageManager::execSoftErase()
{
    for (int i = 0; i < 4; i++) {
        if (softEraseObjId_[i] != -1) {
            int alpha = stage_.m_fld.GetMapObjAlpha(softEraseObjId_[i]) - 2;
            if (alpha <= 0) {
                int uid = stage_.m_fld.GetMapObjUid(softEraseObjId_[i]);
                stage_.eraseObject(uid, 1);
                softEraseObjId_[i] = -1;
                softEraseNum_--;
            } else {
                stage_.setAlpha(softEraseObjId_[i], alpha);
            }
        }
    }
}

bool twn::TownStageManager::isEndSoftErase(int objectId)
{
    bool ret = true;
    for (int i = 0; i < 4; i++) {
        if (objectId == softEraseObjId_[i]) {
            ret = false;
        }
    }
    return ret;
}

dss::Fix32Vector3 twn::TownStageManager::getHitSurfacePosByType(int type)
{
    dss::Fix32Vector3 retVec;
    retVec.set(0, 0, 0);
    int polyNo = coll_.surfacePolyNo_[type];
    stage_.collGetPolygonPos(polyNo, &retVec);
    return retVec;
}

int twn::TownStageManager::getExitIndex()
{
    int polyNo;
    int exitId = -1;
    polyNo = coll_.getSurfaceByType(5);
    if (polyNo != exitId) {
        return polyNo;
    }
    polyNo = coll_.getSurfaceByType(1);
    if (polyNo != -1) {
        exitId = coll_.surfacePolyNo_[1];
    } else {
        polyNo = coll_.getSurfaceByType(7);
        if (polyNo != -1) {
            exitId = coll_.surfacePolyNo_[7];
        } else {
            polyNo = coll_.getSurfaceByType(0xf);
            if (polyNo != exitId) {
                return polyNo;
            }
        }
    }
    if (polyNo == -1) {
        return -1;
    }
    dss::Fix32Vector3 playerPos(TownPlayerManager::getSingleton().getPosition());
    if (isPolyFacePosition(exitId, playerPos) != 1) {
        polyNo = -1;
    }
    return polyNo;
}

bool twn::TownStageManager::isPolyFacePosition(int polyNo, dss::Fix32Vector3& playerPos)
{
    dss::Fix32Vector3 tPlayerPos(playerPos);
    COLL_POLY coll;
    if (stage_.collGetPoly(polyNo, &coll) == 1) {
        if (coll.normal.y != 0) {
            return true;
        }
        dss::Fix32Vector3 p1 = FldStage::getFx32Vector3(coll.bbox[0]);
        dss::Fix32Vector3 p2 = FldStage::getFx32Vector3(coll.bbox[1]);
        p1.vy = p2.vy = 0L;
        dss::Fix32Vector3 vec = p1 - p2;
        if (vec.lengthsq().value > 0x1000) {
            return true;
        }
        tPlayerPos.vy = 0L;
        if ((tPlayerPos - p1) * (p1 - p2) > 0L) {
            return false;
        }
        if ((tPlayerPos - p2) * (p2 - p1) > 0L) {
            return false;
        }
    }
    return true;
}

bool twn::TownStageManager::isPolyFacePosition(int polyNo, dss::Fix32Vector3& playerPos, dss::Fix32 len)
{
    dss::Fix32Vector3 tPlayerPos(playerPos);
    COLL_POLY coll;
    if (stage_.collGetPoly(polyNo, &coll) == 1) {
        dss::Fix32Vector3 p1 = FldStage::getFx32Vector3(coll.bbox[0]);
        dss::Fix32Vector3 p2 = FldStage::getFx32Vector3(coll.bbox[1]);
        p1.vy = p2.vy = 0L;
        dss::Fix32Vector3 vec = p1 - p2;
        tPlayerPos.vy = 0L;
        if ((tPlayerPos - p1) * (p1 - p2) > 0L) {
            return false;
        }
        if ((tPlayerPos - p2) * (p2 - p1) > 0L) {
            return false;
        }
        dss::Fix32Vector3 normal = FldStage::getFx32Vector3(coll.normal);
        if ((tPlayerPos - p1) * normal > len) {
            return false;
        }
        if ((tPlayerPos - p1) * normal < 0L) {
            return false;
        }
        return true;
    }
    return false;
}

void twn::TownStageManager::addMovePosByObjNo(int objNo, dss::Fix32Vector3& oldPos, dss::Fix32Vector3& newPos)
{
    dss::Fix32Vector3 move = newPos - oldPos;
    stage_.addMovePosByObjNo(objNo, move);
}

int twn::TownStageManager::getCrossPolygonOtherSurface(dss::Fix32Vector3& start, dss::Fix32Vector3& end, int* surface, int count, int& polyNo, dss::Fix32* dist, int all)
{
    return stage_.getCrossPolygonOtherSurface(start, end, surface, count, polyNo, dist, all);
}

void twn::TownStageManager::collEraseMapUid(int id)
{
    TownPlayerManager::getSingleton().setSearchObject(0);
    g_TownPlayerActionInfo.searchObjectId_ = -1;
    stage_.m_fld.CollEraseMapUid(id);
}

void twn::TownStageManager::startMapObjAnimRegist(int uid)
{
    for (int i = 0; i < ANIM_OBJ_COUNT; i++) {
        if (uid == mapObjectAnim_[i].getMapUid()) {
            mapObjectAnim_[i].start();
            setObjectDraw(uid, mapObjectAnim_[i].getPlayNo(), 1);
        }
    }
}

bool twn::TownStageManager::setMapObjAnimRegist(int uid, int no)
{
    bool check = false;
    int index = 0;
    for (int i = 0; i < ANIM_OBJ_COUNT; i++) {
        if (uid == mapObjectAnim_[i].getMapUid()) {
            return mapObjectAnim_[i].registAnimation(no);
        }
        if (mapObjectAnim_[i].getMapUid() == 0 && check == false) {
            check = true;
            index = i;
        }
    }
    if (check == true) {
        mapObjectAnim_[index].clear();
        mapObjectAnim_[index].setMapUid(uid);
        mapObjectAnim_[index].registAnimation(no);
        return true;
    }
    return false;
}

void twn::TownStageManager::execObjectAnimPlay()
{
    for (int i = 0; i < ANIM_OBJ_COUNT; i++) {
        if (mapObjectAnim_[i].getMapUid() != 0 && !mapObjectAnim_[i].isStop()) {
            int objId = getObjectIDfromMapUid(mapObjectAnim_[i].getMapUid());
            if (objId == -1) {
                mapObjectAnim_[i].clear();
            } else if (IsCommonAnimationEnd(mapObjectAnim_[i].getMapUid())) {
                if (mapObjectAnim_[i].isNext() == true) {
                    setObjectDraw(objId, mapObjectAnim_[i].getNextPlayNo(), 0);
                } else {
                    mapObjectAnim_[i].clear();
                }
            }
        }
    }
}

bool twn::TownAnimObjectCheck::isAnimObject(fld::FLDObject* fld, int objectId)
{
    switch (fld->GetMapObjCommonId(objectId)) {
    case 0x1130:
    case 0x1131:
    case 0x1132:
    case 0x1133:
    case 0x1134:
    case 0x1135:
    case 0x1136:
    case 0x1137:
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
    case 0x13ef:
        return true;
    }
    return false;
}

void twn::TownStageManager::setTextureEffect(int type)
{
    textureEffect_.setup(type);
    textureEffect_.enable_ = true;
}
