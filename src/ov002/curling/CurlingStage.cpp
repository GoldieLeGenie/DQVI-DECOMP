#include "ov002/curling/CurlingStage.hpp"
#include "ov002/curling/CurlingSystem.hpp"
#include "main/leveldata/CurlingLevelData.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/status/SlimeCurlingData.hpp"

#pragma thumb on

static const char* s_mapPath = "data/map";

inline dq6::level::CurlingCource* dq6::level::CurlingCource::getRecord(int index)
{
    return (CurlingCource*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

namespace curling {

CurlingStage::CurlingStage()
{
}

CurlingStage::~CurlingStage()
{
}

CurlingStage* CurlingStage::getSingleton()
{
    static CurlingStage m_singleton;
    return &m_singleton;
}

void CurlingStage::initialize()
{
    dq6::level::CurlingCource* cource = dq6::level::CurlingCource::getRecord(status::g_SlimeCurlingData.stage_ + 1);
    int mapNameId = cource->mapNameId;
    fldStage_.setPath(s_mapPath);
    fldStage_.load(dq6::level::g_LevelDataUtility.getMapNameById(mapNameId));
    fldStage_.setup();
    unused_18c = 0;
    eraseFlag_ = 0;
    for (int i = 0; i < ERASE_MAX; i++) {
        eraseUid_[i] = 0;
    }
    for (int i = 0; i < BARRIER_MAX; i++) {
        eraseBarrierUid_[i] = 0;
        eraseBarrierTimer_[i] = 0;
    }
}

void CurlingStage::terminate()
{
    fldStage_.cleanup();
    fldStage_.terminate();
}

void CurlingStage::execute()
{
    if (eraseFlag_ != 0) {
        int flag = 0;
        for (int i = 0; i < ERASE_MAX; i++) {
            if (eraseUid_[i] != 0) {
                if (fldStage_.IsCommonAnimationEnd(eraseUid_[i])) {
                    fldStage_.eraseObject(eraseUid_[i], 1);
                    eraseUid_[i] = 0;
                }
                flag = 1;
            }
        }
        eraseFlag_ = flag;
    }
    if (eraseBarrierFlag_ != 0) {
        int flag = 0;
        for (int i = 0; i < BARRIER_MAX; i++) {
            int uid = eraseBarrierUid_[i];
            if (uid != 0) {
                if (eraseBarrierTimer_[i] > 8) {
                    signed char alpha = 0x1f - (eraseBarrierTimer_[i] - 8) * 2;
                    if (alpha < 0) {
                        fldStage_.eraseObject(uid, 1);
                        eraseBarrierUid_[i] = 0;
                    } else {
                        fldStage_.m_fld.SetMapUidAlpha(uid, alpha, 0);
                    }
                }
                eraseBarrierTimer_[i]++;
                flag = 1;
            }
        }
        eraseBarrierFlag_ = flag;
    }
}

void CurlingStage::draw()
{
    fldStage_.draw();
}

void CurlingStage::addEraseUid(int uid)
{
    eraseFlag_ = 1;
    for (int i = 0; i < ERASE_MAX; i++) {
        if (eraseUid_[i] == 0) {
            eraseUid_[i] = uid;
            return;
        }
    }
}

void CurlingStage::addEraseBarrierUid(int uid)
{
    eraseBarrierFlag_ = 1;
    for (int i = 0; i < BARRIER_MAX; i++) {
        if (eraseBarrierUid_[i] == 0) {
            eraseBarrierUid_[i] = uid;
            eraseBarrierTimer_[i] = 0;
            return;
        }
    }
}

dss::Fix32Vector3 CurlingStage::getMapUidPos(int uid)
{
    dss::Fix32Vector3 pos;
    VecFx32 vec = fldStage_.getUidPos(uid);
    pos.vx.value = vec.x;
    pos.vy.value = vec.y;
    pos.vz.value = vec.z;
    return pos;
}

dss::Fix32Vector3 CurlingStage::getUidPosForAll(int uid)
{
    dss::Fix32Vector3 pos;
    int count = 0;
    int polyNum = fldStage_.m_fld.m_coll->poly_size;
    for (int i = 0; i < polyNum; i++) {
        COLL_POLY poly;
        fldStage_.collGetPoly(i, &poly);
        if (poly.uid == uid) {
            dss::Fix32Vector3 center;
            if (poly.type & 1) {
                for (int j = 0; j < 4; j++) {
                    center.vx.value += poly.vertex[j].x;
                    center.vy.value += poly.vertex[j].y;
                    center.vz.value += poly.vertex[j].z;
                }
                center = center / 4;
            } else {
                for (int j = 0; j < 3; j++) {
                    center.vx.value += poly.vertex[j].x;
                    center.vy.value += poly.vertex[j].y;
                    center.vz.value += poly.vertex[j].z;
                }
                center = center / 3;
            }
            pos += center;
            count++;
        }
    }
    pos = pos / count;
    return pos;
}

int CurlingStage::getCollPoly(int poly, COLL_POLY* out)
{
    return fldStage_.collGetPoly(poly, out);
}

int CurlingStage::getFloorPolyNum()
{
    return fldStage_.m_fld.m_coll->floor_poly_size;
}

// emitted here in the ROM, just before CurlingSystem.cpp
CurlingSystem::CurlingSystem()
{
}

CurlingSystem::~CurlingSystem()
{
}

}
