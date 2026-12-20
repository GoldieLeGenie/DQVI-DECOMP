#include "ov001/town/player/TownPlayerActionCheck.hpp"
#include "ov001/town/player/TownPlayerActionInfo.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov001/town/TownActionCalculate.hpp"
#include "ov001/town/TownVehicleManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/fld/Coll.hpp"

#pragma thumb on

inline dss::Fix32 twn::TownPlayerActionInfo::getIkadaRadius()
{
    return ikadaRadius_;
}

inline dss::Fix32 twn::TownPlayerActionInfo::getGetOnRadius()
{
    return getOnRadius_;
}

inline dss::Fix32 twn::TownPlayerActionInfo::getShipRadius()
{
    return shipRadius_;
}

inline int twn::TownStageManager::getCommonID(int objectID)
{
    if (objectID == -1) {
        return -1;
    }
    return stage_.m_fld.GetMapObjCommonId(objectID);
}

twn::TownPlayerActionCheck twn::g_TownPlayerActionCheck;

void twn::TownPlayerActionCheck::initialize()
{
    stage_ = TownStageManager::getSingleton();
}

bool twn::TownPlayerActionCheck::isActionIce()
{
    if (stage_->getHitSurfaceIdByType(13) != -1 && cmn::g_cmnPartyInfo.position_ != cmn::g_cmnPartyInfo.startPos_) {
        return true;
    }
    return false;
}

bool twn::TownPlayerActionCheck::isActionKaidanUp()
{
    int polyNo = stage_->coll_.id_;
    if (polyNo == -1) {
        return false;
    }
    int objId = coll_GetObjId(stage_->stage_.m_fld.m_coll, polyNo);
    if (objId == -1) {
        return false;
    }
    int commonId = stage_->getCommonID(objId);
    if (commonId != 0x1194 && commonId != 0x1195) {
        return false;
    }
    if (objId == g_TownPlayerActionInfo.kaidanObjId_) {
        coll_ResetObjId(stage_->stage_.m_fld.m_coll, g_TownPlayerActionInfo.kaidanObjId_);
        return false;
    }
    dss::Fix32Vector3 objPos;
    stage_->getObjectPos(objId, polyNo, &objPos);
    dss::Fix32Vector3 dir;
    TownActionCalculate::getDirByIdx(cmn::g_cmnPartyInfo.dirIdx_, dir);
    bool ok = false;
    if ((objPos - cmn::g_cmnPartyInfo.position_) * dir > dss::Fix32(0L)) {
        if (cmn::g_cmnPartyInfo.playerMoved_ != 0) {
            ok = true;
        }
    }
    if (ok) {
        g_TownPlayerActionInfo.kaidanObjId_ = objId;
        g_TownPlayerActionInfo.kaidanPolyNo_ = polyNo;
        return true;
    }
    return false;
}

bool twn::TownPlayerActionCheck::isActionRuraSuccess()
{
    if (cmn::g_cmnPartyInfo.menuAction_ == 1) {
        return true;
    }
    return false;
}

bool twn::TownPlayerActionCheck::isDoorAction()
{
    if (g_TownPlayerActionInfo.doorAction_ == 1) {
        return true;
    }
    return false;
}

bool twn::TownPlayerActionCheck::isFlallAction()
{
    if (stage_->getHitSurfaceIdByType(11) != -1 && stage_->getHitSurfaceIdByType(0) == -1) {
        return true;
    }
    if (g_TownPlayerActionInfo.fallRequest_ == 1) {
        g_TownPlayerActionInfo.fallRequest_ = 0;
        return true;
    }
    return false;
}

bool twn::TownPlayerActionCheck::isIkadaAction()
{
    if (g_TownPlayerActionInfo.ikadaUid_ == -1) {
        return false;
    }
    if (stage_->getHitSurfaceIdByType(10) != -1 || g_TownPlayerActionInfo.ikadaScriptMove_ == 1) {
        dss::Fix32 radius = g_TownPlayerActionInfo.getIkadaRadius() + g_TownPlayerActionInfo.getGetOnRadius();
        dss::Fix32Vector3 raftPos = TownVehicleManager::getSingleton()->raft_.getPosition();
        bool ok = true;
        if (!TownActionCalculate::checkGetOnShipAndIkada(cmn::g_cmnPartyInfo.position_, raftPos, cmn::g_cmnPartyInfo.dirIdx_, radius)) {
            if (g_TownPlayerActionInfo.ikadaScriptMove_ != 1) {
                ok = false;
            }
        }
        if (ok) {
            return true;
        }
    }
    return false;
}

bool twn::TownPlayerActionCheck::isRopeAction()
{
    if (stage_->getHitSurfaceIdByType(6) == -1) {
        return false;
    }
    dss::Fix32Vector3 dir;
    TownActionCalculate::getDirByIdx(cmn::g_cmnPartyInfo.dirIdx_, dir);
    dir.normalize();
    dss::Fix32Vector3 pos = stage_->getHitSurfacePosByType(6);
    dss::Fix32Vector3 surfaceDir = stage_->getHitSurfaceDirByType(6);
    dss::Fix32Vector3 vec = pos - cmn::g_cmnPartyInfo.position_;
    vec.vy = 0L;
    vec.normalize();
    dss::Fix32 limit(0xc00);
    if (dir * (surfaceDir * -1) > limit && dir * vec > limit) {
        return true;
    }
    return false;
}

bool twn::TownPlayerActionCheck::isRuraFailedAction()
{
    if (cmn::g_cmnPartyInfo.menuAction_ == 2) {
        return true;
    }
    return false;
}

bool twn::TownPlayerActionCheck::isShipAction()
{
    if (g_TownPlayerActionInfo.shipUid_ == -1) {
        return false;
    }
    if (stage_->getHitSurfaceIdByType(10) != -1) {
        TownVehicleManager* vehicle = TownVehicleManager::getSingleton();
        dss::Fix32 radius = g_TownPlayerActionInfo.getShipRadius() + g_TownPlayerActionInfo.getGetOnRadius();
        if (TownActionCalculate::checkGetOnShipAndIkada(cmn::g_cmnPartyInfo.position_, vehicle->vehicle_.getPosition(), cmn::g_cmnPartyInfo.dirIdx_, radius)) {
            return true;
        }
    }
    return false;
}

bool twn::TownPlayerActionCheck::isSubeAction()
{
    if (stage_->getHitSurfaceIdByType(8) != -1) {
        return true;
    }
    return false;
}

bool twn::TownPlayerActionCheck::isKaifukuAction()
{
    if (stage_->getHitSurfaceIdByType(4) == -1) {
        return false;
    }
    if (g_TownPlayerActionInfo.kaifukuLock_ != 1) {
        return true;
    }
    return false;
}

bool twn::TownPlayerActionCheck::isGimmick()
{
    if (g_TownPlayerActionInfo.gimmick_ == 1) {
        return true;
    }
    return false;
}

bool twn::TownPlayerActionCheck::isClimbAction()
{
    if (g_TownPlayerActionInfo.fallRequest_ == 0 && stage_->getHitSurfaceIdByType(23) == -1) {
        return false;
    }
    int surface[4] = { -1 };
    for (int i = 0; i < 4; i++) {
        surface[i] = -1;
    }
    dss::Fix32Vector3 start = cmn::g_cmnPartyInfo.position_;
    dss::Fix32Vector3 end = start;
    if (g_TownPlayerActionInfo.fallRequest_ == 1) {
        end.vz.value -= 0x1000;
    } else if (stage_->getHitSurfaceIdByType(23) & 2) {
        end.vz.value += 0x1000;
    } else {
        end.vz.value -= 0x1000;
    }
    stage_->setCrossSurfaceAll(start, end, surface, 4, 1);
    for (int i = 0; i < 4; i++) {
        if ((surface[i] & 0xffff0000) == 0x170000 && (surface[i] & 2) && g_TownPlayerActionInfo.fallRequest_ == 0) {
            short idx = cmn::g_cmnPartyInfo.dirIdx_;
            dss::Fix32Vector3 dir;
            TownActionCalculate::getDirByIdx(idx, dir);
            if (dir.vz > dss::Fix32(0L)) {
                g_TownPlayerActionInfo.climbUp_ = 1;
                return true;
            }
        }
    }
    for (int i = 0; i < 4; i++) {
        if ((surface[i] & 0xffff0000) == 0x170000 && !(surface[i] & 2)) {
            if (g_TownPlayerActionInfo.fallRequest_ == 1) {
                return true;
            }
            short idx = cmn::g_cmnPartyInfo.dirIdx_;
            dss::Fix32Vector3 dir;
            TownActionCalculate::getDirByIdx(idx, dir);
            dss::Fix32Vector3 surfaceDir = stage_->getHitSurfaceDirByType(23);
            if ((dir * surfaceDir).value < -0x800) {
                return true;
            }
        }
    }
    return false;
}

bool twn::TownPlayerActionCheck::isSpa()
{
    if (stage_->getHitSurfaceIdByType(22) != -1) {
        return true;
    }
    return false;
}

bool twn::TownPlayerActionCheck::isJump()
{
    if (stage_->getHitSurfaceIdByType(21) == -1) {
        return false;
    }
    if (g_TownPlayerActionInfo.jumpLock_ != 1) {
        return true;
    }
    return false;
}
