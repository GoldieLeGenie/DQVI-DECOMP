#include "ov000/btl/BattleEffectUnit.hpp"
#include "ov000/btl/BattleCamera.hpp"
#include "ov000/btl/BattleEffectGroup.hpp"
#include "ov000/btl/BattleEffectStorage.hpp"
#include "ov018/btl/BattleMonsterDraw2.hpp"
#include "main/cmn/CommonEffectLocation.hpp"
#include "main/cmn/CommonEffectResource.hpp"
#include "main/data/FileLoader.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/leveldata/EffectParam.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/CharacterStatus.hpp"
#include "main/status/UseActionParam.hpp"
#include "nitro/os.hpp"
#include "main/dss/MainHeap.hpp"


#pragma thumb on

inline dq6::level::EffectParam* dq6::level::EffectParam::getRecord(int index) { return (EffectParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
inline status::CharacterStatus* status::UseActionParam::getActorCharacterStatus() { return actorCharacterStatus_; }
inline status::CharacterStatus* status::UseActionParam::getTargetCharacterStatus(int index) { return targetCharacterStatus_[index]; }
inline int status::UseActionParam::getActionIndex() { return actionIndex_; }
inline int status::UseActionParam::getTargetCount() { return targetCount_; }
inline status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo() { return haveStatusInfo_; }
inline CharacterType status::CharacterStatus::getCharacterType() { return characterType_; }
inline int dq6::level::ActionParam::getDirect() { return (byte_4E & 0x38) >> 3; }
inline dq6::level::ActionParam* dq6::level::ActionParam::getRecord(int index) { return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
inline unsigned short dq6::level::EffectParam::getIndex() { return index; }
inline unsigned short dq6::level::EffectParam::getFrame() { return frame; }
inline unsigned short dq6::level::EffectParam::getHoming() { return homing; }
inline unsigned short dq6::level::EffectParam::getSound() { return sound; }
inline unsigned short dq6::level::EffectParam::getCamera() { return camera; }
inline unsigned short dq6::level::EffectParam::getCamera2() { return camera2; }
inline unsigned char dq6::level::EffectParam::getInterval() { return interval; }
inline unsigned char dq6::level::EffectParam::getColor() { return color; }
inline unsigned char dq6::level::EffectParam::getHold() { return hold; }
inline unsigned char dq6::level::EffectParam::getWait() { return wait; }
inline char dq6::level::EffectParam::getFailed() { return byte_2 & 0x1; }      // DQ VI: byte 0x15
inline char dq6::level::EffectParam::getWay() { return (byte_2 & 0x1C) >> 2; }
inline char dq6::level::EffectParam::getDisplay() { return dummy0 & 0xf; }       // DQ VI: byte 0x16
inline char dq6::level::EffectParam::getFlicker() { return (dummy0 & 0xf0) >> 4; }
inline btl::BattleMonster& btl::BattleMonsterDraw2::getMonster(int index) { return monsters_[index]; }
inline dss::Fix32Vector3 btl::BattleMonster::getPosition() { return *monsterDraw_.getPosition(); }
inline dss::Fix32Vector3 btl::BattleMonster::getNullPosition(int index, int no) { return monsterDraw_.getNullPosition(index, no); }
inline bool btl::BattleMonster::isAirMonster() { return flag_.check(FLAG_AIR_MONSTER); }

cmn::CommonEffectResource* btl::BattleEffectUnit::resource_;
btl::BattleEffectStorage* btl::BattleEffectUnit::storage_;

btl::BattleEffectUnit::BattleEffectUnit()
{
}

btl::BattleEffectUnit::~BattleEffectUnit()
{
}

void btl::BattleEffectUnit::setControlData(BattleEffectStorage* storage, cmn::CommonEffectResource* resource)
{
    storage_ = storage;
    resource_ = resource;
}

void btl::BattleEffectUnit::initialize()
{
    effect_ = -1;
    start_ = false;
    upper_ = true;
    max_ = 0;
    process_ = 0;
    pass_ = 0;
    frame_ = 0;
    for (int i = 0; i < MAX_CONTAINER; i++) {
        group_[i] = 0;
    }
}

void btl::BattleEffectUnit::terminate()
{
    for (int i = 0; i < MAX_CONTAINER; i++) {
        if (group_[i] != 0 && group_[i]->isEnable()) {
            cleanupEffectGroup(i);
        }
    }
}

void btl::BattleEffectUnit::setTarget(status::UseActionParam& useActionParam)
{
    if (effect_ < 0) {
        return;
    }
    max_ = 0;
    if (dq6::level::EffectParam::getRecord(effect_)->getInterval() != 0) {
        int count = useActionParam.getTargetCount();
        for (int i = 0; i < count; i++) {
            if (dq6::level::ActionParam::getRecord(useActionParam.getActionIndex())->getDirect() == 4 &&
                useActionParam.getTargetCharacterStatus(i)->getCharacterType() == PLAYER) {
                continue;
            }
            if (result_[i]) {
                if (useActionParam.getTargetCharacterStatus(i)->getHaveStatusInfo().isMosyasExec()) {
                    upper_ = false;
                }
                setEffectPosition(max_, useActionParam.getTargetCharacterStatus(i)->getHaveStatusInfo().drawCtrlId_, 1);
                max_++;
            }
            else {
                dss::Fix32Vector3 position(0, -0x80000, 0);
                targetPos_[max_] = position;
                max_++;
            }
        }
    }
    else {
        max_ = 1;
        status::CharacterStatus* actor = useActionParam.getActorCharacterStatus();
        if (actor->getCharacterType() == MONSTER) {
            if (useActionParam.getTargetCharacterStatus(0)->getCharacterType() == PLAYER) {
                if (actor->getHaveStatusInfo().isMosyasExec()) {
                    upper_ = false;
                }
                setEffectPosition(0, useActionParam.getActorCharacterStatus()->getHaveStatusInfo().drawCtrlId_, 1);
            }
            else {
                if (useActionParam.getTargetCharacterStatus(0)->getHaveStatusInfo().isMosyasExec()) {
                    upper_ = false;
                }
                setEffectPosition(0, useActionParam.getTargetCharacterStatus(0)->getHaveStatusInfo().drawCtrlId_, 1);
            }
        }
        else {
            if (useActionParam.getTargetCharacterStatus(0)->getHaveStatusInfo().isMosyasExec()) {
                upper_ = false;
            }
            setEffectPosition(0, useActionParam.getTargetCharacterStatus(0)->getHaveStatusInfo().drawCtrlId_, 1);
        }
    }
    if (dq6::level::EffectParam::getRecord(effect_)->getHoming() != 0 && max_ == 1) {
        int homing = dq6::level::EffectParam::getRecord(effect_)->getHoming();
        int hold = dq6::level::EffectParam::getRecord(effect_)->getHold();
        homingIndex_ = BattleCamera::getSingleton()->setHomingTarget(useActionParam.getTargetCharacterStatus(0)->getHaveStatusInfo().drawCtrlId_, homing, hold);
    }
    if (dq6::level::EffectParam::getRecord(effect_)->getWay() == 2) {
        shufflePosition();
    }
    upper_ = true;
}

void btl::BattleEffectUnit::setTarget(status::CharacterStatus* actor, int anim)
{
    if (effect_ < 0) {
        return;
    }
    if (dq6::level::EffectParam::getRecord(effect_)->getFailed()) {
        return;
    }
    max_ = 1;
    if (actor->getHaveStatusInfo().isMosyasExec()) {
        upper_ = false;
    }
    setEffectPosition(0, actor->getHaveStatusInfo().drawCtrlId_, anim);
    if (dq6::level::EffectParam::getRecord(effect_)->getHoming() != 0 && max_ == 1) {
        int homing = dq6::level::EffectParam::getRecord(effect_)->getHoming();
        int hold = dq6::level::EffectParam::getRecord(effect_)->getHold();
        homingIndex_ = BattleCamera::getSingleton()->setHomingTarget(actor->getHaveStatusInfo().drawCtrlId_, homing, hold);
    }
    if (dq6::level::EffectParam::getRecord(effect_)->getWay() == 2) {
        shufflePosition();
    }
    upper_ = true;
}

void btl::BattleEffectUnit::setSpecialTarget(int ctrlID, int anim)
{
    if (effect_ < 0) {
        return;
    }
    max_ = 1;
    setEffectPosition(0, ctrlID, anim);
}

void btl::BattleEffectUnit::setup(int effect)
{
    char filename[128];
    effect_ = effect;
    dss::sprintf_s(filename, sizeof(filename), "data/effect/effect%03d.lz", dq6::level::EffectParam::getRecord(effect_)->getIndex());
    if (!dss::g_File.isExist(filename, dss::File::Switching)) {
        effect_ = -1;
        return;
    }
    for (int i = 0; i < MAX_CONTAINER; i++) {
        result_[i] = true;
    }
    start_ = false;
    frame_ = 0;
    process_ = 0;
    pass_ = 0;
    hit_ = 0;
    homingIndex_ = 0;
}

void btl::BattleEffectUnit::cleanup()
{
    effect_ = -1;
    start_ = false;
    for (int i = 0; i < MAX_CONTAINER; i++) {
        group_[i] = 0;
    }
}

void btl::BattleEffectUnit::setEffectPosition(int index, int monsterIndex, int anim)
{
    if (monsterIndex < 0) {
        monsterIndex = 0;
    }
    BattleMonster& monster = BattleMonsterDraw2::getSingleton().getMonster(monsterIndex);
    if (dq6::level::EffectParam::getRecord(effect_)->getDisplay() == 0) {
        dss::Fix32Vector3 position(0, 0, 0);
        targetPos_[index] = position;
        if (dq6::level::EffectParam::getRecord(effect_)->getWay() == 3 && monster.isAirMonster() && upper_) {
            targetPos_[index].vy.value = 0xc000;
        }
    }
    else if (dq6::level::EffectParam::getRecord(effect_)->getDisplay() <= 3) {
        targetPos_[index] = monster.getPosition() - monster.getNullPosition(1, dq6::level::EffectParam::getRecord(effect_)->getDisplay());
    }
    else {
        targetPos_[index] = monster.getPosition() - monster.getNullPosition(anim, dq6::level::EffectParam::getRecord(effect_)->getDisplay());
    }
    if (dq6::level::EffectParam::getRecord(effect_)->getFlicker() != 0) {
        int x = DssRand::rand(dq6::level::EffectParam::getRecord(effect_)->getFlicker() << 8) - (dq6::level::EffectParam::getRecord(effect_)->getFlicker() << 7);
        int y = DssRand::rand(dq6::level::EffectParam::getRecord(effect_)->getFlicker() << 8) - (dq6::level::EffectParam::getRecord(effect_)->getFlicker() << 7);
        targetPos_[index].vx.value += x;
        targetPos_[index].vy.value += y;
    }
    targetPos_[index].vz.value += 0x500;
}

void btl::BattleEffectUnit::shufflePosition()
{
    if (max_ > 1) {
        for (int i = 0; i < 16; i++) {
            int a = DssRand::rand(max_);
            int b = DssRand::rand(max_);
            dss::Fix32Vector3 position(targetPos_[a]);
            targetPos_[a] = targetPos_[b];
            targetPos_[b] = position;
        }
    }
}

bool btl::BattleEffectUnit::isPossible()
{
    if (storage_->getContainerStock() < max_) {
        return false;
    }
    if (resource_->getResourceStock() < 2) {
        return false;
    }
    int index = dq6::level::EffectParam::getRecord(effect_)->getIndex();
    unsigned int size = cmn::CommonEffectData::getEffectSize(index);
    if (cmn::CommonEffectData::isSecondEffect(index)) {
        size += cmn::CommonEffectData::getEffectSize(index + 10000);
    }
    if (getAppHeapAllocatableSize(&g_MainHeap) < size) {
        return false;
    }
    return true;
}

void btl::BattleEffectUnit::setupEffectGroup(int index)
{
    char filename[128];
    dss::sprintf_s(filename, sizeof(filename), "data/effect/effect%03d.lz", dq6::level::EffectParam::getRecord(effect_)->getIndex());
    if (!dss::g_File.isExist(filename, dss::File::Switching)) {
        return;
    }
    group_[index] = storage_->getContainer();
    BattleEffectGroup* group = group_[index];
    cmn::CommonEffectData* second;
    if (cmn::CommonEffectData::isSecondEffect(dq6::level::EffectParam::getRecord(effect_)->getIndex())) {
        second = resource_->getResource(dq6::level::EffectParam::getRecord(effect_)->getIndex() + 10000);
    }
    cmn::CommonEffectData* data = resource_->getResource(dq6::level::EffectParam::getRecord(effect_)->getIndex());
    if (resource_->getRefCounter(dq6::level::EffectParam::getRecord(effect_)->getIndex()) == 1) {
        group->addEffect(data, true);
    }
    else {
        group->addEffect(data, false);
    }
    if (cmn::CommonEffectData::isSecondEffect(dq6::level::EffectParam::getRecord(effect_)->getIndex())) {
        if (resource_->getRefCounter(dq6::level::EffectParam::getRecord(effect_)->getIndex() + 10000) == 1) {
            group->addEffect(second, true);
        }
        else {
            group->addEffect(second, false);
        }
    }
    if (dq6::level::EffectParam::getRecord(effect_)->getWay() == 5) {
        targetPos_[index].set(0, 0, 0);
    }
    group->setPosition(targetPos_[index]);
    group->setDisplayType(dq6::level::EffectParam::getRecord(effect_)->getWay(), 0);
    group->setDisplayType(dq6::level::EffectParam::getRecord(effect_)->getWay(), 1);
    group->setScale(dss::Fix32(dq6::level::EffectParam::getRecord(effect_)->scale));
}

void btl::BattleEffectUnit::cleanupEffectGroup(int index)
{
    if (resource_->getRefCounter(dq6::level::EffectParam::getRecord(effect_)->getIndex()) == 1) {
        group_[index]->cleanup(true);
    }
    else {
        group_[index]->cleanup(false);
    }
    group_[index] = 0;
    pass_++;
    storage_->restoreContainer();
    resource_->restoreResource(dq6::level::EffectParam::getRecord(effect_)->getIndex());
    if (cmn::CommonEffectData::isSecondEffect(dq6::level::EffectParam::getRecord(effect_)->getIndex())) {
        resource_->restoreResource(dq6::level::EffectParam::getRecord(effect_)->getIndex() + 10000);
    }
}

void btl::BattleEffectUnit::draw()
{
    if (start_) {
        for (int i = pass_; i < max_; i++) {
            group_[i]->draw();
        }
    }
}

void btl::BattleEffectUnit::extraDraw()
{
    if (start_) {
        for (int i = pass_; i < max_; i++) {
            group_[i]->extraDraw();
        }
    }
}

void btl::BattleEffectUnit::waitStart()
{
    if (effect_ < 0 || start_) {
        return;
    }
    {
        if (frame_ == 0) {
            if (isPossible()) {
                start_ = true;
                if (dq6::level::EffectParam::getRecord(effect_)->getColor() != 0) {
                    if (max_ == 0) {
                        cmn::CommonEffectLocation::getSingleton().start(dq6::level::EffectParam::getRecord(effect_)->getColor(), 0);
                    }
                    else {
                        int interval = dq6::level::EffectParam::getRecord(effect_)->getInterval();
                        cmn::CommonEffectLocation::getSingleton().start(dq6::level::EffectParam::getRecord(effect_)->getColor(), (max_ - 1) * interval);
                    }
                }
                OS_Wait();
                for (int i = 0; i < max_; i++) {
                    setupEffectGroup(i);
                }
                if (dq6::level::EffectParam::getRecord(effect_)->getHoming() != 0 && max_ == 1) {
                    int index = homingIndex_;
                    BattleCamera::getSingleton()->homing_[index].step_ = BattleCameraHoming::STEP_START;
                }
            }
        }
        else {
            frame_++;
        }
    }
}

void btl::BattleEffectUnit::execute()
{
    waitStart();
    if (!start_) {
        return;
    }
    if (max_ == 0) {
        cleanup();
        return;
    }
    if (frame_ % dq6::level::EffectParam::getRecord(effect_)->getInterval() == 0 && process_ < max_) {
        if (dq6::level::EffectParam::getRecord(effect_)->getCamera() != 0 || dq6::level::EffectParam::getRecord(effect_)->getCamera2() != 0) {
            unsigned short camera = dq6::level::EffectParam::getRecord(effect_)->getCamera();
            unsigned short camera2 = dq6::level::EffectParam::getRecord(effect_)->getCamera2();
            BattleCamera::getSingleton()->setCameraAnimation(camera, camera2, dq6::level::EffectParam::getRecord(effect_)->getWait());
        }
        group_[process_]->start();
        if (result_[process_]) {
            SoundManager::playSe(dq6::level::EffectParam::getRecord(effect_)->getSound(), 0);
        }
        process_++;
    }
    int interval = dq6::level::EffectParam::getRecord(effect_)->getInterval();
    if ((frame_ - hit_ * interval) % dq6::level::EffectParam::getRecord(effect_)->getFrame() == 0 && hit_ < max_) {
        hit_++;
    }
    for (int i = pass_; i < process_; i++) {
        if (group_[i]->isEnable() && group_[i]->isEnd()) {
            cleanupEffectGroup(i);
        }
    }
    if (process_ == max_ && pass_ == max_) {
        if (frame_ >= dq6::level::EffectParam::getRecord(effect_)->getFrame() + max_ * dq6::level::EffectParam::getRecord(effect_)->getInterval()) {
            cleanup();
        }
    }
    frame_++;
}

int btl::BattleEffectUnit::getHitFrame()
{
    return dq6::level::EffectParam::getRecord(effect_)->getFrame();
}

bool btl::BattleEffectUnit::isEnable()
{
    return effect_ >= 0;
}

void btl::BattleEffectUnit::setWaitTime(int time)
{
    if (time < 0) {
        time = 0;
    }
    frame_ = -time;
}
