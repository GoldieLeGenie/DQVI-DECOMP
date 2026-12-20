#pragma thumb on
#include "ov001/town/player/TownActionSpa.hpp"
#include "ov001/town/player/TownPlayerActionInfo.hpp"
#include "ov001/town/TownActionCalculate.hpp"
#include "ov001/town/TownCharacterManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "main/dss/Matrix43.hpp"
#include "main/fld/Coll.hpp"
#include "main/status/GameFlag.hpp"

extern "C" int dss_max_int_ov001(int a, int b);
extern "C" int dss_min_int_ov001(int a, int b);

inline int FldCollision::getSurfacePolyNoByType(int type)
{
    return surfacePolyNo_[type];
}

inline int twn::TownStageManager::getHitPolyNoByType(int type)
{
    return coll_.getSurfacePolyNoByType(type);
}

inline int twn::TownStageManager::getCollPolyByPolyNo(int polyNo, COLL_POLY* coll)
{
    return stage_.collGetPoly(polyNo, coll);
}

void twn::TownActionSpa::setupAction()
{
    isActionEnd_ = 0;
    int polyNo = TownStageManager::getSingleton()->getHitPolyNoByType(22);
    COLL_POLY coll;
    TownStageManager::getSingleton()->getCollPolyByPolyNo(polyNo, &coll);
    corner_[0].vx.value = dss_min_int_ov001(coll.bbox[0].x, coll.bbox[1].x);
    corner_[0].vz.value = dss_min_int_ov001(coll.bbox[0].z, coll.bbox[1].z);
    corner_[1].vx.value = dss_max_int_ov001(coll.bbox[0].x, coll.bbox[1].x);
    corner_[1].vz.value = dss_min_int_ov001(coll.bbox[0].z, coll.bbox[1].z);
    corner_[2].vx.value = dss_max_int_ov001(coll.bbox[0].x, coll.bbox[1].x);
    corner_[2].vz.value = dss_max_int_ov001(coll.bbox[0].z, coll.bbox[1].z);
    corner_[3].vx.value = dss_min_int_ov001(coll.bbox[0].x, coll.bbox[1].x);
    corner_[3].vz.value = dss_max_int_ov001(coll.bbox[0].z, coll.bbox[1].z);
    dss::Matrix43 rot;
    rot.setRotY(0x3fff);
    normal_[0] = rot * (corner_[2] - corner_[0]);
    normal_[1] = rot * (corner_[3] - corner_[1]);
    normal_[2] = rot * (corner_[0] - corner_[2]);
    normal_[3] = rot * (corner_[1] - corner_[3]);
    for (int i = 0; i < 4; i++) {
        normal_[i].normalize();
    }
    if (dss::abs<long>((position_.vx - corner_[3].vx).value) < 0x3000) {
        state_ = MOVE_STATE_0;
        moveVec_.vx.value = 0;
        moveVec_.vz.value = -0x1000;
    } else {
        state_ = MOVE_STATE_2;
        moveVec_.vx.value = 0;
        moveVec_.vz.value = 0x1000;
    }
    g_TownPlayerActionInfo.spa_ = 1;
    g_GlobalFlag.set(0x320);
}

void twn::TownActionSpa::endAction()
{
    g_TownPlayerActionInfo.spa_ = 0;
    padInput_ = 0;
    g_GlobalFlag.remove(0x320);
}

void twn::TownActionSpa::execute()
{
    dss::Fix32Vector3 nowPos = position_;
    dss::Fix32Vector3 nextPos = position_;
    TownActionCalculate::normalMove(nextPos, dirIdx_, dss::Fix32(g_TownPlayerActionInfo.moveSpaSpeed_));
    dss::Fix32Vector3 vec = nextPos - nowPos;
    dss::Fix32Vector3 move = getSpaMoveVec(state_);
    if (vec.vx * move.vx < dss::Fix32(0L)) {
        nextPos.vx = nowPos.vx + move.vx / 2;
    } else if (vec.vx * move.vx >= dss::Fix32(0L)) {
        nextPos.vx = nextPos.vx + move.vx;
    }
    if (vec.vz * move.vz < dss::Fix32(0L)) {
        nextPos.vz = nowPos.vz + move.vz / 2;
    } else if (vec.vz * move.vz >= dss::Fix32(0L)) {
        nextPos.vz = nextPos.vz + move.vz;
    }
    nowPos.vy += dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
    nextPos.vy += dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
    TownCharacterManager::getSingleton()->characterColl(nowPos, nextPos, dss::Fix32(g_TownPlayerActionInfo.normalNpcR_));
    nextPos.vy = nowPos.vy;
    TownActionCalculate::townStageColl(nextPos, nextPos, dss::Fix32(g_TownPlayerActionInfo.walkCollR_),
                                       dss::Fix32(g_TownPlayerActionInfo.walkSearchR_),
                                       dss::Fix32(g_TownPlayerActionInfo.walkPreCollR_));
    nowPos.vy -= dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
    nextPos.vy -= dss::Fix32(g_TownPlayerActionInfo.walkCollR_);
    position_ = nextPos;
    if (isNextState(state_)) {
        moveVec_ = getNextVec(state_);
        switch (state_) {
        case MOVE_STATE_0:
            state_ = MOVE_STATE_1;
            break;
        case MOVE_STATE_1:
            state_ = MOVE_STATE_2;
            break;
        case MOVE_STATE_2:
            state_ = MOVE_STATE_3;
            break;
        case MOVE_STATE_3:
            state_ = MOVE_STATE_0;
            break;
        }
    }
    if (TownStageManager::getSingleton()->getHitSurfaceIdByType(22) == -1) {
        isActionEnd_ = 1;
        padInput_ = 0;
    }
}

bool twn::TownActionSpa::isNextState(MOVE_STATE state)
{
    switch (state) {
    case MOVE_STATE_0:
        if (dss::abs<long>((position_.vz - corner_[state].vz).value) < 0x3000) {
            return true;
        }
        break;
    case MOVE_STATE_1:
        if (dss::abs<long>((position_.vx - corner_[state].vx).value) < 0x3000) {
            return true;
        }
        break;
    case MOVE_STATE_2:
        if (dss::abs<long>((position_.vz - corner_[state].vz).value) < 0x3000) {
            return true;
        }
        break;
    case MOVE_STATE_3:
        if (dss::abs<long>((position_.vx - corner_[state].vx).value) < 0x3000) {
            return true;
        }
        break;
    }
    return false;
}

dss::Fix32Vector3 twn::TownActionSpa::getSpaMoveVec(MOVE_STATE state)
{
    dss::Fix32Vector3 vec(0, 0, 0);
    vec = moveVec_ * dss::Fix32(g_TownPlayerActionInfo.moveSpaSpeed_);
    switch (state) {
    case MOVE_STATE_0:
        break;
    case MOVE_STATE_1:
        vec.vz = dss::Fix32(g_TownPlayerActionInfo.moveSpaSpeed_) * -1;
        break;
    case MOVE_STATE_2:
        break;
    case MOVE_STATE_3:
        vec.vz = dss::Fix32(g_TownPlayerActionInfo.moveSpaSpeed_);
        break;
    }
    return vec;
}

dss::Fix32Vector3 twn::TownActionSpa::getNextVec(MOVE_STATE state)
{
    dss::Fix32Vector3 vec;
    switch (state) {
    case MOVE_STATE_0:
        vec.vx.value = 0x1000;
        vec.vz.value = 0;
        break;
    case MOVE_STATE_1:
        vec.vx.value = 0;
        vec.vz.value = 0x1000;
        break;
    case MOVE_STATE_2:
        vec.vx.value = -0x1000;
        vec.vz.value = 0;
        break;
    case MOVE_STATE_3:
        vec.vx.value = 0;
        vec.vz.value = -0x1000;
        break;
    }
    return vec;
}
