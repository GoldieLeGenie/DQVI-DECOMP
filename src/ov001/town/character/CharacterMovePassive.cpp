#include "ov001/town/player/TownPlayerActionInfo.hpp"
#include "ov001/town/character/CharacterExecute.hpp"
#include "ov001/town/character/TownCharacterBase.hpp"
#include "ov001/town/TownActionCalculate.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov001/town/TownSystem.hpp"
#include "main/cmn/CommonPartyInfo.hpp"

#pragma thumb on

const dss::Fix32 twn::CharacterMovePassive::passiveSpeed(0x19a);
int twn::CharacterMovePassive::prevNo_;
dss::Fix32 twn::CharacterMovePassive::prevlen_(0L);
unsigned char twn::CharacterMovePassive::dir_;

inline twn::TownSystemScript& twn::TownSystem::getScriptSystem()
{
    return *(TownSystemScript*)((char*)this + 0x7F4);
}

inline int twn::TownStageManager::characterColl(dss::Fix32Vector3& oldPos, dss::Fix32Vector3& newPos, dss::Fix32 radius, dss::Fix32Vector3* retPos, int type)
{
    return coll_.characterColl(oldPos, newPos, radius, retPos, type);
}

void twn::CharacterMovePassive::moveExecute(TownCharacterData* data)
{
    dss::Fix32Vector3 newPos = data->newPos_;
    dss::Fix32Vector3& playerPos = cmn::g_cmnPartyInfo.position_;
    dss::Fix32Vector3 vec = newPos - playerPos;
    vec.vy = 0L;
    if (dss::abs<long>(vec.vy.value) > dss::Fix32(g_TownPlayerActionInfo.normalNpcR_).value) {
        return;
    }
    if (data->charaType_ == 0) {
        if (vec.lengthsq() > dss::Fix32(g_TownPlayerActionInfo.normalNpcR_) * dss::Fix32(g_TownPlayerActionInfo.normalNpcR_) * 4) {
            return;
        }
    }
    data->script_.counter++;
    if (data->script_.counter % 40 > 20 || data->script_.counter % 2 != 0) {
        return;
    }
    short idx = data->rotIdx_;
    TownActionCalculate::getIdxByVec(idx, vec);
    dir_ = TownActionCalculate::getParamDir4ByIdx(idx);
    vec = TownActionCalculate::getParamVec(dir_);
    if (data->charaType_ == 0) {
        data->rotIdx_ = idx;
    }
    dss::Fix32Vector3 target = newPos + vec * passiveSpeed;
    dss::Fix32Vector3 retPos;
    dss::Fix32 collR = g_TownPlayerActionInfo.walkCollR_;
    if (data->charaType_ == 1) {
        collR = dss::Fix32(g_TownPlayerActionInfo.walkCollR_) * 3 / 2;
    }
    int polyNo = TownStageManager::getSingleton()->characterColl(newPos, target, collR, &retPos, 3);
    data->moveFlag_.remove(0x200);
    if (retPos.vx != target.vx || retPos.vz != target.vz) {
        data->moveFlag_.set(0x200);
        COLL_POLY poly;
        if (TownStageManager::getSingleton()->stage_.collGetPoly(polyNo, &poly)) {
            vec = FldStage::getFx32Vector3(poly.bbox[0]) - FldStage::getFx32Vector3(poly.bbox[1]);
            vec.vy = 0L;
            vec.normalize();
            setPassiveRetPos(retPos, playerPos, vec, passiveSpeed);
        }
    }
    data->newPos_ = retPos;
}

void twn::CharacterMovePassive::moveUpdate(TownCharacterData* data)
{
}

bool twn::CharacterMovePassive::isMove(TownCharacterData* data)
{
    if (TownSystem::getSingleton().getScriptSystem().isEventLock() == true) {
        return false;
    }
    if (data->flag_.check(1) == false) {
        return false;
    }
    if (TownCharacterBase::areaCheck_ == 0) {
        return false;
    }
    if (cmn::g_cmnPartyInfo.playerMoved_ != 0) {
        return true;
    }
    return false;
}

bool twn::CharacterMovePassive::isHitPlayer(TownCharacterData* data)
{
    if (data->moveFlag_.check(0x200) == true) {
        dss::Fix32Vector3 vec = data->newPos_ - cmn::g_cmnPartyInfo.position_;
        vec.vy = 0L;
        if (vec.lengthsq() <= dss::Fix32(g_TownPlayerActionInfo.walkCollR_) * dss::Fix32(g_TownPlayerActionInfo.walkCollR_) * 4) {
            data->newPos_ = data->position_;
            data->moveFlag_.set(0x80);
            return true;
        }
    }
    return false;
}

void twn::CharacterMovePassive::settingToCharaColl(TownCharacterData* data, int type, dss::Fix32 len, int no)
{
    if (data->moveFlag_.check(0x200) == false) {
        if (type == 0) {
            prevlen_ = len;
            prevNo_ = no;
            short dir = dir_ - 1;
            if (dir < 0) {
                dir = 3;
            }
            dss::Fix32Vector3 vec = TownActionCalculate::getParamVec(dir);
            setPassiveRetPos(data->newPos_, cmn::g_cmnPartyInfo.position_, vec, passiveSpeed);
            vec = data->newPos_ - cmn::g_cmnPartyInfo.position_;
            vec.vy = 0L;
            if (vec.lengthsq() <= dss::Fix32(g_TownPlayerActionInfo.walkCollR_) * dss::Fix32(g_TownPlayerActionInfo.walkCollR_) * 4) {
                data->newPos_ = data->position_;
                data->moveFlag_.set(0x40);
            }
        } else if (!(prevlen_ < len) || prevNo_ != no) {
            data->newPos_ = data->position_;
            data->moveFlag_.set(0x40);
        }
    } else {
        data->newPos_ = data->position_;
        data->moveFlag_.set(0x40);
    }
}

bool twn::CharacterMovePassive::isEnd(TownCharacterData* data)
{
    return false;
}

void twn::CharacterMovePassive::cleanup(TownCharacterData* data)
{
}

void twn::CharacterMovePassive::setMovePassive(TownCharacterData* data)
{
    data->script_.counter = 0;
}

void twn::CharacterMovePassive::setPassiveRetPos(dss::Fix32Vector3& retPos, const dss::Fix32Vector3& playerPos, dss::Fix32Vector3& vec, dss::Fix32 len)
{
    int polyNo = -1;
    if (vec * (retPos - playerPos) >= dss::Fix32(0L)) {
        dss::Fix32 l = len;
        dss::Fix32Vector3 pos = retPos + vec * (dss::Fix32(g_TownPlayerActionInfo.walkCollR_) + l);
        if (TownStageManager::getSingleton()->getCrossPolygonOtherSurface(retPos, pos, NULL, 0, polyNo, NULL, 0) <= 0) {
            retPos += vec * l;
            return;
        }
        vec *= -1;
        pos = retPos + vec * (dss::Fix32(g_TownPlayerActionInfo.walkCollR_) + l);
        if (TownStageManager::getSingleton()->getCrossPolygonOtherSurface(retPos, pos, NULL, 0, polyNo, NULL, 0) <= 0) {
            retPos += vec * l;
        }
    } else {
        vec *= -1;
        dss::Fix32 l = len;
        dss::Fix32Vector3 pos = retPos + vec * (dss::Fix32(g_TownPlayerActionInfo.walkCollR_) + l);
        if (TownStageManager::getSingleton()->getCrossPolygonOtherSurface(retPos, pos, NULL, 0, polyNo, NULL, 0) <= 0) {
            retPos += vec * l;
            return;
        }
        vec *= -1;
        pos = retPos + vec * (dss::Fix32(g_TownPlayerActionInfo.walkCollR_) + l);
        if (TownStageManager::getSingleton()->getCrossPolygonOtherSurface(retPos, pos, NULL, 0, polyNo, NULL, 0) <= 0) {
            retPos += vec * l;
        }
    }
}
