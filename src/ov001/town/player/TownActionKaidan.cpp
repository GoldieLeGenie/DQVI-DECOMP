#pragma ipa file
#include "ov001/town/player/TownActionKaidan.hpp"
#include "ov001/town/player/TownActionBase.hpp"
#include "ov001/town/player/TownPlayerActionInfo.hpp"
#include "ov001/town/TownActionCalculate.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/CommonActionMoveToTarget.hpp"
#include "main/fld/Coll.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/StageTemporary.hpp"

#pragma thumb on

inline int twn::TownStageManager::getObjWallPolyNo(int objectId, int No)
{
    return stage_.getObjWallPolyNo(objectId, No);
}

inline int twn::TownStageManager::getCollPolyByPolyNo(int polyNo, COLL_POLY* coll)
{
    return stage_.collGetPoly(polyNo, coll);
}

const dss::Fix32 twn::TownActionKaidan::kaidanF((fx32)0x4cd);
const dss::Fix32 twn::TownActionKaidan::kaidanUp((fx32)0x666);
const dss::Fix32 twn::TownActionKaidan::sideSearchL((fx32)0x1333);

void twn::TownActionKaidan::setupAction()
{
    int polyNo = g_TownPlayerActionInfo.kaidanPolyNo_;
    int objectId = g_TownPlayerActionInfo.kaidanObjId_;
    isActionEnd_ = 0;
    dss::Fix32Vector3 pos;
    TownStageManager::getSingleton()->getObjectPos(objectId, polyNo, &pos);
    setKaidanByObject(upKaidan_, objectId, pos);
    upKaidan_.normal.vy = 0L;
    upKaidan_.normal.normalize();
    upKaidan_.pos1.vy = position_.vy;
    upKaidan_.pos2.vy = position_.vy;
    dss::Fix32 speedToTarget = g_TownPlayerActionInfo.walkSpeed_;
    dss::Fix32Vector3 vec = position_ - upKaidan_.center;
    vec.vy = 0L;
    vec.normalize();
    dss::Fix32 dot = vec * upKaidan_.normal;
    dss::Fix32Vector3 target;
    dss::Fix32Vector3 mVec;
    dss::Fix32Vector3 targetPos;
    dss::Fix32 length;
    if (dot.value <= -0xb50) {
        moveType_ = KAIDAN_MOVE_BACK;
        checkKaidanSide(mVec, target, length);
        targetPos = position_ + mVec * length;
    } else if (dot.value < 0x800) {
        moveType_ = KAIDAN_MOVE_SIDE;
        checkKaidanSide(mVec, target, length);
        targetPos = target + mVec * kaidanF;
    } else {
        moveType_ = KAIDAN_MOVE_UP;
        checkKaidanSide(mVec, target, length);
        targetPos = upKaidan_.center;
        targetPos.vy += kaidanUp;
        speedToTarget = dss::Fix32(g_TownPlayerActionInfo.walkSpeed_) / 2;
    }
    cmn::gMoveToTarget.setAction(position_, targetPos, speedToTarget, 0, 0, moveType_);
    padInput_ = 1;
}

void twn::TownActionKaidan::execute()
{
    if (moveType_ != KAIDAN_MOVE_STOP) {
        cmn::gMoveToTarget.execute();
    }
    dss::Fix32 rad((fx32)0x99a);
    dss::Fix32 col((fx32)0x8cd);
    dss::Fix32 sideRate((fx32)-0x1800);
    dss::Fix32 speedToTarget = g_TownPlayerActionInfo.walkSpeed_;
    int type = cmn::gMoveToTarget.update();
    if (type == -1) {
        return;
    }
    moveType_ = type;
    dss::Fix32Vector3 vec = position_ - upKaidan_.center;
    vec.vy = 0L;
    vec.normalize();
    dss::Fix32Vector3 target;
    dss::Fix32Vector3 targetPos;
    dss::Fix32Vector3 mVec;
    dss::Fix32 length;
    checkKaidanSide(mVec, target, length);
    dss::Fix32 dot = vec * upKaidan_.normal;
    switch (moveType_) {
    case KAIDAN_MOVE_BACK:
        moveType_ = KAIDAN_MOVE_SIDE;
        targetPos = target + mVec * kaidanF;
        break;
    case KAIDAN_MOVE_SIDE:
        moveType_ = KAIDAN_MOVE_FRONT;
        targetPos = target + mVec * kaidanF * sideRate;
        break;
    case KAIDAN_MOVE_FRONT:
        moveType_ = KAIDAN_MOVE_UP;
        targetPos = upKaidan_.center;
        targetPos.vy += kaidanUp;
        speedToTarget = dss::Fix32(g_TownPlayerActionInfo.walkSpeed_) / 2;
        break;
    case KAIDAN_MOVE_UP: {
        SoundManager::playSe(0x131, 0);
        g_StageTemporary.exitSEEnable_ = 0;
        cmn::g_BasicMapLink.moveLink_ = 0;
        TownActionBase::partyDraw_->setWriggleCharaAll(0);
        padInput_ = 0;
        dss::Fix32 h;
        TownStageManager::getSingleton()->compute(position_, position_, col, col, rad, h);
        if (TownStageManager::getSingleton()->getHitSurfaceIdByType(1) != -1
            || TownStageManager::getSingleton()->getHitSurfaceIdByType(7) != -1) {
            moveType_ = KAIDAN_MOVE_STOP;
        } else {
            dss::Fix32Vector3 dir;
            TownActionCalculate::getDirByIdx(dirIdx_, dir);
            targetPos = position_ + dir;
            moveType_ = KAIDAN_MOVE_NOT_EXIT;
        }
        break;
    }
    case KAIDAN_MOVE_NOT_EXIT:
        padInput_ = 0;
        nextActionType_ = 0;
        isActionEnd_ = 1;
        break;
    }
    if (moveType_ != KAIDAN_MOVE_STOP) {
        cmn::gMoveToTarget.setAction(position_, targetPos, speedToTarget, 0, 0, moveType_);
    }
}

void twn::TownActionKaidan::setKaidanByObject(TownKaidan& kaidan, int id, dss::Fix32Vector3& pos)
{
    int polyNo = TownStageManager::getSingleton()->getObjWallPolyNo(id, 2);
    kaidan.objectId = id;
    COLL_POLY coll;
    TownStageManager::getSingleton()->getCollPolyByPolyNo(polyNo, &coll);
    kaidan.center = pos;
    kaidan.pos1 = FldStage::getFx32Vector3(coll.vertex[0]);
    kaidan.pos2 = FldStage::getFx32Vector3(coll.vertex[2]);
    kaidan.normal = FldStage::getFx32Vector3(coll.normal);
}

void twn::TownActionKaidan::checkKaidanSide(dss::Fix32Vector3& mVec, dss::Fix32Vector3& target, dss::Fix32& length)
{
    dss::Fix32Vector3 vec1 = position_ - upKaidan_.pos1;
    dss::Fix32Vector3 vec2 = position_ - upKaidan_.pos2;
    vec1.vy = 0L;
    vec2.vy = 0L;
    dss::Fix32Vector3 vec0 = (upKaidan_.pos1 - upKaidan_.pos2) * sideSearchL;
    dss::Fix32Vector3 checkPos = upKaidan_.center + vec0;
    int num1 = TownStageManager::getSingleton()->checkCrossNum(upKaidan_.center, checkPos, false);
    checkPos = upKaidan_.center - vec0;
    int num2 = TownStageManager::getSingleton()->checkCrossNum(upKaidan_.center, checkPos, false);
    if (moveType_ == KAIDAN_MOVE_BACK) {
        if (num1 > 1 || (vec1.lengthsq() > vec2.lengthsq() && num2 < 2)) {
            mVec = upKaidan_.pos2 - upKaidan_.pos1;
            mVec.vy = 0L;
            mVec.normalize();
            length = mVec * (position_ - upKaidan_.pos2);
            target = upKaidan_.pos2;
        } else {
            mVec = upKaidan_.pos1 - upKaidan_.pos2;
            mVec.vy = 0L;
            mVec.normalize();
            length = mVec * (position_ - upKaidan_.pos1);
            target = upKaidan_.pos1;
        }
    } else {
        if (vec1.lengthsq() > vec2.lengthsq()) {
            mVec = upKaidan_.pos2 - upKaidan_.pos1;
            mVec.vy = 0L;
            mVec.normalize();
            length = mVec * (position_ - upKaidan_.pos2);
            target = upKaidan_.pos2;
        } else {
            mVec = upKaidan_.pos1 - upKaidan_.pos2;
            mVec.vy = 0L;
            mVec.normalize();
            length = mVec * (position_ - upKaidan_.pos1);
            target = upKaidan_.pos1;
        }
    }
    length.value = dss::abs<long>(length.value) + kaidanF.value;
}
