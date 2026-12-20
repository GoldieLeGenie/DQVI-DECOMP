#pragma ipa file
#pragma thumb on
#include "ov002/curling/CurlingMain.hpp"
#include "ov002/curling/CurlingCamera.hpp"
#include "ov002/curling/CurlingCollCheck.hpp"
#include "ov002/curling/CurlingEffectManager.hpp"
#include "ov002/curling/CurlingScoreDraw.hpp"
#include "ov002/curling/CurlingShoot.hpp"
#include "ov002/curling/CurlingSlide.hpp"
#include "ov002/curling/CurlingStage.hpp"
#include "ov002/curling/CurlingStorage.hpp"
#include "main/cmn/CommonParticleEmitter.hpp"
#include "main/dss/MainHeap.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/global/Global.hpp"
#include "main/leveldata/CurlingLevelData.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/SlimeCurlingData.hpp"
#include "nitro/fx/fx_trig.h"

inline dq6::level::CurlingCource* dq6::level::CurlingCource::getRecord(int index)
{
    return (CurlingCource*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::CurlingMonster* dq6::level::CurlingMonster::getRecord(int index)
{
    return (CurlingMonster*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

static const dss::Fix32 s_stoneRadius(0x59a);
static const dss::Fix32 s_runSpeed(0xa4);
static const dss::Fix32 s_walkSpeed(0x52);

namespace curling {

CurlingMain::CurlingMain()
{
}

CurlingMain::~CurlingMain()
{
}

CurlingMain* CurlingMain::getSingleton()
{
    static CurlingMain m_singleton;
    return &m_singleton;
}

void CurlingMain::initialize()
{
    data_ov002_02139458.setup();
    data_ov002_021392c8.setup(status::g_SlimeCurlingData.stage_ + 1);
    CurlingStage::getSingleton()->fldStage_.repopAll();
    CurlingCamera::getSingleton()->resetMoveFlag();
    CurlingScoreDraw::getSingleton()->setup();
    collection_.initialize();
    initStone();
    initParticle();
    initItem();
    initWall();
    initCliff();
    initJump();
    initMonster();
    initBarrier();
    initAttachment();
    g_TouchPanel.initialize();
    CurlingShoot::getSingleton()->initialize();
    CurlingSlide::getSingleton()->initialize();
    CurlingCollCheck::getSingleton()->initialize();
    phaseIndex_ = 0;
    setNextPhase();
    dq6::level::CurlingCource* cource = dq6::level::CurlingCource::getRecord(data_ov002_021392c8.courseIndex_);
    dss::Fix32Vector3 target(0, 0, cource->cameraStartZ);
    CurlingCamera::getSingleton()->camera_.m_camera0.setTarget(target);
    if (data_ov002_021392c8.getCourseType() == 4) {
        CurlingCamera::getSingleton()->camera_.m_camera0.setNear(0x2000);
        CurlingCamera::getSingleton()->camera_.m_camera1.setNear(0x2000);
        dss::Fix32 far(300L);
        CurlingStage::getSingleton()->fldStage_.m_fld.m_bbox_far = far.value;
    }
}

void CurlingMain::terminate()
{
    status::g_SlimeCurlingData.addPlayCount();
    status::g_SlimeCurlingData.setScore(data_ov002_021392c8.score_);
    CurlingShoot::getSingleton()->terminate();
    CurlingSlide::getSingleton()->terminate();
    collection_.terminate();
    CurlingScoreDraw::getSingleton()->cleanup();
    if ((signed char)(dq6::level::CurlingCource::getRecord(data_ov002_021392c8.courseIndex_)->flags5A & 1)) {
        cmn::CommonParticleEmitter::getSingleton()->cleanup();
    }
}

void CurlingMain::execute()
{
    phase_->execute(&collection_);
    if (phase_->isEnd(getStoneEntity())) {
        setNextPhase();
    }
}

void CurlingMain::draw()
{
    CurlingShoot::getSingleton()->draw();
    CurlingEffectManager::getSingleton()->draw();
    collection_.draw();
    CurlingSlide::getSingleton()->draw();
    CurlingScoreDraw::getSingleton()->draw();
}

void CurlingMain::initStone()
{
    CurlingEntity* entity = collection_.createEntity();
    data_ov002_02139458.entityIndex_ = collection_.count_ - 1;
    entity->data_ = &data_ov002_02139458;
    data_ov002_02139458.radius_ = dss::Fix32(s_stoneRadius);
    entity->data_->uid_ = 0;
    entity->data_->pos_ = data_ov002_021392c8.startPos_;
    entity->data_->hitEntity_ = -1;
    entity->data_->collType_ = 1;
    entity->active_ = 1;
    entity->data_->active_ = 1;
    CurlingBehavior* draw = CurlingStorage::getSingleton()->getContainer(4);
    draw->setup(0x2bc, &data_ov002_02139458);
    entity->draw_ = draw;
    entity->move_ = CurlingStorage::getSingleton()->getContainer(3);
    if (data_ov002_021392c8.courseIndex_ == 4) {
        data_ov002_02139458.maxMomentum_ = dss::Fix32(0x2000);
    }
}

void CurlingMain::initWall()
{
    CurlingEntity* entity = collection_.createEntity();
    CurlingEntityData* data = CurlingStorage::getSingleton()->getData(0x13);
    data->setup();
    entity->data_ = data;
    data->uid_ = 0;
    entity->data_->pos_ = dss::Fix32Vector3();
    entity->data_->hitEntity_ = -1;
    entity->active_ = 1;
    entity->data_->active_ = 1;
    entity->draw_ = 0;
    entity->data_->collType_ = 5;
    entity->reaction_ = CurlingStorage::getSingleton()->getContainer(5);
}

void CurlingMain::initCliff()
{
    CurlingEntity* entity = collection_.createEntity();
    CurlingEntityData* data = CurlingStorage::getSingleton()->getData(0x13);
    data->setup();
    entity->data_ = data;
    data->uid_ = 0;
    entity->data_->pos_ = dss::Fix32Vector3();
    entity->data_->hitEntity_ = -1;
    entity->active_ = 1;
    entity->data_->active_ = 1;
    entity->draw_ = 0;
    entity->data_->collType_ = 6;
    entity->reaction_ = CurlingStorage::getSingleton()->getContainer(10);
}

static inline void setDataRadius(CurlingEntityData* data, dss::Fix32 radius)
{
    data->radius_ = radius;
}

static inline void setEntityRadius(CurlingEntity* entity, dss::Fix32 radius)
{
    setDataRadius(entity->data_, radius);
}

static inline void setEntityMomentumScalar(CurlingEntity* entity, dss::Fix32 momentum)
{
    entity->data_->setMomentumScalar(momentum);
}

void CurlingMain::initMonster()
{
    for (int i = 0; i < CurlingCourseState::PARAM_MAX; i++) {
        CurlingCourseState::CourseParam param = data_ov002_021392c8.param_[i];
        if (param.type == 2 && dq6::level::CurlingMonster::getRecord(param.index)->chrId != 0) {
            int uid[32] = { 0 };
            for (int j = 0; j < 32; j++) {
                uid[j] = 0;
            }
            data_ov002_021392c8.shuffleParam(param, uid);
            for (int k = 0; k < param.useCount; k++) {
                CurlingEntity* entity = collection_.createEntity();
                CurlingEntityData* data = CurlingStorage::getSingleton()->getData(0x13);
                dq6::level::CurlingMonster* monster = dq6::level::CurlingMonster::getRecord(param.index);
                data->setup();
                entity->data_ = data;
                data->uid_ = uid[k];
                dss::Fix32Vector3 pos = CurlingStage::getSingleton()->getMapUidPos(uid[k]);
                if (monster->getKind() == 2) {
                    entity->data_->collType_ = 2;
                    entity->move_ = CurlingStorage::getSingleton()->getContainer(1);
                    if (dss::Fix32(data_ov002_021392c8.noPinCheckZ_) > pos.vz) {
                        data_ov002_021392c8.noPinCheckZ_ = dss::Fix32(pos.vz);
                    }
                } else {
                    entity->data_->collType_ = 1;
                }
                entity->active_ = 1;
                entity->data_->active_ = 1;
                entity->data_->pos_ = pos;
                setEntityRadius(entity, dss::Fix32(monster->radius));
                if (monster->getKind() == 1) {
                    CurlingBehavior* draw = CurlingStorage::getSingleton()->getContainer(14);
                    draw->setup(monster->chrId, data);
                    entity->draw_ = draw;
                    entity->data_->pause_ = 1;
                    setEntityMomentumScalar(entity, dss::Fix32(monster->speed));
                    if (dss::Fix32(entity->data_->speed_) > s_runSpeed) {
                        entity->data_->skipFrame_ = 2;
                    } else if (dss::Fix32(entity->data_->speed_) > s_walkSpeed) {
                        entity->data_->skipFrame_ = 3;
                    } else {
                        entity->data_->skipFrame_ = 0;
                    }
                    dss::Fix32Vector3 dir(1.0f, 0.0f, 0.0f);
                    if (entity->data_->pos_.vx >= dss::Fix32(0L)) {
                        dir = dir * -1;
                    }
                    if (dir.vx < dss::Fix32(0L)) {
                        data->animation_ = 1;
                    }
                    entity->data_->setMomentumVector(dir);
                    entity->move_ = CurlingStorage::getSingleton()->getContainer(2);
                } else {
                    CurlingBehavior* draw = CurlingStorage::getSingleton()->getContainer(7);
                    draw->setup(monster->chrId, data);
                    entity->draw_ = draw;
                }
                entity->reaction_ = CurlingStorage::getSingleton()->getContainer(6);
            }
        }
    }
}

void CurlingMain::initItem()
{
    CurlingEntity* entity = collection_.createEntity();
    CurlingEntityData* data = CurlingStorage::getSingleton()->getData(0x13);
    data->setup();
    entity->data_ = data;
    data->collType_ = 3;
    entity->active_ = 1;
    entity->draw_ = 0;
    entity->reaction_ = CurlingStorage::getSingleton()->getContainer(8);
    for (int i = 0; i < CurlingCourseState::PARAM_MAX; i++) {
        CurlingCourseState::CourseParam param = data_ov002_021392c8.param_[i];
        if (param.type == 1) {
            int uid[32] = { 0 };
            for (int j = 0; j < 32; j++) {
                uid[j] = 0;
            }
            data_ov002_021392c8.shuffleParam(param, uid);
            for (int k = param.useCount; k < param.count; k++) {
                CurlingStage::getSingleton()->eraseObject(uid[k], 1);
            }
        }
    }
}

void CurlingMain::initBarrier()
{
    CurlingEntity* entity = collection_.createEntity();
    CurlingEntityData* data = CurlingStorage::getSingleton()->getData(0x13);
    data->setup();
    entity->data_ = data;
    data->collType_ = 4;
    entity->active_ = 1;
    entity->data_->active_ = 1;
    entity->draw_ = 0;
    entity->reaction_ = CurlingStorage::getSingleton()->getContainer(6);
    for (int i = 0; i < CurlingCourseState::PARAM_MAX; i++) {
        CurlingCourseState::CourseParam param = data_ov002_021392c8.param_[i];
        if (param.type == 2 && dq6::level::CurlingMonster::getRecord(param.index)->chrId == 0) {
            for (int k = 0; k < param.useCount; k++) {
                CurlingStage::getSingleton()->fldStage_.m_fld.SetMapUidAlpha(param.uid + k, 0x1f, 0);
                int uid = param.uid + k;
                CurlingStage::getSingleton()->fldStage_.eraseObject(uid + param.count, 1);
                CurlingStage::getSingleton()->fldStage_.eraseObject(uid + param.count * 2, 1);
            }
        }
    }
}

void CurlingMain::initAttachment()
{
    for (int i = 0; i < 4; i++) {
        CurlingEntity* entity = collection_.createEntity();
        CurlingEntityData* data = CurlingStorage::getSingleton()->getData(0x13);
        data->setup();
        entity->data_ = data;
        data->uid_ = i + 1;
        entity->data_->pos_ = data_ov002_02139458.pos_;
        entity->data_->collType_ = 0;
        entity->active_ = 1;
        entity->data_->active_ = 0;
        CurlingBehavior* draw = CurlingStorage::getSingleton()->getContainer(13);
        draw->setup(0x2c7 + i, data);
        entity->draw_ = draw;
        entity->move_ = CurlingStorage::getSingleton()->getContainer(11);
    }
    for (int i = 0; i < 3; i++) {
        CurlingEntity* entity = collection_.createEntity();
        CurlingEntityData* data = CurlingStorage::getSingleton()->getData(0x13);
        data->setup();
        entity->data_ = data;
        data->uid_ = i + 1;
        entity->data_->pos_ = data_ov002_02139458.pos_;
        entity->data_->collType_ = 0;
        entity->active_ = 1;
        entity->data_->active_ = 0;
        CurlingBehavior* draw = CurlingStorage::getSingleton()->getContainer(13);
        draw->setup(0x2c4 + i, data);
        entity->draw_ = draw;
        entity->move_ = CurlingStorage::getSingleton()->getContainer(12);
    }
}

void CurlingMain::initParticle()
{
    dq6::level::CurlingCource* cource = dq6::level::CurlingCource::getRecord(data_ov002_021392c8.courseIndex_);
    if ((signed char)(cource->flags5A & 1)) {
        cmn::CommonParticleEmitter* emitter = cmn::CommonParticleEmitter::getSingleton();
        emitter->setup(0);
        emitter->loopBack_ = 1;
        dss::Fix32 wind;
        int min = cource->windMin;
        int r = DssRand::rand(cource->windMax - min);
        wind.value = r + min;
        data_ov002_021392c8.slope_ = dss::Fix32(wind);
        dss::Fix32Vector3& vel = emitter->baseVelocity_;
        vel.vy.value = -wind.value * 2;
        if (DssRand::rand(2) == 0) {
            vel.vx = FX_Mul(FX_CosIdx(0xeaa0), wind.value);
            vel.vz = FX_Mul(FX_SinIdx(0xeaa0), wind.value);
            data_ov002_021392c8.slopeDir_ = 0x4000;
        } else {
            vel.vx = FX_Mul(FX_CosIdx(0x9550), wind.value);
            vel.vz = FX_Mul(FX_SinIdx(0x9550), wind.value);
            data_ov002_021392c8.slopeDir_ = 0xc000;
        }
        emitter->reconfiguration();
    }
}

void CurlingMain::initJump()
{
    if (data_ov002_021392c8.courseIndex_ == 4) {
        int container[4];
        int type[4];
        container[0] = 0x10;
        container[1] = 0x11;
        container[2] = 0xa;
        container[3] = 0x12;
        type[0] = 7;
        type[1] = 8;
        type[2] = 9;
        type[3] = 0xa;
        dss::Fix32Vector3 pos;
        for (int i = 0; i < 4; i++) {
            CurlingEntity* entity = collection_.createEntity();
            CurlingEntityData* data = CurlingStorage::getSingleton()->getData(0x13);
            data->setup();
            entity->data_ = data;
            entity->data_->collType_ = type[i];
            if (container[i] == 0x12) {
                pos = CurlingStage::getSingleton()->getUidPosForAll(0x75e3);
                data_ov002_021392c8.courseHeight_ = dss::Fix32(pos.vy);
                entity->data_->pos_ = pos;
            }
            entity->active_ = 1;
            entity->draw_ = 0;
            entity->reaction_ = CurlingStorage::getSingleton()->getContainer(container[i]);
        }
        pos = data_ov002_021392c8.getHighScorePosition(status::g_SlimeCurlingData.getMaxScore(data_ov002_021392c8.courseIndex_ - 1));
        CurlingStage::getSingleton()->fldStage_.m_fld.SetMapUidPosFX32(0x75da, (VecFx32*)&pos);
        pos.vx = 0L;
        pos.vy = -0x3c000;
        pos.vz = 0L;
        CurlingStage::getSingleton()->fldStage_.m_fld.SetMapUidPosFX32(0x75db, (VecFx32*)&pos);
        CurlingStage::getSingleton()->fldStage_.eventAnim(0, 0);
    }
}

dss::Fix32Vector3& CurlingMain::getStonePosition()
{
    return getStoneEntity()->data_->pos_;
}

void CurlingMain::setStonePosition(dss::Fix32Vector3& pos)
{
    getStoneEntity()->data_->pos_ = pos;
}

CurlingEntity* CurlingMain::getStoneEntity()
{
    return &collection_.entities_[data_ov002_02139458.entityIndex_];
}

static inline CurlingEntity* entityAt(CurlingEntityCollection* c, int i) { return &c->entities_[i]; }

void CurlingMain::setNextPhase()
{
    switch (phaseIndex_) {
        case 0:
            collection_.entities_[data_ov002_02139458.entityIndex_].active_ = 0;
            wait_.setup(-1, true);
            phase_ = &wait_;
            phaseIndex_ = 1;
            break;
        case 1:
            show_.setup(-1, true);
            phase_ = &show_;
            phaseIndex_ = 3;
            break;
        case 3:
            collection_.entities_[data_ov002_02139458.entityIndex_].active_ = 1;
            hold_.setup(0, false);
            phase_ = &hold_;
            phaseIndex_ = 2;
            break;
        case 2:
            shoot_.setup(0, true);
            {
                int count = collection_.count_;
                for (int i = 0; i < count; i++) {
                    CurlingEntity* entity = entityAt(&collection_, i);
                    entity->data_->pause_ = 0;
                }
            }
            SoundManager::townPlay(0x1f);
            phase_ = &shoot_;
            phaseIndex_ = 4;
            break;
        case 4:
            if (data_ov002_021392c8.getCourseType() != 4) {
                appear_.setup(2, true);
            } else {
                appear_.setup(0xc, true);
            }
            phase_ = &appear_;
            phaseIndex_ = 5;
            break;
        case 5:
            setNextMainPhase();
            phaseIndex_ = 6;
            break;
        case 6:
            result_.setup(-1, true);
            result_.execute(&collection_);
            phase_ = &result_;
            phaseIndex_ = 7;
            SoundManager::stopBgm(0x3c);
            break;
        case 7:
            g_Global.startTown(g_Global.nextMapNameId);
            phaseIndex_ = 0;
            break;
    }
}

void CurlingMain::setNextMainPhase()
{
    if (data_ov002_021392c8.getCourseType() == 4) {
        jump_.setup(0xc, false);
        phase_ = &jump_;
    } else {
        basic_.setup(2, false);
        phase_ = &basic_;
    }
}

}
