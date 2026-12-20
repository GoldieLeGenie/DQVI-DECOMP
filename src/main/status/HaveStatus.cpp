#include "main/status/HaveStatus.hpp"
#include "main/status/PlayerData.hpp"
#include "main/status/RandomVariation.hpp"
#include "main/leveldata/MonsterData.hpp"
#include "main/leveldata/CharacterInitData.hpp"
#include "main/leveldata/PlayerData2.hpp"
#include "main/leveldata/PlayerData3.hpp"
#include "main/leveldata/PlayerData4.hpp"
#include "main/leveldata/PlayerData5.hpp"
#include "main/leveldata/PlayerData6.hpp"
#include "main/leveldata/PlayerData7.hpp"
#include "main/leveldata/PlayerData8.hpp"
#include "main/leveldata/PlayerData9.hpp"
#include "main/leveldata/PlayerData10.hpp"
#include "main/leveldata/PlayerData11.hpp"
#include "main/leveldata/PlayerData12.hpp"
#include "main/leveldata/PlayerData13.hpp"
#include "main/leveldata/PlayerData14.hpp"
#include "main/leveldata/PlayerData15.hpp"
#include "main/leveldata/PlayerData16.hpp"
#include "main/dss/RandomGenerator.hpp"

inline dq6::level::MonsterData* dq6::level::MonsterData::getRecord(int index)
{
    return (MonsterData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::CharacterInitData* dq6::level::CharacterInitData::getRecord(int index)
{
    return (CharacterInitData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline status::PlayerData& status::PlayerDataAll::getPlayerData(int index)
{
    return playerData_[index];
}

// v kept within 0..max
static inline int clampValue(int v, int max)
{
    if (v <= 0) {
        v = 0;
    }
    if (v >= max) {
        v = max;
    }
    return v;
}

// v kept within lo..hi
static inline unsigned int clampUnsigned(unsigned int v, unsigned int lo, unsigned int hi)
{
    v = (v > lo) ? v : lo;
    return (v < hi) ? v : hi;
}

// a level's gain of a stat, varied by -25..+25 percent
static inline unsigned short levelupGain(unsigned short value)
{
    return (unsigned int)(unsigned short)((unsigned short)status::getRandomVariation((unsigned short)(value * 100), 25, 25) + 50) / 100;
}

status::BaseStatus status::HaveStatus::diffStatus_;

THUMB status::HaveStatus::HaveStatus()
{
}

THUMB status::HaveStatus::~HaveStatus()
{
}

THUMB void status::HaveStatus::setup(unsigned short index, int flag)
{
    if (flag == true) {
        setupPlayer(index);
    } else {
        setupMonster(index, true);
    }
}

THUMB void status::HaveStatus::setupPlayer(unsigned short index)
{
    PlayerData& playerData = PlayerDataAll::getPlayerData(index);

    playerIndex_ = index;
    playerKindIndex_ = playerData.kindIndex_;
    BaseStatus& base = playerData.baseStatus_;
    baseStatus_.strength_ = base.strength_;
    baseStatus_.agility_ = base.agility_;
    baseStatus_.protection_ = base.protection_;
    baseStatus_.wisdom_ = base.wisdom_;
    baseStatus_.cool_ = base.cool_;
    baseStatus_.hp_ = base.hp_;
    baseStatus_.hpMax_ = base.hpMax_;
    baseStatus_.hpMaxOrg_ = base.hpMaxOrg_;
    baseStatus_.mp_ = base.mp_;
    baseStatus_.mpMax_ = base.mpMax_;
    baseStatus_.mpMaxOrg_ = base.mpMaxOrg_;
    baseStatus_.exp_ = (short)playerData.nextLevelExp_;
    charaIndex_ = playerData.getCgIndex();
    monsterIndex_ = playerData.getActionMonsterIndex();
    iconIndex_ = playerData.getIconIndex();
    equipAttrIndex_ = playerData.getEquipAttrIndex();
    exp_ = playerData.baseStatus_.exp_;
    level_ = playerData.baseStatus_.level_;
    levelMax_ = playerData.getLevelMax();
    jobId_ = playerData.getJob();
    monsterId_ = playerData.getMonsterIndex();
    sexId_ = playerData.getSexId();
    command_ = playerData.command_;
    actionCursorIndex_ = playerData.actionCursorIndex_;

    if (level_ < levelMax_) {
        baseStatus_.exp_ = getLevelupData(playerKindIndex_, level_ + 1)->exp;
    }
    setPlayerType();

    if (playerType_ == TYPE_NOBATTLENPC) {
        baseStatus_.hp_ = 10;
        baseStatus_.hpMax_ = 10;
    }
}

THUMB void status::HaveStatus::setupMonster(unsigned short index, bool flag)
{
    dq6::level::MonsterData* monsterData = dq6::level::MonsterData::getRecord(index);

    baseStatus_.strength_ = monsterData->attack;
    baseStatus_.agility_ = monsterData->agility;
    baseStatus_.protection_ = monsterData->defence;
    baseStatus_.wisdom_ = 0;
    baseStatus_.cool_ = 0;
    baseStatus_.hp_ = monsterData->HP;
    baseStatus_.hpMax_ = monsterData->HP;
    baseStatus_.mp_ = monsterData->MP;
    baseStatus_.mpMax_ = monsterData->MP;
    if (baseStatus_.mpMax_ == 0xff) {
        baseStatus_.mp_ = BaseStatus::MP_INFINITE;
        baseStatus_.mpMax_ = BaseStatus::MP_INFINITE;
    }

    if (flag) {
        playerIndex_ = index;
        playerKindIndex_ = index;
        charaIndex_ = 0;
        iconIndex_ = 0;
        level_ = monsterData->level;
        exp_ = monsterData->exp;
        gold_ = monsterData->money;
        playerType_ = TYPE_MONSTER;
        isPlayer_ = 0;
        isBattleNpc_ = 0;
        isNoBattleNpc_ = 0;
        isSpecialNpc_ = 0;
        isMonster_ = 0;
    }
}

THUMB void status::HaveStatus::cleanup()
{
    if (playerType_ != TYPE_MONSTER) {
        cleanupPlayer();
    }
}

THUMB void status::HaveStatus::cleanupPlayer()
{
    PlayerData& playerData = PlayerDataAll::getPlayerData(playerIndex_);

    playerData.baseStatus_.setStrength(baseStatus_.strength_);
    playerData.baseStatus_.setAgility(baseStatus_.agility_);
    playerData.baseStatus_.setProtection(baseStatus_.protection_);
    playerData.baseStatus_.setWisdom(baseStatus_.wisdom_);
    playerData.baseStatus_.setCool(baseStatus_.cool_);
    playerData.baseStatus_.setHp(baseStatus_.hp_);
    playerData.baseStatus_.setHpMax(baseStatus_.hpMax_);
    playerData.baseStatus_.setHpMaxOrg(baseStatus_.hpMaxOrg_);
    playerData.baseStatus_.setMp(baseStatus_.mp_);
    playerData.baseStatus_.setMpMax(baseStatus_.mpMax_);
    playerData.baseStatus_.setMpMaxOrg(baseStatus_.mpMaxOrg_);
    playerData.baseStatus_.exp_ = exp_;
    playerData.baseStatus_.level_ = level_;
    playerData.command_ = command_;
    playerData.actionCursorIndex_ = actionCursorIndex_;
}

THUMB void status::HaveStatus::setPlayerType()
{
    PlayerData& playerData = PlayerDataAll::getPlayerData(playerIndex_);

    switch (playerData.getCharacterKind()) {
        case 1:
            playerType_ = TYPE_HERO;
            break;
        case 2:
            playerType_ = TYPE_FRIEND;
            break;
        case 3:
            playerType_ = TYPE_BATTLENPC;
            break;
        case 4:
            playerType_ = TYPE_NOBATTLENPC;
            break;
        case 5:
            playerType_ = TYPE_FRIENDMONSTER;
            break;
        case 6:
            playerType_ = TYPE_CALLBACKMONSTER;
            break;
    }
}

THUMB bool status::HaveStatus::isLevelup()
{
    if (!isPlayer()) {
        return false;
    }
    if (level_ == levelMax_) {
        return false;
    }
    if (exp_ >= baseStatus_.exp_) {
        return true;
    }
    return false;
}

THUMB void status::HaveStatus::debugLevelup(int level)
{
    if (levelMax_ == 0) {
        return;
    }
    if (level >= levelMax_) {
        level = levelMax_;
    }

    dq6::level::PlayerData1 levelData = *getLevelupData(playerKindIndex_, level);
    baseStatus_.strength_ = levelData.strength;
    baseStatus_.agility_ = levelData.agility;
    baseStatus_.protection_ = levelData.vitality;
    baseStatus_.wisdom_ = levelData.intelligence;
    baseStatus_.cool_ = levelData.cool;
    baseStatus_.hp_ = levelData.HP;
    baseStatus_.hpMax_ = levelData.HP;
    baseStatus_.mp_ = levelData.MP;
    baseStatus_.mpMax_ = levelData.MP;
    baseStatus_.hpMaxOrg_ = baseStatus_.hpMax_;
    baseStatus_.mpMaxOrg_ = baseStatus_.mpMax_;
    level_ = level;
    exp_ = levelData.exp;

    if (level < levelMax_) {
        dq6::level::PlayerData1 nextData = *getLevelupData(playerKindIndex_, level + 1);
        baseStatus_.exp_ = nextData.exp;
    } else {
        baseStatus_.exp_ = levelData.exp;
    }
}

THUMB void status::HaveStatus::levelup(bool flag)
{
    if (level_ >= levelMax_) {
        return;
    }

    level_++;
    if (flag) {
        exp_ = baseStatus_.exp_;
    }

    BaseStatus gain;
    dq6::level::PlayerData1 prevData = *getLevelupData(playerKindIndex_, level_ - 1);
    dq6::level::PlayerData1 levelData = *getLevelupData(playerKindIndex_, level_);

    unsigned short nextStrength = levelData.strength;
    gain.strength_ = nextStrength - prevData.strength;
    unsigned short nextAgility = levelData.agility;
    gain.agility_ = nextAgility - prevData.agility;
    unsigned short nextProtection = levelData.vitality;
    gain.protection_ = nextProtection - prevData.vitality;
    unsigned short nextWisdom = levelData.intelligence;
    gain.wisdom_ = nextWisdom - prevData.intelligence;
    unsigned char nextCool = levelData.cool;
    gain.cool_ = nextCool - prevData.cool;
    unsigned short nextHpMax = levelData.HP;
    gain.hpMaxOrg_ = nextHpMax - prevData.HP;
    unsigned short nextMpMax = levelData.MP;
    gain.mpMaxOrg_ = nextMpMax - prevData.MP;

    short strength = nextStrength;
    short agility = nextAgility;
    short protection = nextProtection;
    short wisdom = nextWisdom;
    short hpMax = nextHpMax;
    short mpMax = nextMpMax;
    short cool = nextCool;

    if (level_ < levelMax_) {
        dq6::level::PlayerData1 nextData = *getLevelupData(playerKindIndex_, level_ + 1);
        baseStatus_.exp_ = nextData.exp;
    }

    unsigned short value;
    diffStatus_.strength_ = levelupGain(gain.strength_);
    gain.strength_ = baseStatus_.strength_;
    value = clampUnsigned(levelupAjustSpecial(baseStatus_.strength_, diffStatus_.strength_, strength), 0, BaseStatus::PARAM_MAX);
    baseStatus_.strength_ = value;
    diffStatus_.strength_ = baseStatus_.strength_ - gain.strength_;

    diffStatus_.agility_ = levelupGain(gain.agility_);
    gain.agility_ = baseStatus_.agility_;
    value = clampUnsigned(levelupAjust(baseStatus_.agility_, diffStatus_.agility_, agility), 0, BaseStatus::PARAM_MAX);
    baseStatus_.agility_ = value;
    diffStatus_.agility_ = baseStatus_.agility_ - gain.agility_;

    diffStatus_.protection_ = levelupGain(gain.protection_);
    gain.protection_ = baseStatus_.protection_;
    value = clampUnsigned(levelupAjust(baseStatus_.protection_, diffStatus_.protection_, protection), 0, BaseStatus::PARAM_MAX);
    baseStatus_.protection_ = value;
    diffStatus_.protection_ = baseStatus_.protection_ - gain.protection_;

    diffStatus_.wisdom_ = levelupGain(gain.wisdom_);
    gain.wisdom_ = baseStatus_.wisdom_;
    value = clampUnsigned(levelupAjust(baseStatus_.wisdom_, diffStatus_.wisdom_, wisdom), 0, BaseStatus::PARAM_MAX);
    baseStatus_.wisdom_ = value;
    diffStatus_.wisdom_ = baseStatus_.wisdom_ - gain.wisdom_;

    diffStatus_.cool_ = levelupGain(gain.cool_);
    gain.cool_ = baseStatus_.cool_;
    value = clampUnsigned(levelupAjust(baseStatus_.cool_, diffStatus_.cool_, cool), 0, BaseStatus::PARAM_MAX);
    baseStatus_.cool_ = value;
    diffStatus_.cool_ = baseStatus_.cool_ - gain.cool_;

    diffStatus_.hpMaxOrg_ = levelupGain(gain.hpMaxOrg_);
    gain.hpMaxOrg_ = baseStatus_.hpMaxOrg_;
    value = clampUnsigned(levelupAjustSpecial(baseStatus_.hpMaxOrg_, diffStatus_.hpMaxOrg_, hpMax), 0, BaseStatus::HP_MAX);
    baseStatus_.hpMaxOrg_ = value;
    diffStatus_.hpMax_ = baseStatus_.hpMaxOrg_ - gain.hpMaxOrg_;

    diffStatus_.mpMaxOrg_ = levelupGain(gain.mpMaxOrg_);
    gain.mpMaxOrg_ = baseStatus_.mpMaxOrg_;
    value = clampUnsigned(levelupAjust(baseStatus_.mpMaxOrg_, diffStatus_.mpMaxOrg_, mpMax), 0, BaseStatus::HP_MAX);
    baseStatus_.mpMaxOrg_ = value;
    diffStatus_.mpMax_ = baseStatus_.mpMaxOrg_ - gain.mpMaxOrg_;

    if (flag) {
        baseStatus_.hp_ = baseStatus_.hpMax_;
        baseStatus_.mp_ = baseStatus_.mpMax_;
    }
}

THUMB unsigned short status::HaveStatus::levelupAjust(unsigned short value, unsigned short diff, unsigned short normal)
{
    unsigned short upper = normal * 150 / 100;
    unsigned short lower = normal * 75 / 100;
    if (value > upper) {
        return value + DssRand::rand(2);
    }
    if (value + diff > upper) {
        return value + DssRand::rand(2);
    }
    if (value + diff < lower) {
        return lower;
    }
    return value + diff;
}

THUMB unsigned short status::HaveStatus::levelupAjustSpecial(unsigned short value, unsigned short diff, unsigned short normal)
{
    unsigned short upper = normal * 130 / 100 + 15;
    unsigned short upperMax = normal + 60;
    if (upper >= upperMax) {
        upper = upperMax;
    }
    short lower = normal * 86 / 100;
    short lowerMin = normal - 30;
    if (lower <= lowerMin) {
        lower = lowerMin;
    }
    unsigned short low = lower;
    if (value > upper) {
        return value + DssRand::rand(2);
    }
    if (value + diff > upper) {
        return value + DssRand::rand(2);
    }
    if (value + diff < low) {
        return low;
    }
    return value + diff;
}

THUMB void status::HaveStatus::setCharaIndex(int index)
{
    charaIndex_ = index;
}

THUMB int status::HaveStatus::getCharaIndex() const
{
    return charaIndex_;
}

THUMB int status::HaveStatus::getIconIndex() const
{
    return iconIndex_;
}

THUMB void status::HaveStatus::addExp(int exp)
{
    if (exp_ == -1) {
        return;
    }
    exp_ += exp;
    exp_ = clampValue(exp_, EXP_MAX);
}

THUMB void status::HaveStatus::setExp(int exp)
{
    if (exp_ == -1) {
        return;
    }
    exp_ = exp;
    exp_ = clampValue(exp_, EXP_MAX);
}

THUMB int status::HaveStatus::getLevelupExp() const
{
    return baseStatus_.exp_ - exp_;
}

THUMB Sex status::HaveStatus::getSex() const
{
    if (sexId_ == 0x10f) {
        return SEX_MALE;
    }
    if (sexId_ == 0x110) {
        return SEX_FEMALE;
    }
    return SEX_NONE;
}

THUMB unsigned short status::HaveStatus::getCareer1() const
{
    return dq6::level::CharacterInitData::getRecord(playerIndex_)->career1;
}

THUMB unsigned short status::HaveStatus::getCareer2() const
{
    return dq6::level::CharacterInitData::getRecord(playerIndex_)->career2;
}

THUMB void status::HaveStatus::addStrength(short value)
{
    baseStatus_.addStrength(value);
}

THUMB short status::HaveStatus::getAgility() const
{
    short agility = baseStatus_.agility_;
    if (agility <= 0) {
        agility = 0;
    }
    if (agility >= BaseStatus::PARAM_MAX) {
        agility = BaseStatus::PARAM_MAX;
    }
    return agility;
}

THUMB void status::HaveStatus::addAgility(short value)
{
    baseStatus_.addAgility(value);
}

THUMB void status::HaveStatus::addProtection(short value)
{
    baseStatus_.addProtection(value);
}

THUMB short status::HaveStatus::getWisdom() const
{
    short wisdom = baseStatus_.wisdom_;
    if (wisdom <= 0) {
        wisdom = 0;
    }
    if (wisdom >= BaseStatus::PARAM_MAX) {
        wisdom = BaseStatus::PARAM_MAX;
    }
    return wisdom;
}

THUMB void status::HaveStatus::addWisdom(short value)
{
    baseStatus_.addWisdom(value);
}

THUMB void status::HaveStatus::addCool(short value)
{
    short cool = baseStatus_.cool_ + value;
    if (cool <= 0) {
        cool = 0;
    }
    if (cool >= BaseStatus::PARAM_MAX) {
        cool = BaseStatus::PARAM_MAX;
    }
    baseStatus_.cool_ = cool;
}

THUMB short status::HaveStatus::getCool() const
{
    short cool = baseStatus_.cool_;
    if (cool <= 0) {
        cool = 0;
    }
    if (cool >= BaseStatus::PARAM_MAX) {
        cool = BaseStatus::PARAM_MAX;
    }
    return cool;
}

THUMB void status::HaveStatus::setHp(short hp)
{
    short hpMax = baseStatus_.hpMax_;
    if (hp <= 0) {
        hp = 0;
    }
    if (hp >= hpMax) {
        hp = hpMax;
    }
    baseStatus_.hp_ = hp;
}

THUMB short status::HaveStatus::getHp() const
{
    return baseStatus_.hp_;
}

THUMB void status::HaveStatus::setHpMax(short hpMax)
{
    baseStatus_.setHpMax(hpMax);
    short max = baseStatus_.hpMax_;
    short hp = baseStatus_.hp_;
    if (hp <= 1) {
        hp = 1;
    }
    if (hp >= max) {
        hp = max;
    }
    baseStatus_.hp_ = hp;
}

THUMB short status::HaveStatus::getHpMax() const
{
    return baseStatus_.hpMax_;
}

THUMB short status::HaveStatus::getHpMaxOrg() const
{
    short hpMax = baseStatus_.hpMaxOrg_;
    if (hpMax <= 0) {
        hpMax = 0;
    }
    if (hpMax >= BaseStatus::HP_MAX) {
        hpMax = BaseStatus::HP_MAX;
    }
    return hpMax;
}

THUMB void status::HaveStatus::addHpMaxOrg(short value)
{
    baseStatus_.addHpMaxOrg(value);
}

THUMB void status::HaveStatus::addHpMax(short value)
{
    baseStatus_.addHpMax(value);
}

THUMB void status::HaveStatus::setMp(short mp)
{
    short mpMax = baseStatus_.mpMax_;
    if (mp <= 0) {
        mp = 0;
    }
    if (mp >= mpMax) {
        mp = mpMax;
    }
    baseStatus_.mp_ = mp;
}

THUMB short status::HaveStatus::getMp() const
{
    return baseStatus_.mp_;
}

THUMB void status::HaveStatus::setMpMax(short mpMax)
{
    baseStatus_.setMpMax(mpMax);
    short max = baseStatus_.mpMax_;
    short mp = baseStatus_.mp_;
    if (mp <= 0) {
        mp = 0;
    }
    if (mp >= max) {
        mp = max;
    }
    baseStatus_.mp_ = mp;
}

THUMB short status::HaveStatus::getMpMax() const
{
    return baseStatus_.mpMax_;
}

THUMB short status::HaveStatus::getMpMaxOrg() const
{
    short mpMax = baseStatus_.mpMaxOrg_;
    if (mpMax <= 0) {
        mpMax = 0;
    }
    if (mpMax >= BaseStatus::HP_MAX) {
        mpMax = BaseStatus::HP_MAX;
    }
    return mpMax;
}

THUMB void status::HaveStatus::addMpMax(short value)
{
    baseStatus_.addMpMax(value);
}

THUMB void status::HaveStatus::addMpMaxOrg(short value)
{
    baseStatus_.addMpMaxOrg(value);
}

THUMB void status::HaveStatus::addBaseHp(short value)
{
    baseStatus_.hp_ += value;
    short hp = baseStatus_.hp_;
    short hpMax = baseStatus_.hpMax_;
    if (hp <= 0) {
        hp = 0;
    }
    if (hp >= hpMax) {
        hp = hpMax;
    }
    baseStatus_.hp_ = hp;
}

THUMB void status::HaveStatus::addBaseMp(short value)
{
    short mp = baseStatus_.mp_;
    if (mp == BaseStatus::MP_INFINITE) {
        return;
    }
    baseStatus_.mp_ = clampValue((short)(mp + value), baseStatus_.mpMax_);
}

THUMB dq6::level::PlayerData1* status::HaveStatus::getLevelupData(int playerKindIndex, int level)
{
    switch (playerKindIndex) {
        case 1:
            return dq6::level::PlayerData1::getRecord(level);
        case 2:
            return (dq6::level::PlayerData1*)dq6::level::PlayerData2::getRecord(level);
        case 3:
            return (dq6::level::PlayerData1*)dq6::level::PlayerData3::getRecord(level);
        case 4:
            return (dq6::level::PlayerData1*)dq6::level::PlayerData4::getRecord(level);
        case 5:
            return (dq6::level::PlayerData1*)dq6::level::PlayerData5::getRecord(level);
        case 6:
            return (dq6::level::PlayerData1*)dq6::level::PlayerData6::getRecord(level);
        case 7:
            return (dq6::level::PlayerData1*)dq6::level::PlayerData7::getRecord(level);
        case 8:
            return (dq6::level::PlayerData1*)dq6::level::PlayerData8::getRecord(level);
        case 9:
            return (dq6::level::PlayerData1*)dq6::level::PlayerData9::getRecord(level);
        case 23:
            return (dq6::level::PlayerData1*)dq6::level::PlayerData10::getRecord(level);
        case 24:
            return (dq6::level::PlayerData1*)dq6::level::PlayerData11::getRecord(level);
        case 25:
            return (dq6::level::PlayerData1*)dq6::level::PlayerData12::getRecord(level);
        case 26:
            return (dq6::level::PlayerData1*)dq6::level::PlayerData13::getRecord(level);
        case 27:
            return (dq6::level::PlayerData1*)dq6::level::PlayerData14::getRecord(level);
        case 28:
            return (dq6::level::PlayerData1*)dq6::level::PlayerData15::getRecord(level);
        case 29:
            return (dq6::level::PlayerData1*)dq6::level::PlayerData16::getRecord(level);
    }
    return dq6::level::PlayerData1::getRecord(level);
}
