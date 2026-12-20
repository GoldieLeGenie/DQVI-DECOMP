#pragma thumb on
#include "ov002/curling/CurlingCollCheck.hpp"
#include "ov002/curling/CurlingCourseState.hpp"
#include "ov002/curling/CurlingMain.hpp"
#include "ov002/curling/CurlingStage.hpp"

namespace curling {

// the ROM passes a copy of the length (inline parameter)
static inline void setEntityMomentumScalar(CurlingEntity* e, dss::Fix32 m) { e->data_->setMomentumScalar(m); }

CurlingCollCheck* CurlingCollCheck::getSingleton()
{
    static CurlingCollCheck m_singleton;
    return &m_singleton;
}

CurlingCollCheck::CurlingCollCheck()
{
    pinToPinRate_ = 0x14cd;
    stoneToPinRate_ = 0x119a;
    unusedRate_ = 0xcd;
}

void CurlingCollCheck::initialize()
{
    pinCheck_ = 0;
    dataClear();
    initializePinCheck();
    data_ov002_021392c8.getCourseType();
}

void CurlingCollCheck::dataClear()
{
    for (int i = 0; i < COLL_MAX; i++) {
        wallUid_[i] = -1;
        wallDist_[i] = dss::Fix32(0x7fffffff);
    }
    for (int i = 0; i < COLL_MAX; i++) {
        commonObjId_[i] = 0;
        commonObjDist_[i] = dss::Fix32(0x7fffffff);
    }
    for (int i = 0; i < FLOOR_MAX; i++) {
        floorUid_[i] = -1;
    }
    for (int i = 0; i < COLL_MAX; i++) {
        cliffUid_[i] = 0;
        cliffDist_[i] = dss::Fix32(0x7fffffff);
    }
    for (int i = 0; i < COLL_MAX; i++) {
        kekkaiUid_[i] = 0;
        kekkaiDist_[i] = dss::Fix32(0x7fffffff);
    }
    if (pinCheck_ == 1) {
        for (int i = 0; i < PIN_MAX; i++) {
            pinHit_[i].hit_ = 0;
            pinHit_[i].moved_ = 0;
        }
    }
    for (int i = 0; i < COLL_MAX; i++) {
        stampUid_[i] = 0;
    }
}

void CurlingCollCheck::setKekkaiColl(int uid, dss::Fix32 dist)
{
    for (int i = 0; i < COLL_MAX; i++) {
        if (dist.value < kekkaiDist_[i].value) {
            if (i < COLL_MAX - 1) {
                for (int j = COLL_MAX - 1; j > i; j--) {
                    kekkaiUid_[j] = kekkaiUid_[j - 1];
                    kekkaiDist_[j] = kekkaiDist_[j - 1];
                }
            }
            kekkaiUid_[i] = uid;
            kekkaiDist_[i] = dist;
            return;
        }
    }
}

void CurlingCollCheck::setWallColl(int uid, dss::Fix32 dist)
{
    for (int i = 0; i < COLL_MAX; i++) {
        if (dist.value < wallDist_[i].value) {
            if (i < COLL_MAX - 1) {
                for (int j = COLL_MAX - 1; j > i; j--) {
                    wallUid_[j] = wallUid_[j - 1];
                    wallDist_[j] = wallDist_[j - 1];
                }
            }
            wallUid_[i] = uid;
            wallDist_[i] = dist;
            return;
        }
    }
}

void CurlingCollCheck::setCommonObjColl(int poly, dss::Fix32 dist)
{
    for (int i = 0; i < COLL_MAX; i++) {
        if (dist.value < commonObjDist_[i].value) {
            if (i < COLL_MAX - 1) {
                for (int j = COLL_MAX - 1; j > i; j--) {
                    commonObjId_[j] = commonObjId_[j - 1];
                    commonObjDist_[j] = commonObjDist_[j - 1];
                }
            }
            COLL_POLY collPoly;
            CurlingStage::getSingleton()->getCollPoly(poly, &collPoly);
            commonObjId_[i] = collPoly.uid;
            commonObjDist_[i] = dist;
            return;
        }
    }
}

void CurlingCollCheck::setCliffColl(int uid, dss::Fix32 dist)
{
    for (int i = 0; i < COLL_MAX; i++) {
        if (dist.value < cliffDist_[i].value) {
            if (i < COLL_MAX - 1) {
                for (int j = COLL_MAX - 1; j > i; j--) {
                    cliffUid_[j] = cliffUid_[j - 1];
                    cliffDist_[j] = cliffDist_[j - 1];
                }
            }
            cliffUid_[i] = uid;
            cliffDist_[i] = dist;
            return;
        }
    }
}

static inline int checkWallNo(CurlingStage* s, dss::Fix32Vector3& c, dss::Fix32 r, int st, dss::Fix32Vector3& ret) { return s->collCheckWallNo(c, r, st, ret); }

static inline CurlingEntity* getEntity(CurlingMain* m, int i) { return &m->collection_.entities_[i]; }

void CurlingCollCheck::collCheck()
{
    CurlingMain* main = CurlingMain::getSingleton();
    CurlingStage* stage = CurlingStage::getSingleton();
    int floorNum;
    int floorCount;
    int kekkai;
    int stoneIndex = data_ov002_02139458.entityIndex_;
    dss::Fix32Vector3 pos(getEntity(main, stoneIndex)->data_->pos_);
    dataClear();
    floorNum = stage->getFloorPolyNum();
    floorCount = 0;
    for (int i = 0; i < floorNum; i++) {
        COLL_POLY poly;
        stage->getCollPoly(i, &poly);
        if (poly.uid != 0) {
            if (pos.vx.value >= dss::min(poly.bbox[0].x, poly.bbox[1].x) && pos.vz.value >= dss::min(poly.bbox[0].z, poly.bbox[1].z) &&
                pos.vx.value <= dss::max(poly.bbox[0].x, poly.bbox[1].x) && pos.vz.value <= dss::max(poly.bbox[0].z, poly.bbox[1].z)) {
                floorUid_[floorCount] = poly.uid;
                if (++floorCount >= FLOOR_MAX) {
                    break;
                }
            }
        }
    }
    int wall = 0;
    dss::Fix32Vector3 hit(0, 0, 0);
    dss::Fix32 radius(getEntity(main, stoneIndex)->data_->radius_);
    int stampCount = 0;
    while (true) {
        wall = checkWallNo(stage, pos, radius, wall, hit);
        if (wall == -1) {
            break;
        }
        dss::Fix32 dist = (pos - hit).lengthsq();
        int id = coll_GetObjId(stage->fldStage_.m_fld.m_coll, wall);
        int obj;
        if (id == -1) {
            obj = -1;
        } else {
            obj = stage->fldStage_.m_fld.GetMapObjCommonId(id);
        }
        if (obj != -1) {
            COLL_POLY poly;
            stage->getCollPoly(wall, &poly);
            kekkai = 0;
            if (poly.uid != 0) {
                CurlingCourseState::CourseParam* param = data_ov002_021392c8.getCourseParaFromId(poly.uid);
                if (param->type == 2 && param->index == 6) {
                    kekkai = 1;
                    setKekkaiColl(poly.uid, dss::Fix32(dist));
                }
            }
            if (kekkai == 0) {
                setCommonObjColl(wall, dss::Fix32(dist));
            }
        } else {
            COLL_POLY poly;
            stage->getCollPoly(wall, &poly);
            if (poly.uid == 0) {
                setWallColl(wall, dss::Fix32(dist));
            } else if (poly.uid != 0x75de && poly.uid != 0x75e0 && poly.uid != 0x75e2) {
                setCliffColl(poly.uid, dss::Fix32(dist));
            } else if (stampCount < COLL_MAX) {
                stampUid_[stampCount] = poly.uid;
                stampCount++;
            }
        }
        wall++;
    }
    setCollData(stoneIndex);
    if (pinCheck_ == 1) {
        allPinCheck();
    }
}

void CurlingCollCheck::setCollData(int stone)
{
    CurlingMain* main = CurlingMain::getSingleton();
    CurlingEntity* stoneEntity = &main->collection_.entities_[stone];
    dss::Fix32Vector3 pos(stoneEntity->data_->pos_);
    int wallCount = 0;
    int commonCount = 0;
    int cliffCount = 0;
    int kekkaiCount = 0;
    int count = main->collection_.count_;
    dss::Fix32 stoneRadius(stoneEntity->data_->radius_);
    for (int i = 0; i < count; i++) {
        if (i == stone) {
            continue;
        }
        CurlingEntity* entity = &main->collection_.entities_[i];
        switch (entity->data_->collType_) {
            case 1: {
                dss::Fix32Vector3 dpos(entity->data_->pos_);
                dss::Fix32 sum = stoneRadius + dss::Fix32(entity->data_->radius_);
                sum *= sum;
                if ((pos - dpos).lengthsq() < sum) {
                    entity->data_->hitEntity_ = stone;
                }
                break;
            }
            case 3:
                if (commonCount < COLL_MAX && commonObjId_[commonCount] != 0) {
                    entity->data_->uid_ = commonObjId_[commonCount];
                    entity->data_->hitEntity_ = stone;
                    commonCount++;
                }
                break;
            case 5:
                if (wallCount < COLL_MAX && wallUid_[wallCount] != -1) {
                    entity->data_->uid_ = wallUid_[wallCount];
                    entity->data_->hitEntity_ = stone;
                    wallCount++;
                }
                break;
            case 4:
                if (kekkaiCount < COLL_MAX && kekkaiUid_[kekkaiCount] != 0) {
                    entity->data_->uid_ = kekkaiUid_[kekkaiCount];
                    entity->data_->hitEntity_ = stone;
                    kekkaiCount++;
                }
                break;
            case 6:
                if (cliffCount < COLL_MAX && cliffUid_[cliffCount] != 0) {
                    entity->data_->uid_ = cliffUid_[cliffCount];
                    entity->data_->hitEntity_ = stone;
                    cliffCount++;
                }
                break;
            case 7:
                setFloor(i);
                break;
            case 8:
                setStamp(i);
                break;
            case 10:
                if (pos.vy <= entity->data_->pos_.vy) {
                    entity->data_->hitEntity_ = stone;
                }
                break;
            case 9:
                setFall(i);
                break;
        }
    }
}

void CurlingCollCheck::initializePinCheck()
{
    for (int i = 0; i < PIN_MAX; i++) {
        pins_[i] = 0;
        pinHit_[i].clear();
    }
    CurlingMain* main = CurlingMain::getSingleton();
    int count = main->collection_.count_;
    int pinCount = 0;
    for (int i = 0; i < count; i++) {
        CurlingEntity* entity = &main->collection_.entities_[i];
        if (entity->data_->collType_ == 2) {
            pins_[pinCount] = entity;
            pinCount++;
        }
    }
    if (pins_[0] != 0) {
        pinCheck_ = 1;
        stoneToPinCheck_ = 1;
    }
}

void CurlingCollCheck::setPinMormentum(int uid, int index)
{
    CurlingMain::getSingleton();
    int a = -1;
    int b = -1;
    if (uid <= 0) {
        return;
    }
    for (int i = 0; i < PIN_MAX; i++) {
        if (uid == pins_[i]->data_->uid_) {
            a = i;
            break;
        }
    }
    if (pinHit_[a].moved_ == 1) {
        return;
    }
    if (index != 0) {
        for (int i = 0; i < PIN_MAX; i++) {
            if (index == pins_[i]->data_->uid_) {
                b = i;
                break;
            }
        }
        setPinToPinMormentumVector(a, b, pinToPinRate_, pinToPinRate_);
        pinHit_[a].moved_ = 1;
        pinHit_[b].moved_ = 1;
        return;
    }
    setStoneToPinMormentumVector(a, stoneToPinRate_);
    pinHit_[a].moved_ = 1;
}

void CurlingCollCheck::setStoneToPinMormentumVector(int index, dss::Fix32 rate)
{
    CurlingEntity* stone = CurlingMain::getSingleton()->getStoneEntity();
    dss::Fix32Vector3 normal = pins_[index]->data_->pos_ - stone->data_->pos_;
    normal.normalize();
    dss::Fix32Vector3 pinVelocity = pins_[index]->data_->momentum_ * dss::Fix32(pins_[index]->data_->speed_);
    dss::Fix32Vector3 stoneVelocity = stone->data_->momentum_ * dss::Fix32(stone->data_->speed_);
    dss::Fix32 diff = (stoneVelocity * normal) - (pinVelocity * normal);
    dss::Fix32Vector3 velocity = pinVelocity + normal * (diff * rate);
    pins_[index]->data_->setMomentumVector(velocity);
    setEntityMomentumScalar(pins_[index], velocity.length());
}

void CurlingCollCheck::setPinToPinMormentumVector(int a, int b, dss::Fix32 rateA, dss::Fix32 rateB)
{
    dss::Fix32Vector3 normal = pins_[a]->data_->pos_ - pins_[b]->data_->pos_;
    normal.normalize();
    dss::Fix32Vector3 velocityA = pins_[a]->data_->momentum_ * dss::Fix32(pins_[a]->data_->speed_);
    dss::Fix32Vector3 velocityB = pins_[b]->data_->momentum_ * dss::Fix32(pins_[b]->data_->speed_);
    dss::Fix32 diff = (velocityB * normal) - (velocityA * normal);
    dss::Fix32Vector3 newA = velocityA + normal * (diff * rateA);
    dss::Fix32Vector3 newB = velocityB - normal * (diff * rateB);
    pins_[a]->data_->setMomentumVector(newA);
    setEntityMomentumScalar(pins_[a], newA.length());
    pins_[b]->data_->setMomentumVector(newB);
    setEntityMomentumScalar(pins_[b], newB.length());
}

void CurlingCollCheck::allPinCheck()
{
    dss::Fix32 pinWidth = dss::Fix32(pins_[0]->data_->radius_) * 2;
    dss::Fix32 pinDist = pinWidth * pinWidth;
    dss::Fix32Vector3 stonePos(CurlingMain::getSingleton()->getStonePosition());
    dss::Fix32 sum = dss::Fix32(CurlingMain::getSingleton()->getStoneEntity()->data_->radius_) + dss::Fix32(pins_[0]->data_->radius_);
    dss::Fix32 stoneDist = sum * sum;
    if (stoneToPinCheck_ == 1) {
        for (int i = 0; i < PIN_MAX; i++) {
            dss::Fix32Vector3 d = stonePos - pins_[i]->data_->pos_;
            if (dss::abs(d.vx.value) <= sum.value && dss::abs(d.vz.value) <= sum.value && !(d.lengthsq() > stoneDist) &&
                pinHit_[i].hitPin_[PIN_MAX] == 0) {
                pins_[i]->data_->hitEntity_ = 0;
                pinHit_[i].hitPin_[PIN_MAX] = 1;
                pinHit_[i].hit_ = 1;
                break;
            }
        }
    }
    for (int i = 0; i < PIN_MAX; i++) {
        CurlingEntityData* data = pins_[i]->data_;
        if (pinHit_[i].hit_ != 1 && data->collType_ == 2) {
            for (int j = i + 1; j < PIN_MAX; j++) {
                if (pinHit_[i].hitPin_[j] != 1 && pins_[j]->data_->collType_ == 2) {
                    dss::Fix32Vector3 d = pins_[i]->data_->pos_ - pins_[j]->data_->pos_;
                    if (dss::abs(d.vx.value) <= pinWidth.value && dss::abs(d.vz.value) <= pinWidth.value && !(d.lengthsq() > pinDist)) {
                        pinHit_[i].hit_ = 1;
                        pinHit_[i].hitPin_[j] = 1;
                        pins_[i]->data_->hitEntity_ = pins_[j]->data_->uid_;
                        pinHit_[j].hit_ = 1;
                        pinHit_[j].hitPin_[i] = 1;
                        pins_[j]->data_->hitEntity_ = pins_[i]->data_->uid_;
                        break;
                    }
                }
            }
        }
    }
}

void CurlingCollCheck::PinHitInfo::clear()
{
    hit_ = 0;
    moved_ = 0;
    for (int i = 0; i < PIN_MAX + 1; i++) {
        hitPin_[i] = 0;
    }
}


void CurlingCollCheck::setFloor(int index)
{
    CurlingMain* main = CurlingMain::getSingleton(); CurlingEntity* entities = main->collection_.entities_;
    for (int i = 0; i < FLOOR_MAX; i++) {
        if (floorUid_[i] == 0x75dd) {
            entities[index].data_->hitEntity_ = 1;
        }
    }
}

void CurlingCollCheck::setStamp(int index)
{
    CurlingMain* main = CurlingMain::getSingleton();
    for (int i = 0; i < COLL_MAX; i++) {
        if (stampUid_[i] == 0x75de || stampUid_[i] == 0x75e0 || stampUid_[i] == 0x75e2) {
            CurlingEntity* entity = &main->collection_.entities_[index];
            entity->data_->hitEntity_ = 1;
            entity->data_->uid_ = stampUid_[i];
            return;
        }
    }
}

void CurlingCollCheck::setFall(int index)
{
    CurlingMain* main = CurlingMain::getSingleton();
    int stone = data_ov002_02139458.entityIndex_;
    for (int i = 0; i < FLOOR_MAX; i++) {
        if (floorUid_[i] == 0x75dc) {
            main->collection_.entities_[index].data_->hitEntity_ = stone;
            return;
        }
    }
}

void CurlingCollCheck::setNoCheckStoneToPin()
{
    stoneToPinCheck_ = 0;
}

}
