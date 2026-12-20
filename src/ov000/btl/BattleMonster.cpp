#pragma ipa file
#include "ov000/btl/BattleMonster.hpp"
#include "ov000/btl/BattleCamera.hpp"
#include "ov000/btl/MonsterAnimInfo.hpp"
#include "main/data/FileLoader.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/leveldata/MonsterAnim.hpp"
#include "main/sound/SoundManager.hpp"

#pragma thumb on

inline PaletteAnimationObject::PaletteAnimationObject() : texture_(0) {}
inline dq6::level::MonsterAnim* dq6::level::MonsterAnim::getRecord(int index) { return (MonsterAnim*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
inline unsigned char dq6::level::MonsterAnim::getAnimfile() { return animfile; }
inline void DSSACharacter::setTransOfEnd() { flag_.set(0x20); }
inline void DSSACharacter::setNextAnimationIndex(int index)
{
    firstAnimationIndex_ = index;
    nextAnimationIndex_ = index;
}

// DQ VI: suffixes of the palette animations (data/pam/m%03d_%s.pam) and of the boss animations
static const char* s_animName[17] = {
    "tai", "at", "at2", "at3", "br", "dk", "na", "ju", "fo", "s1", "s2", "s3", "s4", "tu", "g1", "g2", "g3",
};

static char s_bossAnimPath[0x80];

btl::BattleMonster::BattleMonster() : monsterGroup_(0), monsterIndex_(-1)
{
    flag_.clear();
}

void btl::BattleMonster::setup(int monsterGroup, int monsterIndex)
{
    flag_.clear();
    monsterGroup_ = monsterGroup;
    monsterIndex_ = monsterIndex;
    monsterDraw_.setup(monsterIndex_);
    monsterDraw_.setCurrentFrame(0, DssRand::rand(30));
    screenPosition_ = 0;
    screenWidth_ = 0;
    flag_.set(FLAG_ENABLE);
    monsterDraw_.setCameraType(DSSAObjectWithCamera::Near2);
    setNextAnimationIndex(0);
    setupBossAnimation();
    if ((unsigned int)(monsterIndex_ - 0xf2) <= 3) {
        GameMonster::setupTexture(monsterIndex_);
        GameMonster::setupAnimation(monsterIndex_);
    }
}

void btl::BattleMonster::cleanup()
{
    CharacterPalette* palette = &monsterDraw_.palette_;
    if (palette->enable_) {
        paletteAnimation_.cleanup();
        palette->enable_ = 0;
        dataObject_.cleanup();
    }
    monsterIndex_ = -1;
    monsterDraw_.cleanup();
    screenPosition_ = 0;
    screenWidth_ = 0;
    flag_.clear();
}

void btl::BattleMonster::setPosition(const dss::Fix32Vector3& position)
{
    monsterDraw_.setPosition(position);
}

void btl::BattleMonster::draw()
{
    CharacterPalette* palette = &monsterDraw_.palette_;
    if (palette->enable_) {
        if (!flag_.check(FLAG_PALETTE_LOOP)) {
            paletteAnimation_.executeOnceAt(palette->address_, palette->size_);
            if (paletteAnimation_.isEnd()) {
                palette->enable_ = 0;
                dataObject_.cleanup();
            }
        } else if (!paletteAnimation_.isEnd()) {
            paletteAnimation_.executeOnceAt(palette->address_, palette->size_);
        }
    }
    if (monsterDraw_.currentAnimationIndex_ != 0 && flag_.check(FLAG_FRONT)) {
        dss::Fix32Vector3 pos = *monsterDraw_.getPosition();
        pos.vz.value += 0x400;
        monsterDraw_.setPosition(pos);
        monsterDraw_.draw();
        pos.vz.value -= 0x400;
        monsterDraw_.setPosition(pos);
    } else {
        flag_.remove(FLAG_FRONT);
        monsterDraw_.draw();
    }
}

void btl::BattleMonster::startAnimation(int actionIndex, int animIndex)
{
    if (actionIndex == 0xe1 || actionIndex == 0x199) {
        animIndex = 0x1f;
    }
    if (actionIndex == 0x191) {
        startAnimation(1);
        return;
    }
    if (actionIndex == 0x47 || actionIndex == 0x48 || actionIndex == 0x4e) {
        startAnimation(0xe);
        monsterDraw_.setNextAnimationIndex(0xf);
        return;
    }
    if (actionIndex == 0x4c) {
        if (isDefenceEnd()) {
            setDefenceEnd(false);
            startAnimation(0xd);
            return;
        }
        startAnimation(0xe);
        monsterDraw_.setNextAnimationIndex(0xf);
        return;
    }
    if (actionIndex == 0x3a || actionIndex == 0x58) {
        monsterDraw_.setTransOfEnd();
    }
    if (animIndex == 0x22) {
        startAnimation(0x22);
    } else if (animIndex == 0x23) {
        startAnimation(0x23);
    } else if (animIndex == 0x20) {
        startAnimation(0x20);
    } else if (animIndex == 0x1f) {
        if (actionIndex == 0xe1 || actionIndex == 0xe2 || actionIndex == 0x199) {
            startAnimation(0x1f);
        }
        if (actionIndex == 0) {
            startAnimation(0x1f);
        }
    } else {
        int anim = getMonsterAnimIndex(monsterIndex_, actionIndex, animIndex);
        int animNo;
        SoundManager::playSe(dq6::level::MonsterAnim::getRecord(anim)->sound, 0);
        if (anim < 0) {
            animNo = 0x1e;
        } else {
            setCameraAnimation(anim);
            animNo = dq6::level::MonsterAnim::getRecord(anim)->getAnimfile();
        }
        startAnimation(animNo);
        setPaletteAnim(anim);
    }
}

void btl::BattleMonster::startMosyasAnimation(int monsterId, int actionId)
{
    int anim = getMonsterAnimIndex(monsterId, actionId);
    int animNo;
    SoundManager::playSe(dq6::level::MonsterAnim::getRecord(anim)->sound, 0);
    if (anim < 0) {
        animNo = 0x1e;
    } else {
        setCameraAnimation(anim);
        animNo = dq6::level::MonsterAnim::getRecord(anim)->getAnimfile();
    }
    startAnimation(animNo);
    setPaletteAnim(anim);
}

void btl::BattleMonster::setCameraAnimation(int index)
{
    dq6::level::MonsterAnim* anim = dq6::level::MonsterAnim::getRecord(index);
    BattleCamera::getSingleton()->setCameraAnimation(anim->camera, anim->camera2, anim->wait);
}

void btl::BattleMonster::startAnimation(int animIndex)
{
    setBossAnimation(animIndex);
    monsterDraw_.start(animIndex, false);
}

void btl::BattleMonster::startAnimationWithLoop(int animIndex, int flag)
{
    monsterDraw_.start(animIndex, flag);
}

void btl::BattleMonster::startAnimationCommon(int index, int nullIndex, int delay, int keep)
{
    if (keep == 0) {
        monsterDraw_.startCommon(index, nullIndex, delay, 0);
    } else {
        monsterDraw_.startCommon(index, nullIndex, delay, 1);
    }
}

void btl::BattleMonster::startDefenceEndAnimation()
{
    if ((unsigned int)(monsterDraw_.currentAnimationIndex_ - 0xe) <= 1) {
        startAnimation(0x10);
        setNextAnimationIndex(0);
    }
}

bool btl::BattleMonster::isKingSlime()
{
    if (monsterIndex_ == 0x84) {
        return true;
    }
    if (monsterIndex_ == 0xa9) {
        return true;
    }
    return false;
}

bool btl::BattleMonster::startGattai()
{
    if (isKingSlime() && monsterDraw_.currentAnimationIndex_ != 9) {
        monsterDraw_.start(9, false);
        dss::Fix32Vector3 pos(0, 0, 0);
        monsterDraw_.setPosition(pos);
        return true;
    }
    return false;
}

void btl::BattleMonster::disappearGattaiSlime()
{
    if (isKingSlime()) {
        monsterDraw_.start(0x26, true);
    }
}

bool btl::BattleMonster::isAppearKingSlime2()
{
    if (isKingSlime() && monsterDraw_.currentAnimationIndex_ == 9 && monsterDraw_.getCurrentFrame() == monsterDraw_.getMaxFrame() - 1) {
        return true;
    }
    return false;
}

void btl::BattleMonster::setPaletteAnim(int index)
{
    CharacterPalette* palette = &monsterDraw_.palette_;
    if (palette->enable_) {
        paletteAnimation_.cleanup();
        dataObject_.cleanup();
        palette->enable_ = 0;
    }
    int pam = dq6::level::MonsterAnim::getRecord(index)->paletteAnim;
    if (pam != 0) {
        char filename[128];
        dss::sprintf_s(filename, sizeof(filename), "data/pam/m%03d_%s.pam", monsterIndex_, s_animName[pam]);
        if (dss::g_File.isExist(filename, dss::File::Switching)) {
            dataObject_.setup(filename, 1, 0);
            palette->enable_ = 1;
            paletteAnimation_.anim_.setup(dataObject_.getAddr());
            paletteAnimation_.startAt(palette->address_, palette->size_);
            flag_.remove(FLAG_PALETTE_LOOP);
        }
    }
}

void btl::BattleMonster::setPaletteAstoron(int flag)
{
    CharacterPalette* palette = &monsterDraw_.palette_;
    if (palette->enable_) {
        paletteAnimation_.cleanup();
        dataObject_.cleanup();
        palette->enable_ = 0;
    }
    char filename[128];
    if (flag) {
        monsterDraw_.setPause(1);
        dss::sprintf_s(filename, sizeof(filename), "data/pam/m%03d_s.pam", monsterIndex_);
    } else {
        monsterDraw_.setPause(0);
        dss::sprintf_s(filename, sizeof(filename), "data/pam/m%03d_l.pam", monsterIndex_);
    }
    if (dss::g_File.isExist(filename, dss::File::Switching)) {
        dataObject_.setup(filename, 1, 0);
        palette->enable_ = 1;
        paletteAnimation_.anim_.setup(dataObject_.getAddr());
        paletteAnimation_.startAt(palette->address_, palette->size_);
        flag_.set(FLAG_PALETTE_LOOP);
    }
}

void btl::BattleMonster::setTransOfEnd()
{
    monsterDraw_.setTransOfEnd();
}

void btl::BattleMonster::setNextAnimationIndex(int index)
{
    monsterDraw_.setNextAnimationIndex(index);
}

void btl::BattleMonster::setupBossAnimation()
{
    if (isBossMonster()) {
        monsterDraw_.reloadEnable_ = 1;
    } else {
        monsterDraw_.reloadEnable_ = 0;
    }
}

bool btl::BattleMonster::isBossMonster()
{
    if (monsterIndex_ == 0xf0) {
        return true;
    }
    if (monsterIndex_ == 0xf1) {
        return true;
    }
    if (monsterIndex_ == 0xf2) {
        return true;
    }
    if (monsterIndex_ == 0xf3) {
        return true;
    }
    return false;
}

void btl::BattleMonster::setBossAnimation(int animIndex)
{
    if (animIndex < 0x11 && isBossMonster()) {
        dss::sprintf_s(s_bossAnimPath, sizeof(s_bossAnimPath), "DATA/MONSTER/BOSS/m%03d_%s.dssa.lz", monsterIndex_, s_animName[animIndex]);
        monsterDraw_.reloadPath_ = s_bossAnimPath;
    }
}

void btl::BattleMonster::setDefenceEnd(bool flag)
{
    if (flag) {
        flag_.set(FLAG_DEFENCE_END);
    } else {
        flag_.remove(FLAG_DEFENCE_END);
    }
}

bool btl::BattleMonster::isDefenceEnd()
{
    if (flag_.check(FLAG_DEFENCE_END)) {
        return true;
    }
    return false;
}
