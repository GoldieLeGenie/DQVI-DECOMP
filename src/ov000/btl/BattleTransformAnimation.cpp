#pragma ipa file
#include "ov000/btl/BattleTransformAnimation.hpp"
#include "ov000/btl/BattleCamera.hpp"
#include "ov000/btl/BattleEffectManager.hpp"
#include "ov000/btl/BattleStage.hpp"
#include "ov000/leveldata/MonsterTransform.hpp"
#include "ov000/status/MonsterParty.hpp"
#include "ov018/btl/BattleMonsterDraw2.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/object/GameMonster.hpp"
#include "main/object/GameMonsterData.hpp"
#include "main/sound/SoundManager.hpp"


#pragma thumb on

inline FileDataObject::FileDataObject()
{
}

inline FileDataObject::~FileDataObject()
{
}

inline PaletteAnimationObject::PaletteAnimationObject() : texture_(0) {}
inline PaletteAnimation::~PaletteAnimation() {}
inline unsigned int ExcelBinaryData::getRecordCount() { return record_; }
inline dq6::level::MonsterTransform* dq6::level::MonsterTransform::getRecord(int index) { return (MonsterTransform*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
inline unsigned int dq6::level::MonsterTransform::getArraySize() { return binary_.getRecordCount(); }
inline btl::BattleMonster& btl::BattleMonsterDraw2::getMonster(int index) { return monsters_[index]; }

static void waitLoad();

btl::BattleTransformEffect::BattleTransformEffect()
{
    enable_ = 0;
}

btl::BattleTransformEffect::~BattleTransformEffect()
{
}

void btl::BattleTransformEffect::setup(int id, int z, int reverse)
{
    char path[0x80];
    id_ = id;
    reverse_ = reverse;
    dss::sprintf_s(path, sizeof(path), "data/monster/split/m%03d.tex.lz", id_);
    textureData_.setup(path, 1, 1);
    texture_ = (TextureObject*)textureData_.getAddr();
    texture_->loadToVram(0);
    dss::sprintf_s(path, 0x20, "data/monster/split/m%03d.pam", id_);
    if (dss::g_File.isExist(path, dss::File::Switching)) {
        if (paletteData_.getAddr() != NULL) {
            paletteData_.cleanup();
        }
        paletteData_.setup(path, 1, 1);
        palette_.anim_.setup(paletteData_.getAddr());
        palette_.texture_ = texture_;
        palette_.colorCount_ = palette_.anim_.getColorCount();
        palette_.start();
    }
    part_ = 0;
    z_ = z;
    loadNext();
    enable_ = 1;
    frame_ = 0;
    for (int i = 0; i < dq6::level::MonsterTransform::getArraySize(); i++) {
        if (id_ == dq6::level::MonsterTransform::getRecord(i)->monster) {
            index_ = i;
            break;
        }
    }
    BattleCamera::getSingleton()->setCameraAnimation(dq6::level::MonsterTransform::getRecord(index_)->camera, 0, 0);
    BattleCamera::getSingleton()->setCameraAnimation(dq6::level::MonsterTransform::getRecord(index_)->camera2, 0, 0);
}

void btl::BattleTransformEffect::execute()
{
    if (!enable_) {
        return;
    }
    frame_++;
    dssa_.draw();
    dssa_.execute();
    if (palette_.texture_ != NULL) {
        palette_.execute();
    }
    if (dssa_.isEnd() && !loadNext()) {
        enable_ = 0;
    }
    dq6::level::MonsterTransform* record = dq6::level::MonsterTransform::getRecord(index_);
    if (frame_ == record->effectFrame) {
        int ctrl = status::g_Monster.getMonsterStatus(0).haveStatusInfo_.drawCtrlId_;
        int index = BattleEffectManager::getSingleton()->setupEffect(record->effect);
        if (index >= 0) {
            BattleEffectManager::getSingleton()->unit_[index].setSpecialTarget(ctrl, 1);
        }
    }
    if (frame_ == record->soundFrame && record->sound != 0) {
        SoundManager::playSe(record->sound, 0);
    }
}

void btl::BattleTransformEffect::cleanup()
{
    if (texture_ != NULL) {
        texture_->freeVram();
        textureData_.cleanup();
        texture_ = NULL;
        palette_.cleanup();
        paletteData_.cleanup();
    }
}

bool btl::BattleTransformEffect::loadNext()
{
    char path[0x80];
    if (dssaData_.getAddr() != NULL) {
        dssa_.cleanup();
        dssaData_.cleanup();
    }
    dss::sprintf_s(path, sizeof(path), "data/monster/split/m%03d_%02d.dssa", id_, part_);
    if (!dss::g_File.isExist(path, dss::File::Switching)) {
        return false;
    }
    dssaData_.setup(path, 1, 1);
    dssa_.setup(dssaData_.getAddr());
    dssa_.setTexture(texture_);
    dssa_.type_ = DSSAObjectWithCamera::Near2;
    dssa_.setReverse(reverse_);
    dss::Fix32Vector3 position;
    position.vz.value = z_ << 10;
    dssa_.setPosition(position);
    part_++;
    return true;
}

bool btl::BattleTransformEffect::isEnd()
{
    return dssaData_.getAddr() == NULL;
}

static void waitLoad()
{
}

btl::BattleTransformAnimation::BattleTransformAnimation()
{
    enable_ = 0;
}

btl::BattleTransformAnimation::~BattleTransformAnimation()
{
}

void btl::BattleTransformAnimation::setup(int monster1, int monster2, int monster3, int effectId)
{
    enable_ = 1;
    monster1_ = monster1;
    monster2_ = monster2;
    monster3_ = monster3;
    effectId_ = effectId;
    frame_ = 0;
    wait_ = 0;
    count_ = 0;
    monster_ = 0;
    waitLoad();
    step_ = 0;
    DataCache::loadOption_ = 1;
    GameMonster::setupTexture(monster1_);
    DataCache::loadOption_ = 0;
}

void btl::BattleTransformAnimation::draw()
{
    switch (step_) {
    case 4:
        wait_++;
    case 2:
        frame_++;
        effect_.execute();
        break;
    }
    if (frame_ == 0x52 && monster3_ == 0xf2) {
        BattleStage::getSingleton()->stage_.m_fld.SetMapUidAlpha(0x7d00, 0, 0);
    }
}

void btl::BattleTransformAnimation::execute()
{
    switch (step_) {
    case 0: {
        status::MonsterStatus& status = status::g_Monster.getMonsterStatus(monster_);
        BattleMonsterDraw2::getSingleton().cleanup(status.haveStatusInfo_.drawCtrlId_, true);
        waitLoad();
        DataCache::loadOption_ = 1;
        int ctrl = BattleMonsterDraw2::getSingleton().setup(0, monster1_, true);
        DataCache::loadOption_ = 0;
        BattleMonsterDraw2::getSingleton().getMonster(ctrl).setNextAnimationIndex(0);
        status::g_Monster.getMonsterStatus(monster_).haveStatusInfo_.setDrawCtrlId(ctrl);
        step_ = 1;
        break;
    }
    case 1: {
        effect_.setup(effectId_, 0, 0);
        waitLoad();
        GameMonster::cleanupTexture(monster1_);
        status::MonsterStatus& status = status::g_Monster.getMonsterStatus(monster_);
        BattleMonsterDraw2::getSingleton().cleanup(status.haveStatusInfo_.drawCtrlId_, true);
        if (monster3_ == 0xf2) {
            step_ = 2;
        } else {
            step_ = 4;
        }
        waitLoad();
        break;
    }
    case 2:
        if (effect_.isEnd()) {
            effect_.cleanup();
            step_ = 3;
        }
        break;
    case 3:
        count_++;
        if (count_ == 0x5a) {
            effect_.setup(effectId_ + 1, 0, 0);
            step_ = 4;
        }
        break;
    case 4:
        if (effect_.isEnd()) {
            DataCache::loadOption_ = 1;
            GameMonster::setupTexture(monster2_);
            effect_.cleanup();
            DataCache::loadOption_ = 1;
            int ctrl = BattleMonsterDraw2::getSingleton().setup(0, monster2_, true);
            DataCache::loadOption_ = 0;
            status::g_Monster.getMonsterStatus(monster_).haveStatusInfo_.setDrawCtrlId(ctrl);
            step_ = 5;
            DataCache::loadOption_ = 0;
        }
        break;
    case 5:
        step_ = 6;
        break;
    case 6: {
        waitLoad();
        status::MonsterStatus& status = status::g_Monster.getMonsterStatus(monster_);
        BattleMonsterDraw2::getSingleton().cleanup(status.haveStatusInfo_.drawCtrlId_, true);
        status::g_Monster.del(monster_);
        waitLoad();
        status::g_Monster.initializeSortIndex();
        int index = status::g_Monster.add(0, monster3_, true);
        BattleMonsterDraw2::getSingleton().getMonster(status::g_Monster.getMonsterStatus(index).haveStatusInfo_.drawCtrlId_).startAnimation(0);
        int monsters[4] = { 0, 0, 0, 0 };
        for (int i = 0; i < 4; i++) {
            monsters[i] = 0;
        }
        int counts[4] = { 0, 0, 0, 0 };
        for (int i = 0; i < 4; i++) {
            counts[i] = 0;
        }
        monsters[0] = monster3_;
        counts[0] = 1;
        BattleMonsterDraw2::getSingleton().setupArray(monsters, counts);
        if (monster3_ == 0xf2) {
            BattleMonsterDraw2::addNoDrawParam_ = 1000;
            index = status::g_Monster.add(1, 0xf5, false);
            BattleMonsterDraw2::getSingleton().getMonster(status::g_Monster.getMonsterStatus(index).haveStatusInfo_.drawCtrlId_).startAnimation(0x25);
            index = status::g_Monster.add(2, 0xf4, false);
            BattleMonsterDraw2::getSingleton().getMonster(status::g_Monster.getMonsterStatus(index).haveStatusInfo_.drawCtrlId_).startAnimation(0x25);
        }
        step_ = 7;
        waitLoad();
        break;
    }
    case 7:
        break;
    }
}

void btl::BattleTransformAnimation::cleanup()
{
    if (enable_) {
        enable_ = 0;
        GameMonster::cleanupTexture(monster2_);
        if (!effect_.isEnd()) {
            effect_.cleanup();
        }
        waitLoad();
    }
}

bool btl::BattleTransformAnimation::isEnd()
{
    return step_ == 7;
}
