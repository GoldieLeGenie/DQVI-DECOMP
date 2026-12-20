#include "ov001/town/stage/TownExtraCollManager.hpp"
#include "ov001/town/TownCharacterManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov001/town/TownActionCalculate.hpp"
#include "main/leveldata/CharaData.hpp"
#include "main/fld/Coll.hpp"

#pragma thumb on

inline void fld::FLDObject::CollEraseObjId(int obj_id)
{
    coll_EraseObjId(m_coll, obj_id);
}

inline void fld::FLDObject::CollResetObjId(int obj_id)
{
    coll_ResetObjId(m_coll, obj_id);
}

inline void FldStage::eraseCollision(int objectID)
{
    m_fld.CollEraseObjId(objectID);
}

inline void FldStage::resetCollision(int objectID)
{
    m_fld.CollResetObjId(objectID);
}

inline void twn::TownStageManager::eraseCollision(int objectID)
{
    stage_.eraseCollision(objectID);
}

inline void twn::TownStageManager::resetCollision(int objectID)
{
    stage_.resetCollision(objectID);
}

inline dq6::level::CharaData* dq6::level::CharaData::getRecord(int index)
{
    return (CharaData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline twn::TownCharacterBase& TownCharacterManager::getCharacterData(int index)
{
    return *(twn::TownCharacterBase*)((char*)this + 4 + index * 0x108);
}

dss::Fix32 twn::TownExtraCollManager::sleepCharaW((fx32)0x4cd);
dss::Fix32 twn::TownExtraCollManager::sleepCharaH((fx32)0x800);
dss::Fix32 twn::TownExtraCollManager::sleepCharaY((fx32)0x59a);

namespace twn {
    const dss::Fix32 sleepFixX((fx32)0x333);
    const dss::Fix32 sleepFixZ((fx32)0x99a);
}

twn::TownExtraCollManager& twn::TownExtraCollManager::getSingleton()
{
    static TownExtraCollManager townExtraCollManager;
    return townExtraCollManager;
}

twn::TownExtraCollManager::~TownExtraCollManager()
{
}

void twn::TownExtraCollManager::setup()
{
    for (int i = 0; i < EXTRA_COLL_COUNT_MAX; i++) {
        extraCollData_[i].id = -1;
    }
    sleepCharaW.value = 0x604;
    sleepCharaH.value = 0x85c;
    sleepCharaY.value = 0x800;
    extraCollCount_ = 0;
    rectCollCount_ = 0;
}

void twn::TownExtraCollManager::resetCharaColl(int charaNo, int type)
{
    for (int i = 0; i < EXTRA_COLL_COUNT_MAX; i++) {
        if (type == extraCollData_[i].type && charaNo == extraCollData_[i].id) {
            extraCollData_[i].flag = false;
            TownStageManager::getSingleton()->eraseCollision(extraCollData_[i].objectId);
        }
    }
}

void twn::TownExtraCollManager::addCharacterColl(int ctrl, int type)
{
    dss::Fix32Vector3 pos = TownCharacterManager::getSingleton()->getPosition(ctrl);
    int param = *(int*)&TownCharacterManager::getSingleton()->getCharacterData(ctrl);
    unsigned char width = ((unsigned char*)dq6::level::CharaData::getRecord(param))[5];
    unsigned char depth = ((unsigned char*)dq6::level::CharaData::getRecord(param))[4];
    dss::Fix32Vector3 vec;
    vec.vx = dss::Fix32((fx32)0x1000) * width / 100;
    vec.vz = dss::Fix32((fx32)0x1000) * depth / 100;
    vec.vy = dss::Fix32((fx32)0x800);
    if (vec.vx == dss::Fix32(0L) || vec.vz == dss::Fix32(0L)) {
        return;
    }
    for (int i = 0; i < EXTRA_COLL_COUNT_MAX; i++) {
        if (extraCollData_[i].type == 2 && ctrl == extraCollData_[i].id && extraCollData_[i].flag == false) {
            extraCollData_[i].flag = true;
            TownStageManager::getSingleton()->resetCollision(extraCollData_[i].objectId);
            if (extraCollData_[i].position != pos) {
                TownStageManager::getSingleton()->addMovePosByObjNo(extraCollData_[i].objectId, extraCollData_[i].position, pos);
            }
            extraCollData_[i].position = pos;
            return;
        }
    }
    short direction = TownCharacterManager::getSingleton()->getDirection(ctrl);
    dss::Fix32Vector3 center = TownCharacterManager::getSingleton()->getPosition(ctrl);
    int no = extraCollCount_;
    extraCollData_[no].objectId = -1;
    extraCollData_[no].flag = true;
    extraCollData_[no].type = 2;
    extraCollData_[no].id = ctrl;
    extraCollData_[no].position = pos;
    TownStageManager::getSingleton()->addBoxCollision(center, direction, vec, extraCollData_[no].objectId);
    extraCollCount_++;
}

int twn::TownExtraCollManager::isExtraCollChara(int objectNo, int& charaNo)
{
    for (int i = 0; i < extraCollCount_; i++) {
        if (objectNo == extraCollData_[i].objectId) {
            charaNo = extraCollData_[i].id;
            return extraCollData_[i].type;
        }
    }
    return -1;
}

void twn::TownExtraCollManager::addSleepChara(int charaNo)
{
    dss::Fix32Vector3 vec;
    dss::Fix32Vector3 pos = TownCharacterManager::getSingleton()->getPosition(charaNo);
    dss::Fix32Vector3 center = pos;
    short direction = TownCharacterManager::getSingleton()->getDirection(charaNo);
    dss::Fix32Vector3 dir(0, 0, 0);
    dss::Fix32 len((fx32)0x400);
    TownActionCalculate::getDirByIdx(direction, dir);
    center += dir * len;
    vec.vy = sleepCharaY;
    vec.vx = sleepCharaW;
    vec.vz = sleepCharaH;
    for (int i = 0; i < EXTRA_COLL_COUNT_MAX; i++) {
        if (extraCollData_[i].type == 0 && charaNo == extraCollData_[i].id && extraCollData_[i].flag == false) {
            extraCollData_[i].flag = true;
            TownStageManager::getSingleton()->resetCollision(extraCollData_[i].objectId);
            if (extraCollData_[i].position != pos) {
                TownStageManager::getSingleton()->addMovePosByObjNo(extraCollData_[i].objectId, extraCollData_[i].position, pos);
            }
            extraCollData_[i].position = pos;
            return;
        }
    }
    extraCollCount_++;
    int no = extraCollCount_ - 1;
    extraCollData_[no].objectId = -1;
    extraCollData_[no].flag = true;
    extraCollData_[no].type = 0;
    extraCollData_[no].id = charaNo;
    extraCollData_[no].position = pos;
    TownStageManager::getSingleton()->addBoxCollision(center, direction, vec, extraCollData_[no].objectId);
}

void twn::TownExtraCollManager::addMoveColl(int charNo, int type, dss::Fix32Vector3& nextPos)
{
    switch (type) {
    case 2:
    case 3:
        type = 2;
        break;
    case 1:
        type = 0;
        break;
    }
    for (int i = 0; i < extraCollCount_; i++) {
        if (type == extraCollData_[i].type && charNo == extraCollData_[i].id) {
            if (extraCollData_[i].position != nextPos) {
                TownStageManager::getSingleton()->addMovePosByObjNo(extraCollData_[i].objectId, extraCollData_[i].position, nextPos);
            }
            extraCollData_[i].position = nextPos;
        }
    }
}

void twn::TownExtraCollManager::setCheckArea(dss::Fix32 a, dss::Fix32 b, dss::Fix32 c, dss::Fix32 d)
{
    dss::Rectangle<dss::Fix32>& rect = rect_[rectCollCount_];
    rect.v[0] = a;
    rect.v[1] = b;
    rect.v[2] = c;
    rect.v[3] = d;
    rectCollCount_++;
}
