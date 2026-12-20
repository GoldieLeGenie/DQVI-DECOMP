#pragma ipa file
#include "ov001/town/player/TownActionDoor.hpp"
#include "ov001/town/player/TownPlayerActionInfo.hpp"
#include "ov001/town/TownActionCalculate.hpp"
#include "ov001/town/TownFurniture.hpp"
#include "ov001/town/TownFurnitureControl.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "main/fld/Coll.hpp"
#include "main/sound/SoundManager.hpp"

#pragma thumb on

inline void fld::FLDObject::CollEraseObjId(int obj_id)
{
    coll_EraseObjId(m_coll, obj_id);
}

inline void FldStage::eraseCollision(int objectID)
{
    m_fld.CollEraseObjId(objectID);
}

inline void twn::TownStageManager::eraseCollision(int objectID)
{
    stage_.eraseCollision(objectID);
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

inline int twn::TownStageManager::IsCommonAnimationEnd(int obj_uid)
{
    return stage_.IsCommonAnimationEnd(obj_uid);
}

inline short twn::TownStageManager::getObjectRotIdx(int objectId)
{
    return stage_.getObjectRotIdxY(objectId);
}

inline void twn::TownStageManager::setCommonAnimation(int objectId, int num)
{
    stage_.commonAnim(objectId, num);
}

inline void twn::TownStageManager::setMapUidOnOff(int id, int flag)
{
    stage_.setMapUidOnOff(id, flag);
}

inline void twn::TownStageManager::collResetMapUid(int id)
{
    stage_.m_fld.CollResetMapUid(id);
}

inline void twn::TownStageManager::setAlpha(int id, int alpha)
{
    stage_.setAlpha(id, alpha);
}

inline twn::TOWN_PLAYER_ACTION_TYPE twn::TownPlayerManager::getActionType()
{
    return *(TOWN_PLAYER_ACTION_TYPE*)((char*)this + 0x15E0);
}

namespace twn {
    const dss::Fix32 length((fx32)0x1800);
}

void twn::TownActionDoor::setupAction()
{
    TownStageManager* stage = TownStageManager::getSingleton();
    isActionEnd_ = 0;
    nextActionType_ = TownPlayerManager::getSingleton().getActionType();
    backupObj_ = g_TownPlayerActionInfo.doorObjectId_;
    doorType_ = (DOOR_TYPE)g_TownPlayerActionUtil.getDoorType(stage->getCommonID(backupObj_));
    g_TownPlayerActionInfo.doorAction_ = 0;
    padInput_ = 1;
    wDoor1Open_ = 0;
    wDoor2Open_ = 0;
    counter_ = 0;
    if (nextActionType_ == 0xb) {
        nextActionType_ = 0;
    }
}

void twn::TownActionDoor::execute()
{
    TownStageManager* stage = TownStageManager::getSingleton();
    if (counter_ == 0) {
        switch (doorType_) {
        case DOOR_S:
            setDoorS(backupObj_);
            SoundManager::playSe(0x134, 0);
            break;
        case DOOR_T:
            SoundManager::playSe(0x136, 0);
            setDoorT(backupObj_);
            break;
        case DOOR_W:
            setDoorW(backupObj_);
            SoundManager::playSe(0x135, 0);
            break;
        }
    }
    int ret = -1;
    int mapUid1 = stage->getMapObjUid(wDoor1_ObjNo_);
    int mapUid2 = stage->getMapObjUid(wDoor2_ObjNo_);
    int mapUidS = stage->getMapObjUid(sDoor_ObjNo_);
    int mapUidT = stage->getMapObjUid(tDoor_ObjNo_);
    switch (doorType_) {
    case DOOR_W:
        if (mapUid1 == 0 || mapUid2 == 0) {
            ret = nextActionType_;
        }
        if (mapUid1 != 0 && stage->IsCommonAnimationEnd(mapUid1) == true) {
            if (wDoor1Open_ == 0) {
                stage->eraseCollision(wDoor1_ObjNo_);
                stage->setSoftErase(wDoor1_ObjNo_);
                TownFurnitureManager::getSingleton()->openDoor(mapUid1);
                wDoor1Open_ = 1;
            }
            int commonId = stage->getCommonID(wDoor1_ObjNo_);
            if (commonId == 0x1141 || commonId == 0x1143) {
                if (stage->isEndSoftErase(wDoor1_ObjNo_)) {
                    ret = nextActionType_;
                }
            } else {
                ret = nextActionType_;
            }
        }
        if (mapUid2 != 0 && stage->IsCommonAnimationEnd(mapUid2) == true) {
            if (wDoor2Open_ == 0) {
                stage->eraseCollision(wDoor2_ObjNo_);
                stage->setSoftErase(wDoor2_ObjNo_);
                TownFurnitureManager::getSingleton()->openDoor(mapUid2);
                wDoor2Open_ = 1;
            }
            int commonId = stage->getCommonID(wDoor1_ObjNo_);
            if (commonId == 0x1141 || commonId == 0x1143) {
                if (stage->isEndSoftErase(wDoor2_ObjNo_)) {
                    ret = nextActionType_;
                }
            } else {
                ret = nextActionType_;
            }
        }
        break;
    case DOOR_S:
        if (mapUidS == 0) {
            ret = nextActionType_;
        }
        if (mapUidS != 0 && stage->IsCommonAnimationEnd(mapUidS) == true) {
            stage->eraseCollision(sDoor_ObjNo_);
            stage->setSoftErase(sDoor_ObjNo_);
            TownFurnitureManager::getSingleton()->openDoor(mapUidS);
            ret = nextActionType_;
        }
        break;
    case DOOR_T:
        if (mapUidT == 0) {
            ret = nextActionType_;
        }
        if (stage->isEndSoftErase(tDoor_ObjNo_)) {
            TownFurnitureManager::getSingleton()->openDoor(mapUidT);
            ret = nextActionType_;
        }
        break;
    }
    if (ret != -1) {
        padInput_ = 0;
        isActionEnd_ = 1;
    }
    counter_++;
}

void twn::TownActionDoor::setDoorT(int objectId)
{
    TownStageManager* stage = TownStageManager::getSingleton();
    if (stage->getMapObjUid(objectId) != 0) {
        stage->setSoftErase(objectId);
    }
    tDoor_ObjNo_ = objectId;
}

void twn::TownActionDoor::setDoorS(int objectId)
{
    TownStageManager* stage = TownStageManager::getSingleton();
    dss::Fix32Vector3 pos;
    dss::Fix32Vector3 vec;
    dss::Fix32Vector3 dir;
    static const dss::Fix32Vector3 front(0, 0, -1);
    static const dss::Fix32Vector3 side(1, 0, 0);
    dss::Fix32 dot;
    dss::Fix32 cross;
    short idx = stage->getObjectRotIdx(objectId);
    stage->getObjectPos(objectId, 0, &pos);
    TownActionCalculate::getDirByIdx(idx, dir);
    vec = pos - position_;
    dot = vec * dir;
    sDoor_ObjNo_ = objectId;
    if (dot > dss::Fix32(0L)) {
        stage->setCommonAnimation(sDoor_ObjNo_, 4);
    } else {
        stage->setCommonAnimation(sDoor_ObjNo_, 2);
    }
}

void twn::TownActionDoor::setDoorW(int objectId)
{
    TownStageManager* stage = TownStageManager::getSingleton();
    dss::Fix32Vector3 door1Pos;
    dss::Fix32Vector3 door2Pos;
    dss::Fix32Vector3 vec;
    dss::Fix32Vector3 playerDir;
    dss::Fix32Vector3 crossRot;
    TownActionCalculate::getDirByIdx(dirIdx_, playerDir);
    int objectId2 = TownActionCalculate::searchPairWdoor(objectId, &door1Pos, &door2Pos);
    wDoor1_ObjNo_ = objectId;
    wDoor2_ObjNo_ = objectId2;
    vec = door2Pos - door1Pos;
    crossRot = vec % playerDir;
    if (crossRot.vy > dss::Fix32(0L)) {
        stage->setCommonAnimation(wDoor1_ObjNo_, 4);
        stage->setCommonAnimation(wDoor2_ObjNo_, 2);
    } else {
        stage->setCommonAnimation(wDoor1_ObjNo_, 2);
        stage->setCommonAnimation(wDoor2_ObjNo_, 4);
    }
}

void twn::TownActionDoor::scriptOpen(int uid1, int uid2, int type)
{
    TownStageManager* stage = TownStageManager::getSingleton();
    scriptDoor1Uid_ = uid1;
    scriptDoor2Uid_ = uid2;
    int objId1 = stage->getObjectIDfromMapUid(scriptDoor1Uid_);
    int objId2;
    if (scriptDoor2Uid_ != 0) {
        objId2 = stage->getObjectIDfromMapUid(scriptDoor2Uid_);
    }
    switch (type) {
    case 0:
        scriptType_ = 0;
        stage->setCommonAnimation(objId1, 2);
        setDoorFlag(scriptDoor1Uid_, scriptType_, true);
        if (uid2 != 0) {
            setDoorFlag(scriptDoor2Uid_, 0, true);
            stage->setCommonAnimation(objId2, 4);
        }
        break;
    case 1:
        scriptType_ = 0;
        setDoorFlag(scriptDoor1Uid_, scriptType_, true);
        stage->setCommonAnimation(objId1, 4);
        if (uid2 != 0) {
            setDoorFlag(scriptDoor2Uid_, scriptType_, true);
            stage->setCommonAnimation(objId2, 2);
        }
        break;
    case 2:
        scriptType_ = 1;
        setDoorFlag(scriptDoor1Uid_, scriptType_, true);
        stage->setCommonAnimation(objId1, 7);
        if (uid2 != 0) {
            setDoorFlag(scriptDoor2Uid_, scriptType_, true);
            stage->setCommonAnimation(objId2, 6);
        }
        break;
    case 3:
        scriptType_ = 1;
        setDoorFlag(scriptDoor1Uid_, scriptType_, true);
        stage->setCommonAnimation(objId1, 6);
        if (uid2 != 0) {
            setDoorFlag(scriptDoor2Uid_, scriptType_, true);
            stage->setCommonAnimation(objId2, 7);
        }
        break;
    case 4:
        scriptType_ = 0;
        stage->setCommonAnimation(objId1, 1);
        setDoorFlag(scriptDoor1Uid_, scriptType_, false);
        if (scriptDoor2Uid_ != 0) {
            stage->setCommonAnimation(objId2, 1);
            setDoorFlag(scriptDoor2Uid_, scriptType_, false);
        }
        scriptDoor1Uid_ = 0;
        scriptDoor2Uid_ = 0;
        break;
    case 5:
        scriptType_ = 1;
        stage->setCommonAnimation(objId1, 1);
        setDoorFlag(scriptDoor1Uid_, scriptType_, false);
        if (scriptDoor2Uid_ != 0) {
            stage->setCommonAnimation(objId2, 1);
            setDoorFlag(scriptDoor2Uid_, scriptType_, false);
        }
        scriptDoor1Uid_ = 0;
        scriptDoor2Uid_ = 0;
        break;
    }
}

bool twn::TownActionDoor::scriptEnd()
{
    TownStageManager* stage = TownStageManager::getSingleton();
    bool ret = true;
    if (scriptDoor1Uid_ != 0) {
        if (stage->IsCommonAnimationEnd(scriptDoor1Uid_) == false) {
            ret = false;
        } else {
            if (scriptType_ == 0) {
                TownFurnitureControlManager::getSingleton().setFurnitureFade(scriptDoor1Uid_, 0xf, true, 0);
            }
            scriptDoor1Uid_ = 0;
        }
    }
    if (scriptDoor2Uid_ != 0) {
        if (stage->IsCommonAnimationEnd(scriptDoor2Uid_) == false) {
            ret = false;
        } else {
            if (scriptType_ == 0) {
                TownFurnitureControlManager::getSingleton().setFurnitureFade(scriptDoor2Uid_, 0xf, true, 0);
            }
            scriptDoor2Uid_ = 0;
        }
    }
    return ret;
}

void twn::TownActionDoor::setDoorFlag(int uid, int type, bool flag)
{
    TownStageManager* stage = TownStageManager::getSingleton();
    stage->setMapUidOnOff(uid, 0);
    int objId = stage->getObjectIDfromMapUid(uid);
    if (type == 0) {
        stage->collEraseMapUid(uid);
        TownFurnitureManager::getSingleton()->openDoor(uid);
        stage->setAlpha(objId, 0x1f);
        if (flag == false) {
            stage->setMapUidOnOff(uid, 1);
        }
    }
    if (type == 1) {
        if (flag == true) {
            TownFurnitureControlManager::getSingleton().setFurnitureFade(uid, 0xf, false, 0);
            stage->setAlpha(objId, 0);
        } else {
            stage->setAlpha(objId, 0x1f);
        }
        stage->collResetMapUid(uid);
        TownFurnitureManager::getSingleton()->closeDoor(uid);
    }
}
