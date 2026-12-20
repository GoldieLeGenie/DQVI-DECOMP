#include "ov001/town/player/gimmick/TownGimmickBase.hpp"
#include "ov001/town/TownStageManager.hpp"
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

inline int FldCollision::getCollID()
{
    return id_;
}

inline int FldCollision::getFloorMapUid()
{
    return floorMapUid_;
}

inline int twn::TownStageManager::getWallCollId()
{
    return coll_.getCollID();
}

inline int twn::TownStageManager::getFloorMapUid()
{
    return coll_.getFloorMapUid();
}

inline void twn::TownStageManager::eraseCollision(int objectID)
{
    stage_.eraseCollision(objectID);
}

inline void twn::TownStageManager::resetCollision(int objectID)
{
    stage_.resetCollision(objectID);
}

inline int twn::TownStageManager::getCollPolyByPolyNo(int polyNo, COLL_POLY* coll)
{
    return stage_.collGetPoly(polyNo, coll);
}

twn::TownGimmickBase::TownGimmickBase()
{
    setup();
}

void twn::TownGimmickBase::setup()
{
    uidStart_ = 0;
    uidEnd_ = 0;
    surfaceType_ = 0;
    lastUid_ = 0;
    stateCount_ = 0;
    flag_.clear();
    for (int i = 0; i < STATE_MAX; i++) {
        state_[i].clear();
    }
}

void twn::TownGimmickBase::putUp()
{
    if (state_[0].check(0x400) == true) {
        for (int uid = uidStart_; uid <= uidEnd_; uid++) {
            TownStageManager::getSingleton()->setObjectDraw(uid, 0, 1);
            int objectId = TownStageManager::getSingleton()->getObjectIDfromMapUid(uid);
            TownStageManager::getSingleton()->resetCollision(objectId);
        }
    }
}

void twn::TownGimmickBase::useGlobalSetup(int index)
{
}

int twn::TownGimmickBase::isStart()
{
    int ret = 0;
    int uid = 0;
    int surfaceId = -1;
    int type = surfaceType_;
    if (type != -1) {
        surfaceId = TownStageManager::getSingleton()->getHitSurfaceIdByType(type);
    }
    int polyNo = TownStageManager::getSingleton()->getWallCollId();
    COLL_POLY coll;
    int hit = TownStageManager::getSingleton()->getCollPolyByPolyNo(polyNo, &coll);
    int index = 0;
    for (int i = 0; i < stateCount_; i++) {
        if (state_[i].check(0x10) == true) {
            if (surfaceId != -1) {
                uid = uidStart_ + (unsigned short)surfaceId;
            }
        } else {
            if (hit == 1) {
                uid = coll.uid;
            }
            if (uid == 0) {
                uid = TownStageManager::getSingleton()->getFloorMapUid();
            }
            if (uidStart_ > uid || uid > uidEnd_) {
                uid = 0;
            }
        }
        if (uid == 0) {
            break;
        }
        if (state_[i].check(0x1000) == true) {
            if (flag_.check(uid % 100 + i * 100) != true) {
                break;
            }
            if (lastUid_ != uid) {
                index++;
            }
        }
    }
    if (uid != 0) {
        ret = set(uid, surfaceId, index);
    }
    lastUid_ = uid;
    return ret;
}

int twn::TownGimmickBase::set(int uid, int surfaceId, int index)
{
    int base = index * 100;
    if (state_[index].check(0x1000) || state_[index].check(0x2000)) {
        int no = uid % 100;
        if (flag_.check(base + no) == true) {
            if (lastUid_ != uid) {
                if (state_[index].check(0x2000)) {
                    if (state_[index].check(0x4000) == true) {
                        index = 0;
                        base = 0;
                        for (int i = 0; i < stateCount_; i++) {
                            flag_.remove(no);
                            no += 100;
                        }
                    } else {
                        return 0;
                    }
                }
            } else {
                return 0;
            }
        }
    }
    if (state_[index].check(0x80) == true && state_[index].check(0x100) == true) {
        return 0;
    }
    if (state_[index].check(0x200) == true && flag_.check(base + uid % 100) == true) {
        return 0;
    }
    int objectId = TownStageManager::getSingleton()->getObjectIDfromMapUid(uid);
    if (state_[index].check(1) && objectId != -1) {
        TownStageManager::getSingleton()->eraseCollision(objectId);
    }
    if (state_[index].check(2)) {
        TownStageManager::getSingleton()->resetCollision(objectId);
    }
    if (state_[index].check(0x20) == true) {
        TownStageManager::getSingleton()->eraseSurface(surfaceId);
    }
    if (state_[index].check(4) == true) {
        setAnimation(uid, index);
    }
    state_[index].set(0x100);
    flag_.set(base + uid % 100);
    if (state_[index].check(0x40) == true) {
        return 1;
    }
    if (state_[index].check(0x800) == true) {
        return 2;
    }
    return 0;
}

int twn::TownGimmickBase::getStateIndex(int uid)
{
    int count = 0;
    int i = 0;
    int no = uid % 100;
    for (; i < STATE_MAX; i++, no += 100) {
        if (state_[i].check(0x1000) != true) {
            break;
        }
        if (flag_.check(no) == true) {
            count++;
        }

    }
    return count;
}

void twn::TownGimmickBase::setUid(int start, int end)
{
    uidStart_ = start;
    uidEnd_ = end;
}

void twn::TownGimmickBase::pushState(unsigned int state)
{
    if (stateCount_ < STATE_MAX) {
        state_[stateCount_].set(state);
        stateCount_++;
    }
}

int twn::TownGimmickBase::isEnd()
{
    return 1;
}

void twn::TownGimmickBase::execute()
{
}
