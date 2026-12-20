#include "main/status/HaveStatusInfo.hpp"
#include "main/status/UseItem.hpp"
#include "main/status/ExtraAction.hpp"
#include "main/leveldata/ActionParam.hpp"
#include "main/leveldata/PlayerJob.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/dss/RandomGenerator.hpp"


#pragma always_inline off

inline dq6::level::ActionParam* dq6::level::ActionParam::getRecord(int index)
{
    return (ActionParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline char dq6::level::ActionParam::getMosyasu()
{
    return (byte_4B & 0x4) >> 2;
}

inline dq6::level::PlayerJob* dq6::level::PlayerJob::getRecord(int index)
{
    return (PlayerJob*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline char dq6::level::PlayerJob::getProtectionBonus()
{
    return byte_34 & 0x1;
}

inline char dq6::level::PlayerJob::getWisdomBonus()
{
    return (byte_34 & 0x2) >> 1;
}

inline char dq6::level::PlayerJob::getCoolBonus()
{
    return (byte_35 & 0x78) >> 3;
}

inline short status::HaveEquipment::getStrength() const
{
    return strength_;
}

inline short status::HaveEquipment::getAgility() const
{
    return agility_;
}

inline short status::HaveEquipment::getProtection() const
{
    return protection_;
}

inline short status::HaveEquipment::getWisdom() const
{
    return wisdom_;
}

inline short status::HaveEquipment::getCool() const
{
    return cool_;
}

inline short status::HaveEquipment::getAttack() const
{
    return attack_;
}

inline short status::HaveEquipment::getDefence() const
{
    return defence_;
}

inline DQ6_PLAYER_JOB status::HaveJob::getJob() const
{
    return job_;
}

inline bool status::HaveStatus::isFriendMonster() const
{
    return playerType_ == TYPE_FRIENDMONSTER;
}

inline unsigned short status::HaveStatus::getMonsterIndex() const
{
    return monsterIndex_;
}

inline int status::HaveStatus::getMonsterKind() const
{
    return monsterId_;
}

inline short status::HaveStatus::getStrength() const
{
    return baseStatus_.strength_;
}

inline short status::HaveStatus::getProtection() const
{
    return baseStatus_.protection_;
}

inline int status::HaveStatus::getExp() const
{
    return exp_;
}

inline int status::HaveStatus::getGold() const
{
    return gold_;
}

inline int status::HaveStatus::getLevel() const
{
    return level_;
}

inline int status::HaveStatus::getLevelMax() const
{
    return levelMax_;
}

inline short status::HaveStatusInfo::getDefenceAdd() const
{
    return defenceAdd2_;
}

int status::HaveStatusInfo::debugMosyasAction_;
int status::HaveStatusInfo::apathy_;
status::HaveItem status::HaveStatusInfo::changeHaveItem_;

THUMB void status::HaveStatusInfo::initialize()
{
    apathy_ = 0;
}

THUMB status::HaveStatusInfo::HaveStatusInfo()
    : noDamage_(0), allEquipment_(0), unused_70(0), unused_72(0), defenceAdd2_(0), agilityChange_(0)
{
}

THUMB status::HaveStatusInfo::~HaveStatusInfo()
{
}

THUMB void status::HaveStatusInfo::setup(int index, bool flag)
{
    index_ = index;
    effectValue_ = 0;
    effectValueMax_ = 0;
    effectValueMin_ = 0;
    effectValueTotal_ = 0;
    effectValue2_ = 0;
    effectValue2Total_ = 0;
    battleFlag_.clear();
    roundFlag_.clear();
    actorFlag_.clear();
    actionFlag_.clear();
    targetFlag_.clear();
    mosyasCount_ = 0;
    if (flag) {
        characterType_ = PLAYER;
        haveStatus_.setup(index_, true);
        haveItem_.setup(index_);
        haveAction_.setup(index_, 1);
        haveEquipment_.setup(&haveItem_);
        haveJob_.setup(index_);
        setupActionDefence();
        statusChange_.restore(index_);
    } else {
        characterType_ = MONSTER;
        haveStatus_.setup(index_, false);
        haveItem_.setup(1);
        haveItem_.clear();
        haveEquipment_.setup(&haveItem_);
        haveJob_.clear();
        actionDefence_.setup(index_, MONSTER);
        statusChange_.clear();
    }
    defenceAdd2_ = 0;
}

THUMB void status::HaveStatusInfo::cleanup()
{
    if (characterType_ == PLAYER) {
        haveStatus_.cleanup();
        haveItem_.cleanup(index_);
        haveAction_.cleanup(index_);
        haveJob_.cleanup();
        statusChange_.store(index_);
    }
}

THUMB void status::HaveStatusInfo::setupStatus(int index, bool flag)
{
    index_ = index;
    if (flag == true) {
        characterType_ = PLAYER;
        haveStatus_.setup(index_, (unsigned short)index_);
        actionDefence_.setup(index_, PLAYER);
        return;
    }
    if (flag == false) {
        characterType_ = MONSTER;
        haveStatus_.setup(index_, false);
        actionDefence_.setup(index_, MONSTER);
    }
}

THUMB void status::HaveStatusInfo::setupActionDefence()
{
    actionDefence_.setup(index_, PLAYER);
    if (haveStatus_.isBattleNpc()) {
        actionDefence_.setup(haveStatus_.getMonsterIndex(), MONSTER);
    } else if (haveStatus_.isFriendMonster()) {
        actionDefence_.setup(haveStatus_.getMonsterKind(), MONSTER);
    }
    if (haveJob_.getJob() == JOB_LIQUID_METAL_SLIME && haveJob_.getJobLevel(JOB_NONE) == HaveJob::LEVEL_MAX) {
        actionDefence_.hagureMetal_ = 1;
    }
}

THUMB void status::HaveStatusInfo::setupActionDefence(int index, bool flag)
{
    if (flag == true) {
        actionDefence_.setup(index, PLAYER);
    } else if (flag == false) {
        actionDefence_.setup(index, MONSTER);
    }
    if (characterType_ == PLAYER && haveJob_.getJob() == JOB_LIQUID_METAL_SLIME && haveJob_.getJobLevel(JOB_NONE) == HaveJob::LEVEL_MAX) {
        actionDefence_.hagureMetal_ = 1;
    }
}

THUMB int status::HaveStatusInfo::getCharaIndex()
{
    return haveStatus_.getCharaIndex();
}

THUMB int status::HaveStatusInfo::getIconIndex()
{
    return haveStatus_.getIconIndex();
}

THUMB void status::HaveStatusInfo::levelup(int level)
{
    if (level == 0) {
        haveStatus_.levelup(false);
        haveAction_.levelup(index_, haveStatus_.getLevel(), true);
    } else {
        if (level > haveStatus_.getLevelMax()) {
            level = haveStatus_.getLevelMax();
        }
        haveStatus_.debugLevelup(level);
        haveAction_.debugLevelup(level);
    }
    haveStatus_.setHpMax(getBaseHpMax(JOB_NONE));
    haveStatus_.setMpMax(getBaseMpMax(JOB_NONE));
}

// effect bit 0: the base value alone, without the equipment
THUMB short status::HaveStatusInfo::getStrength(int effect)
{
    if (effect & 1) {
        return getBaseStrength(JOB_NONE);
    }
    haveEquipment_.calcEffect();
    short strength = getBaseStrength(JOB_NONE) + haveEquipment_.getStrength();
    if (characterType_ == PLAYER) {
        if (strength <= 0) {
            strength = 0;
        }
        if (strength >= STATUS_MAX) {
            strength = STATUS_MAX;
        }
    }
    return strength;
}

THUMB void status::HaveStatusInfo::addStrength(short value)
{
    haveStatus_.addStrength(value);
}

THUMB short status::HaveStatusInfo::getStrengthOrg()
{
    return haveStatus_.getStrength();
}

THUMB short status::HaveStatusInfo::getAgility(int effect)
{
    if (effect & 1) {
        return getBaseAgility(JOB_NONE);
    }
    haveEquipment_.calcEffect();
    short agility = getBaseAgility(JOB_NONE) + haveEquipment_.getAgility();
    if (haveEquipment_.isEquipmentSpecialEquipmentForAgility()) {
        agility = haveEquipment_.getEquipmentSpecialEquipmentForAgility(agility);
    } else {
        haveEquipment_.calcEffect();
        agility = getAgilityChange() + (getBaseAgility(JOB_NONE) + haveEquipment_.getAgility());
    }
    if (agility <= 0) {
        agility = 0;
    }
    if (agility >= STATUS_MAX) {
        agility = STATUS_MAX;
    }
    return agility;
}

THUMB short status::HaveStatusInfo::getAgilityOrg()
{
    return haveStatus_.getAgility();
}

THUMB short status::HaveStatusInfo::getAgilityChange()
{
    if (statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_SPD_PLUS)) {
        return agilityChange_;
    }
    return 0;
}

THUMB short status::HaveStatusInfo::getProtection(int effect)
{
    if (effect & 1) {
        return getBaseProtection(JOB_NONE);
    }
    short protection = getBaseProtection(JOB_NONE);
    if (characterType_ == PLAYER) {
        if (protection <= 0) {
            protection = 0;
        }
        if (protection >= STATUS_MAX) {
            protection = STATUS_MAX;
        }
    }
    return protection;
}

THUMB short status::HaveStatusInfo::getProtectionOrg()
{
    return haveStatus_.getProtection();
}

THUMB void status::HaveStatusInfo::addProtection(short value)
{
    haveStatus_.addProtection(value);
}

THUMB void status::HaveStatusInfo::addWisdom(short value)
{
    haveStatus_.addWisdom(value);
}

THUMB short status::HaveStatusInfo::getWisdom(int effect)
{
    if (effect & 1) {
        return getBaseWisdom(JOB_NONE);
    }
    haveEquipment_.calcEffect();
    short wisdom = getBaseWisdom(JOB_NONE) + haveEquipment_.getWisdom();
    if (haveEquipment_.isEquipmentSpecialEquipmentForWisdom()) {
        wisdom = haveEquipment_.getEquipmentSpecialEquipmentForWisdom(wisdom);
    } else {
        haveEquipment_.calcEffect();
        wisdom = getBaseWisdom(JOB_NONE) + haveEquipment_.getWisdom();
    }
    if (wisdom <= 0) {
        wisdom = 0;
    }
    if (wisdom >= STATUS_MAX) {
        wisdom = STATUS_MAX;
    }
    return wisdom;
}

THUMB short status::HaveStatusInfo::getWisdomOrg()
{
    return haveStatus_.getWisdom();
}

THUMB void status::HaveStatusInfo::addCool(short value)
{
    haveStatus_.addCool(value);
}

THUMB short status::HaveStatusInfo::getCool(int effect)
{
    if (effect & 1) {
        return getBaseCool(JOB_NONE);
    }
    haveEquipment_.calcEffect();
    short cool = getBaseCool(JOB_NONE) + haveEquipment_.getCool();
    if (cool <= 0) {
        cool = 0;
    }
    if (cool >= STATUS_MAX) {
        cool = STATUS_MAX;
    }
    return cool;
}

THUMB short status::HaveStatusInfo::getCoolOrg()
{
    return haveStatus_.getCool();
}

THUMB int status::HaveStatusInfo::getExp() const
{
    return haveStatus_.getExp();
}

THUMB void status::HaveStatusInfo::addExp(int exp)
{
    haveStatus_.addExp(exp);
}

THUMB int status::HaveStatusInfo::getLevelupExp() const
{
    return haveStatus_.getLevelupExp();
}

THUMB int status::HaveStatusInfo::getGold() const
{
    return haveStatus_.getGold();
}

THUMB void status::HaveStatusInfo::setHp(short hp)
{
    if (noDamage_ == 0) {
        haveStatus_.setHp(hp);
        execDeath();
    }
}

THUMB short status::HaveStatusInfo::getHp() const
{
    return haveStatus_.getHp();
}

THUMB void status::HaveStatusInfo::addHp(short hp)
{
    if (noDamage_ == 0) {
        short before = haveStatus_.getHp();
        haveStatus_.addBaseHp(hp);
        if (apathy_ != 0 && characterType_ == PLAYER && haveStatus_.getHp() > 1) {
            haveStatus_.setHp(1);
        }
        if (haveStatus_.getHp() == 0) {
            if (before != 0) {
                targetFlag_.set(FLAG_DEATH);
                roundFlag_.set(FLAG_DEATH_FOR_RING);
            }
            if (battleFlag_.check(FLAG_DEATH_LESSLY)) {
                haveStatus_.addBaseHp(1);
                battleFlag_.set(FLAG_DEATH_LESSLY_DEATH);
            }
        }
        execDeath();
    }
}

// a dead character loses the flags of the current actor, action and target
THUMB void status::HaveStatusInfo::execDeath()
{
    if (haveStatus_.getHp() == 0) {
        actorFlag_.clear();
        actionFlag_.clear();
        targetFlag_.clear();
    }
}

THUMB void status::HaveStatusInfo::execDeathAfterAction()
{
    if (haveStatus_.getHp() == 0) {
        actionDefence_.execEndOfBattle();
        defenceAdd2_ = 0;
        agilityChange_ = 0;
        statusChange_.clear();
    }
}

// the action a Mosyas copy of this character uses: one of its own spells
// that Mosyas can copy, or 0x46 / 0x211; more than 50 copies in a row give 0x211
THUMB int status::HaveStatusInfo::getMosyasActionIndex(int flag, int count)
{
    if (!battleFlag_.check(FLAG_MOSYAS_EXEC)) {
        return 0;
    }
    int actionList[0x7a] = {0};
    int i;
    for (i = 0; i < 0x7a; i++) {
        actionList[i] = 0;
    }
    int listCount = 0;
    actionList[listCount++] = 0x46;
    actionList[listCount++] = 0x211;
    int actionCount = haveAction_.getCount();
    for (i = 0; i < actionCount; i++) {
        int actionIndex = haveAction_.getAction(i);
        if (dq6::level::ActionParam::getRecord(actionIndex)->getMosyasu()) {
            if (actionIndex == 0x2b) {
                actionIndex = 0x2c;
            }
            if (actionIndex == 0x5e) {
                actionIndex = 0x10b;
            }
            if (!flag || !isPriorityAction(actionIndex)) {
                actionList[listCount] = actionIndex;
                listCount++;
            }
        }
    }
    int result = actionList[DssRand::rand(listCount)];
    if (count) {
        mosyasCount_++;
        if (mosyasCount_ > 0x32) {
            result = 0x211;
        }
    } else {
        mosyasCount_ = 0;
    }
    if (debugMosyasAction_ != 0) {
        result = debugMosyasAction_;
    }
    return result;
}

THUMB void status::HaveStatusInfo::setHpMax(short hp)
{
    haveStatus_.setHpMax(hp);
}

THUMB short status::HaveStatusInfo::getHpMax() const
{
    if (characterType_ == PLAYER) {
        if (apathy_ != 0) {
            return 1;
        }
        short hpMax = haveStatus_.getHpMax();
        if (hpMax <= 0) {
            hpMax = 0;
        }
        if (hpMax >= HP_MAX) {
            hpMax = HP_MAX;
        }
        return hpMax;
    }
    return haveStatus_.getHpMax();
}

THUMB void status::HaveStatusInfo::addHpMax(short hp)
{
    haveStatus_.addHpMax(hp);
    if (characterType_ == PLAYER && haveStatus_.getHpMax() > HP_MAX) {
        haveStatus_.setHpMax(HP_MAX);
    }
}

THUMB short status::HaveStatusInfo::getHpMaxOrg() const
{
    return haveStatus_.getHpMaxOrg();
}

THUMB void status::HaveStatusInfo::setHpMaxEffect()
{
    haveStatus_.setHpMax(getBaseHpMax(haveJob_.getJob()));
}

THUMB void status::HaveStatusInfo::setMp(short mp)
{
    if (noDamage_ == 0) {
        haveStatus_.setMp(mp);
    }
}

THUMB short status::HaveStatusInfo::getMp() const
{
    return haveStatus_.getMp();
}

THUMB void status::HaveStatusInfo::addMp(int mp)
{
    if (noDamage_ == 0 && apathy_ == 0) {
        haveStatus_.addBaseMp(mp);
    }
}

THUMB void status::HaveStatusInfo::setMpMax(short mp)
{
    haveStatus_.setMpMax(mp);
}

THUMB void status::HaveStatusInfo::addMpMax(short mp)
{
    haveStatus_.addMpMax(mp);
}

THUMB short status::HaveStatusInfo::getMpMax() const
{
    if (characterType_ == PLAYER) {
        if (apathy_ != 0) {
            return 0;
        }
        if (haveStatus_.getMpMax() == BaseStatus::MP_INFINITE) {
            return haveStatus_.getMpMax();
        }
        short mpMax = haveStatus_.getMpMax();
        if (mpMax <= 0) {
            mpMax = 0;
        }
        if (mpMax >= HP_MAX) {
            mpMax = HP_MAX;
        }
        return mpMax;
    }
    return haveStatus_.getMpMax();
}

THUMB short status::HaveStatusInfo::getMpMaxOrg() const
{
    return haveStatus_.getMpMaxOrg();
}

THUMB void status::HaveStatusInfo::setMpMaxEffect()
{
    haveStatus_.setMpMax(getBaseMpMax(haveJob_.getJob()));
}

THUMB short status::HaveStatusInfo::getAttack(int effect)
{
    if (effect & 1) {
        return getStrength(0);
    }
    haveEquipment_.calcEffect();
    short attack = getStrength(0) + haveEquipment_.getAttack();
    if (attack <= 0) {
        attack = 0;
    }
    if (attack >= PARAM_MAX) {
        attack = PARAM_MAX;
    }
    return attack;
}

THUMB short status::HaveStatusInfo::getBaseAttack()
{
    haveEquipment_.calcEffect();
    short attack = getStrength(0) + haveEquipment_.getAttack();
    if (attack <= 0) {
        attack = 0;
    }
    if (attack >= PARAM_MAX) {
        attack = PARAM_MAX;
    }
    return attack;
}

THUMB short status::HaveStatusInfo::setAttackChange()
{
    short value = getBaseAttack();
    if (getAttack(0) == PARAM_MAX) {
        value = 0;
    } else if (value + getAttack(0) > PARAM_MAX) {
        value = PARAM_MAX - getAttack(0);
    }
    if (attackChange_ == 0) {
        attackChange_ += value;
    }
    return value;
}

THUMB short status::HaveStatusInfo::getBaseDefence()
{
    haveEquipment_.calcEffect();
    short defence = getProtection(0) + haveEquipment_.getDefence();
    if (defence <= 0) {
        defence = 0;
    }
    if (defence >= PARAM_MAX) {
        defence = PARAM_MAX;
    }
    return defence;
}

// effect bit 0: the protection alone, bit 1: without the zero defence of
// action 0x65 (ACTIONTYPE_PATH_1), bit 2: without the special equipment
THUMB short status::HaveStatusInfo::getDefence(int effect)
{
    if (effect & 1) {
        return getBaseProtection(JOB_NONE);
    }
    haveEquipment_.calcEffect();
    short defence = getBaseProtection(JOB_NONE) + haveEquipment_.getDefence();
    if (haveEquipment_.isEquipmentSpecialEquipmentForDefence()) {
        if (!(effect & 4)) {
            defence = haveEquipment_.getEquipmentSpecialEquipmentForDefence(defence);
        } else {
            haveEquipment_.calcEffect();
            defence = getDefenceAdd() + (getBaseProtection(JOB_NONE) + haveEquipment_.getDefence());
        }
    } else {
        haveEquipment_.calcEffect();
        defence = getDefenceAdd() + (getBaseProtection(JOB_NONE) + haveEquipment_.getDefence());
    }
    if (!(effect & 2) && statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_PATH_1)
        && statusChange_.getActionIndex(dq6::level::ActionParam::ACTIONTYPE_PATH_1) == 0x65) {
        defence = 0;
    }
    if (defence <= 0) {
        defence = 0;
    }
    if (defence >= PARAM_MAX) {
        defence = PARAM_MAX;
    }
    return defence;
}

THUMB bool status::HaveStatusInfo::isZeroDefence()
{
    if (statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_PATH_1)
        && statusChange_.getActionIndex(dq6::level::ActionParam::ACTIONTYPE_PATH_1) == 0x65) {
        return true;
    }
    if (haveEquipment_.isEquipment(0x22)) {
        return true;
    }
    return false;
}

THUMB short status::HaveStatusInfo::setDefenceAdd(int actionIndex)
{
    short value = 0;
    short baseDefence = getBaseDefence();
    switch (actionIndex) {
    case 0x23:
    case 0x114:
        value = baseDefence * 50 / 100;
        break;
    case 0x24:
    case 0x25:
        value = baseDefence * 50 / 100;
        break;
    case 0x26:
        value = baseDefence * 25 / 100;
        break;
    }
    if (value > 0) {
        short defence = getDefence(6);
        if (isZeroDefence()) {
            value = 0;
        } else if (defence + value > baseDefence + DEFENCE_ADD_MAX) {
            value = baseDefence + DEFENCE_ADD_MAX - defence;
        }
    }
    defenceAdd2_ += value;
    return value;
}

THUMB short status::HaveStatusInfo::getDefenceAdd2()
{
    return defenceAdd2_;
}

THUMB void status::HaveStatusInfo::clearDefenceAdd2()
{
    defenceAdd2_ = 0;
}

THUMB short status::HaveStatusInfo::setDefenceSub(int actionIndex)
{
    short value = 0;
    short baseDefence = getBaseDefence();
    switch (actionIndex) {
    case 0x21:
        value -= (short)(baseDefence * 50 / 100);
        break;
    case 0x22:
        value -= (short)(baseDefence * 25 / 100);
        break;
    }
    if (value < 0) {
        if (getDefence(0) == 0) {
            value = 0;
        } else if (value + getDefence(0) < 0) {
            value = -getDefence(0);
        }
    }
    defenceAdd2_ += value;
    return value;
}

// the copy the getChange functions work on (the ROM has it here, out of line)
THUMB status::HaveEquipment::HaveEquipment(const HaveEquipment& rhs)
    : playerIndex_(rhs.playerIndex_), calcNoEquipmentItemIndex_(rhs.calcNoEquipmentItemIndex_),
      calcEquipmentItemIndex_(rhs.calcEquipmentItemIndex_), strength_(rhs.strength_), agility_(rhs.agility_),
      protection_(rhs.protection_), wisdom_(rhs.wisdom_), cool_(rhs.cool_), hp_(rhs.hp_), mp_(rhs.mp_),
      attack_(rhs.attack_), defence_(rhs.defence_), haveItem_(rhs.haveItem_)
{
}

// the stats with one more item equipped (the shops' and menus' preview)
THUMB short status::HaveStatusInfo::getChangeStrength(int itemIndex) const
{
    HaveEquipment changeHaveEquipment = haveEquipment_;
    changeHaveEquipment.calcEquipmentItemIndex_ = itemIndex;
    changeHaveEquipment.calcEffect();
    short strength = getBaseStrength(JOB_NONE) + changeHaveEquipment.getStrength();
    if (strength <= 0) {
        strength = 0;
    }
    if (strength >= STATUS_MAX) {
        strength = STATUS_MAX;
    }
    return strength;
}

THUMB short status::HaveStatusInfo::getChangeAgility(int itemIndex)
{
    changeHaveItem_ = haveItem_;
    HaveEquipment changeHaveEquipment;
    bool special;
    if (!changeHaveItem_.isSpace()) {
        int count = changeHaveItem_.getCount();
        int equipCount = 0;
        for (int i = 0; i < count; i++) {
            if (changeHaveItem_.isEquipment(i)) {
                equipCount++;
            }
        }
        while (equipCount < changeHaveItem_.getCount()) {
            changeHaveItem_.del(equipCount);
        }
    }
    changeHaveEquipment.setup(&changeHaveItem_);
    setEquipment(changeHaveItem_, changeHaveEquipment, changeHaveItem_.add(itemIndex));
    changeHaveEquipment.calcEffect();
    short agility = getBaseAgility(JOB_NONE) + changeHaveEquipment.getAgility();
    special = false;
    if (changeHaveEquipment.isSpecialEquipmentForAgility(itemIndex)) {
        special = true;
    }
    if (changeHaveEquipment.isEquipmentSpecialEquipmentForAgility()) {
        special = true;
    }
    if (special) {
        if (changeHaveEquipment.isEquipmentSpecialEquipmentForAgility()) {
            agility = changeHaveEquipment.getEquipmentSpecialEquipmentForAgility(agility);
        } else {
            agility = changeHaveEquipment.getSpecialEquipmentForAgility(itemIndex, agility);
        }
    }
    if (agility <= 0) {
        agility = 0;
    }
    if (agility >= STATUS_MAX) {
        agility = STATUS_MAX;
    }
    return agility;
}

THUMB short status::HaveStatusInfo::getChangeWisdom(int itemIndex)
{
    HaveEquipment changeHaveEquipment = haveEquipment_;
    changeHaveEquipment.calcEquipmentItemIndex_ = itemIndex;
    short wisdom;
    if (changeHaveEquipment.isSpecialEquipmentForWisdom(itemIndex)) {
        haveEquipment_.calcEffect();
        wisdom = getBaseWisdom(JOB_NONE) + haveEquipment_.getWisdom();
        wisdom = changeHaveEquipment.getSpecialEquipmentForWisdom(itemIndex, wisdom);
    } else {
        changeHaveEquipment.calcEffect();
        wisdom = getBaseWisdom(JOB_NONE) + changeHaveEquipment.getWisdom();
    }
    if (wisdom <= 0) {
        wisdom = 0;
    }
    if (wisdom >= STATUS_MAX) {
        wisdom = STATUS_MAX;
    }
    return wisdom;
}

THUMB short status::HaveStatusInfo::getChangeCool(int itemIndex) const
{
    HaveEquipment changeHaveEquipment = haveEquipment_;
    changeHaveEquipment.calcEquipmentItemIndex_ = itemIndex;
    changeHaveEquipment.calcEffect();
    short cool = getBaseCool(JOB_NONE) + changeHaveEquipment.getCool();
    if (cool <= 0) {
        cool = 0;
    }
    if (cool >= STATUS_MAX) {
        cool = STATUS_MAX;
    }
    return cool;
}

THUMB short status::HaveStatusInfo::getChangeAttack(int itemIndex) const
{
    HaveEquipment changeHaveEquipment = haveEquipment_;
    changeHaveEquipment.calcEquipmentItemIndex_ = itemIndex;
    changeHaveEquipment.calcEffect();
    short attack = getBaseStrength(JOB_NONE) + changeHaveEquipment.getAttack();
    if (attack <= 0) {
        attack = 0;
    }
    if (attack >= PARAM_MAX) {
        attack = PARAM_MAX;
    }
    return attack;
}

THUMB short status::HaveStatusInfo::getChangeDefence(int itemIndex) const
{
    HaveEquipment changeHaveEquipment = haveEquipment_;
    changeHaveEquipment.calcEquipmentItemIndex_ = itemIndex;
    changeHaveEquipment.calcEffect();
    short defence = getBaseProtection(JOB_NONE) + changeHaveEquipment.getDefence();
    if (defence <= 0) {
        defence = 0;
    }
    if (defence >= PARAM_MAX) {
        defence = PARAM_MAX;
    }
    return defence;
}

THUMB void status::HaveStatusInfo::clearJob()
{
    haveJob_.clear();
}

THUMB void status::HaveStatusInfo::changeJob(DQ6_PLAYER_JOB job, bool flag)
{
    if (job == JOB_DRAGON && haveJob_.getJobLevel(JOB_DRAGON) == 0) {
        int index = haveItem_.getItemSortIndex(0xfe);
        if (index != BaseHaveItem::ITEM_NONE) {
            haveItem_.del(index);
        }
    }
    if (job == JOB_LIQUID_METAL_SLIME && haveJob_.getJobLevel(JOB_LIQUID_METAL_SLIME) == 0) {
        int index = haveItem_.getItemSortIndex(0xff);
        if (index != BaseHaveItem::ITEM_NONE) {
            haveItem_.del(index);
        }
    }
    haveJob_.change(job);
    if (apathy_ != 0) {
        apathy_ = 0;
        haveStatus_.setHpMax(getBaseHpMax(job));
        haveStatus_.setMpMax(getBaseMpMax(job));
        apathy_ = 1;
        setHp(getHpMax());
        short mp = getMpMax();
        if (noDamage_ == 0) {
            haveStatus_.setMp(mp);
        }
    } else {
        haveStatus_.setHpMax(getBaseHpMax(job));
        haveStatus_.setMpMax(getBaseMpMax(job));
        setHp(getHpMax());
        short mp = getMpMax();
        if (noDamage_ == 0) {
            haveStatus_.setMp(mp);
        }
    }
    if (flag && haveJob_.getJobLevel(JOB_NONE) == 1) {
        addJobAction(flag);
    }
    actionDefence_.hagureMetal_ = 0;
    if (job == JOB_LIQUID_METAL_SLIME && haveJob_.getJobLevel(JOB_NONE) == HaveJob::LEVEL_MAX) {
        actionDefence_.hagureMetal_ = 1;
    }
}

// learns the two battle actions and the two field actions of the job level
THUMB void status::HaveStatusInfo::addJobAction(bool flag)
{
    int battleAction[2] = {0};
    dq6::level::g_LevelDataUtility.getPlayerJobMagic(haveJob_.getJob(), haveJob_.getJobLevel(JOB_NONE), true, battleAction[0], battleAction[1]);
    int normalAction[2] = {0};
    dq6::level::g_LevelDataUtility.getPlayerJobMagic(haveJob_.getJob(), haveJob_.getJobLevel(JOB_NONE), false, normalAction[0], normalAction[1]);
    if ((index_ == 3 || index_ == 5) && battleAction[0] == 0x9b) {
        battleAction[0] = 0x9c;
    }
    if (battleAction[1] == 0x9b) {
        battleAction[1] = 0x9c;
    }
    if (battleAction[0] != 0) {
        int normal = HaveAction::getPairNormalAction(battleAction[0]);
        haveAction_.add(battleAction[0], normal, flag);
    }
    if (battleAction[1] != 0) {
        int normal = HaveAction::getPairNormalAction(battleAction[1]);
        haveAction_.add(battleAction[1], normal, flag);
    }
    if (normalAction[0] != 0) {
        int battle = HaveAction::getPairBattleAction(normalAction[0]);
        haveAction_.add(battle, normalAction[0], flag);
    }
    if (normalAction[1] != 0) {
        int battle = HaveAction::getPairBattleAction(normalAction[1]);
        haveAction_.add(battle, normalAction[1], flag);
    }
}

THUMB void status::HaveStatusInfo::levelupJob(int level)
{
    if (level == 0) {
        if (haveJob_.levelup(0)) {
            levelupJobExec(false);
        }
        return;
    }
    haveJob_.setJobLevel(haveJob_.getJob(), 1);
    addJobAction(true);
    do {
        if (haveJob_.levelup(level)) {
            levelupJobExec(true);
        }
    } while (level != haveJob_.getJobLevel(JOB_NONE));
}

THUMB void status::HaveStatusInfo::levelupJobExec(bool flag)
{
    addJobAction(flag);
    if (haveJob_.getJobLevel(JOB_NONE) == HaveJob::LEVEL_MAX && apathy_ == 0) {
        haveStatus_.setHpMax(getBaseHpMax(haveJob_.getJob()));
        haveStatus_.setMpMax(getBaseMpMax(haveJob_.getJob()));
        actionDefence_.hagureMetal_ = 0;
        if (haveJob_.getJob() == JOB_LIQUID_METAL_SLIME && haveJob_.getJobLevel(JOB_NONE) == HaveJob::LEVEL_MAX) {
            actionDefence_.hagureMetal_ = 1;
        }
    }
}

THUMB void status::HaveStatusInfo::addJobExp(int exp, int flag)
{
    if (haveJob_.getJobLevel(JOB_NONE) == 1) {
        HaveJob* haveJob = &haveJob_;
        if (haveJob->battleCount_[haveJob->job_] == 0) {
            addJobAction(false);
            HaveJob* job = &haveJob_;
            job->battleCount_[job->job_]++;
            return;
        }
    }
    if (flag) {
        HaveJob* job = &haveJob_;
        job->battleCount_[job->job_]++;
    }
}

// the stats the character would have in another job
THUMB short status::HaveStatusInfo::getJobChangeStrength(DQ6_PLAYER_JOB job)
{
    haveEquipment_.calcEffect();
    short strength = getBaseStrength(job) + haveEquipment_.getStrength();
    if (strength <= 0) {
        strength = 0;
    }
    if (strength >= STATUS_MAX) {
        strength = STATUS_MAX;
    }
    return strength;
}

THUMB short status::HaveStatusInfo::getJobChangeAgility(DQ6_PLAYER_JOB job)
{
    haveEquipment_.calcEffect();
    short agility = getBaseAgility(job) + haveEquipment_.getAgility();
    if (haveEquipment_.isEquipmentSpecialEquipmentForAgility()) {
        agility = haveEquipment_.getEquipmentSpecialEquipmentForAgility(agility);
    } else {
        haveEquipment_.calcEffect();
        agility = getBaseAgility(job) + haveEquipment_.getAgility();
    }
    if (agility <= 0) {
        agility = 0;
    }
    if (agility >= STATUS_MAX) {
        agility = STATUS_MAX;
    }
    return agility;
}

THUMB short status::HaveStatusInfo::getJobChangeProtection(DQ6_PLAYER_JOB job)
{
    short protection = getBaseProtection(job);
    if (protection <= 0) {
        protection = 0;
    }
    if (protection >= STATUS_MAX) {
        protection = STATUS_MAX;
    }
    return protection;
}

THUMB short status::HaveStatusInfo::getJobChangeWisdom(DQ6_PLAYER_JOB job)
{
    haveEquipment_.calcEffect();
    short wisdom = getBaseWisdom(job) + haveEquipment_.getWisdom();
    if (haveEquipment_.isEquipmentSpecialEquipmentForWisdom()) {
        wisdom = haveEquipment_.getEquipmentSpecialEquipmentForWisdom(wisdom);
    } else {
        haveEquipment_.calcEffect();
        wisdom = getBaseWisdom(job) + haveEquipment_.getWisdom();
    }
    if (wisdom <= 0) {
        wisdom = 0;
    }
    if (wisdom >= STATUS_MAX) {
        wisdom = STATUS_MAX;
    }
    return wisdom;
}

THUMB short status::HaveStatusInfo::getJobChangeCool(DQ6_PLAYER_JOB job)
{
    haveEquipment_.calcEffect();
    short cool = getBaseCool(job) + haveEquipment_.getCool();
    if (cool <= 0) {
        cool = 0;
    }
    if (cool >= STATUS_MAX) {
        cool = STATUS_MAX;
    }
    return cool;
}

THUMB short status::HaveStatusInfo::getJobChangeAttack(DQ6_PLAYER_JOB job)
{
    haveEquipment_.calcEffect();
    short attack = getBaseStrength(job) + haveEquipment_.getAttack();
    if (attack <= 0) {
        attack = 0;
    }
    if (attack >= PARAM_MAX) {
        attack = PARAM_MAX;
    }
    return attack;
}

THUMB short status::HaveStatusInfo::getJobChangeDefence(DQ6_PLAYER_JOB job)
{
    haveEquipment_.calcEffect();
    short defence = getBaseProtection(job) + haveEquipment_.getDefence();
    if (haveEquipment_.isEquipmentSpecialEquipmentForDefence()) {
        defence = haveEquipment_.getEquipmentSpecialEquipmentForDefence(defence);
    } else {
        haveEquipment_.calcEffect();
        defence = getBaseProtection(job) + haveEquipment_.getDefence();
    }
    if (defence <= 0) {
        defence = 0;
    }
    if (defence >= PARAM_MAX) {
        defence = PARAM_MAX;
    }
    return defence;
}

THUMB short status::HaveStatusInfo::getJobChangeHpMax(DQ6_PLAYER_JOB job)
{
    short hpMax = getBaseHpMax(job);
    if (hpMax <= 0) {
        hpMax = 0;
    }
    if (hpMax >= HP_MAX) {
        hpMax = HP_MAX;
    }
    return hpMax;
}

THUMB short status::HaveStatusInfo::getJobChangeMpMax(DQ6_PLAYER_JOB job)
{
    short mpMax = getBaseMpMax(job);
    if (mpMax <= 0) {
        mpMax = 0;
    }
    if (mpMax >= HP_MAX) {
        mpMax = HP_MAX;
    }
    return mpMax;
}

// the stats of the level with the rates of a job (JOB_NONE: the current one)
THUMB short status::HaveStatusInfo::getBaseStrength(DQ6_PLAYER_JOB job) const
{
    short strength = haveStatus_.getStrength();
    if (characterType_ == PLAYER && apathy_ != 0) {
        return 0;
    }
    if (job == JOB_NONE) {
        job = haveJob_.getJob();
    }
    if (job != JOB_NONE) {
        strength = getJobStrength(job, strength);
    }
    return strength;
}

THUMB short status::HaveStatusInfo::getBaseAgility(DQ6_PLAYER_JOB job) const
{
    short agility = haveStatus_.getAgility();
    if (characterType_ == PLAYER && apathy_ != 0) {
        return 0;
    }
    if (job == JOB_NONE) {
        job = haveJob_.getJob();
    }
    if (job != JOB_NONE) {
        agility = getJobAgility(job, agility);
    }
    return agility;
}

THUMB short status::HaveStatusInfo::getBaseProtection(DQ6_PLAYER_JOB job) const
{
    short protection = haveStatus_.getProtection();
    if (characterType_ == PLAYER && apathy_ != 0) {
        return 0;
    }
    if (job == JOB_NONE) {
        job = haveJob_.getJob();
    }
    if (job != JOB_NONE) {
        protection = getJobProtection(job, protection);
    }
    return protection;
}

THUMB short status::HaveStatusInfo::getBaseWisdom(DQ6_PLAYER_JOB job) const
{
    short wisdom = haveStatus_.getWisdom();
    if (characterType_ == PLAYER && apathy_ != 0) {
        return 0;
    }
    if (job == JOB_NONE) {
        job = haveJob_.getJob();
    }
    if (job != JOB_NONE) {
        wisdom = getJobWisdom(job, wisdom);
    }
    return wisdom;
}

THUMB short status::HaveStatusInfo::getBaseCool(DQ6_PLAYER_JOB job) const
{
    short cool = haveStatus_.getCool();
    if (characterType_ == PLAYER && apathy_ != 0) {
        return 0;
    }
    if (job == JOB_NONE) {
        job = haveJob_.getJob();
    }
    if (job != JOB_NONE) {
        cool = getJobCool(job, cool);
    }
    return cool;
}

THUMB short status::HaveStatusInfo::getBaseHpMax(DQ6_PLAYER_JOB job) const
{
    short hpMax = haveStatus_.getHpMaxOrg();
    if (characterType_ == PLAYER && apathy_ != 0) {
        return 1;
    }
    if (job == JOB_NONE) {
        job = haveJob_.getJob();
    }
    if (job != JOB_NONE) {
        hpMax = getJobHpMax(job, hpMax);
    }
    return hpMax;
}

THUMB short status::HaveStatusInfo::getBaseMpMax(DQ6_PLAYER_JOB job) const
{
    short mpMax = haveStatus_.getMpMaxOrg();
    if (characterType_ == PLAYER && apathy_ != 0) {
        return 0;
    }
    if (job == JOB_NONE) {
        job = haveJob_.getJob();
    }
    if (job != JOB_NONE) {
        mpMax = getJobMpMax(job, mpMax);
    }
    return mpMax;
}

THUMB short status::HaveStatusInfo::getJobStrength(DQ6_PLAYER_JOB job, short value) const
{
    value = dq6::level::PlayerJob::getRecord(job)->strengthRate * value / 100;
    if (haveJob_.getJobLevel(job) == HaveJob::LEVEL_MAX) {
        value += dq6::level::PlayerJob::getRecord(job)->strengthBonus;
    }
    if (value <= 0) {
        value = 0;
    }
    if (value >= STATUS_MAX) {
        value = STATUS_MAX;
    }
    return value;
}

THUMB short status::HaveStatusInfo::getJobAgility(DQ6_PLAYER_JOB job, short value) const
{
    value = dq6::level::PlayerJob::getRecord(job)->agilityRate * value / 100;
    if (haveJob_.getJobLevel(job) == HaveJob::LEVEL_MAX) {
        value += dq6::level::PlayerJob::getRecord(job)->agilityBonus;
    }
    return value;
}

THUMB short status::HaveStatusInfo::getJobProtection(DQ6_PLAYER_JOB job, short value) const
{
    value = dq6::level::PlayerJob::getRecord(job)->protectionRate * value / 100;
    if (haveJob_.getJobLevel(job) == HaveJob::LEVEL_MAX) {
        value += dq6::level::PlayerJob::getRecord(job)->getProtectionBonus();
    }
    if (value <= 0) {
        value = 0;
    }
    if (value >= STATUS_MAX) {
        value = STATUS_MAX;
    }
    return value;
}

THUMB short status::HaveStatusInfo::getJobWisdom(DQ6_PLAYER_JOB job, short value) const
{
    value = dq6::level::PlayerJob::getRecord(job)->wisdomRate * value / 100;
    if (haveJob_.getJobLevel(job) == HaveJob::LEVEL_MAX) {
        value += dq6::level::PlayerJob::getRecord(job)->getWisdomBonus();
    }
    return value;
}

THUMB short status::HaveStatusInfo::getJobCool(DQ6_PLAYER_JOB job, short value) const
{
    value = dq6::level::PlayerJob::getRecord(job)->coolRate * value / 100;
    if (haveJob_.getJobLevel(job) == HaveJob::LEVEL_MAX) {
        value += dq6::level::PlayerJob::getRecord(job)->getCoolBonus();
    }
    return value;
}

THUMB short status::HaveStatusInfo::getJobHpMax(DQ6_PLAYER_JOB job, short value) const
{
    value = dq6::level::PlayerJob::getRecord(job)->hpMaxRate * value / 100;
    if (haveJob_.getJobLevel(job) == HaveJob::LEVEL_MAX) {
        value += dq6::level::PlayerJob::getRecord(job)->hpMaxBonus;
    }
    return value;
}

THUMB short status::HaveStatusInfo::getJobMpMax(DQ6_PLAYER_JOB job, short value) const
{
    value = dq6::level::PlayerJob::getRecord(job)->mpMaxRate * value / 100;
    if (haveJob_.getJobLevel(job) == HaveJob::LEVEL_MAX) {
        value += dq6::level::PlayerJob::getRecord(job)->mpMaxBonus;
    }
    return value;
}

// the mp a spell costs: the Sage spends less from job level 3
THUMB int status::HaveStatusInfo::getJobUseMp(int mp)
{
    if (mp == 0) {
        return 0;
    }
    if (haveJob_.getJob() != JOB_SAGE) {
        return mp;
    }
    switch (haveJob_.getJobLevel(JOB_NONE)) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        mp = mp * 18 / 20;
        break;
    case 4:
        mp = mp * 18 / 20;
        break;
    case 5:
        mp = mp * 15 / 20;
        break;
    case 6:
        mp = mp * 15 / 20;
        break;
    case 7:
        mp = mp * 12 / 20;
        break;
    case 8:
        mp = mp * 10 / 20;
        break;
    }
    if (mp <= 1) {
        mp = 1;
    }
    if (mp >= HP_MAX) {
        mp = HP_MAX;
    }
    return mp;
}

THUMB bool status::HaveStatusInfo::isNearDeath() const
{
    if (haveStatus_.getHp() == 0) {
        return false;
    }
    if (haveStatus_.getHp() == 1 && getHpMax() != 1) {
        return true;
    }
    if (haveStatus_.getHp() <= getHpMax() / 4 - 1) {
        return true;
    }
    return false;
}

THUMB bool status::HaveStatusInfo::isDeath() const
{
    if (haveStatus_.getHp() == 0) {
        return true;
    }
    return false;
}

THUMB bool status::HaveStatusInfo::isDeathWithBoss() const
{
    if (isDeath() || battleFlag_.check(FLAG_DEATH_LESSLY_DEATH)) {
        return true;
    }
    return false;
}

THUMB void status::HaveStatusInfo::setDeath()
{
    if (noDamage_ == 0) {
        haveStatus_.setHp(0);
        execDeath();
    }
}

THUMB void status::HaveStatusInfo::rebirth()
{
    setHp(getHpMax());
}

THUMB void status::HaveStatusInfo::setEquipment(int index)
{
    if (allEquipment_ == 0 && haveItem_.isEquipment(index)) {
        return;
    }
    switch (UseItem::getEquipItemType(haveItem_.getItem(index))) {
    case ITEM_WEAPON:
        haveItem_.resetEquipmentWithItemIndex(haveItem_.getEquipmentItem(ITEM_WEAPON, 0));
        break;
    case ITEM_ARMOR:
        haveItem_.resetEquipmentWithItemIndex(haveItem_.getEquipmentItem(ITEM_ARMOR, 0));
        break;
    case ITEM_SHIELD:
        haveItem_.resetEquipmentWithItemIndex(haveItem_.getEquipmentItem(ITEM_SHIELD, 0));
        break;
    case ITEM_HELMET:
        haveItem_.resetEquipmentWithItemIndex(haveItem_.getEquipmentItem(ITEM_HELMET, 0));
        break;
    case ITEM_ACCESSORY:
        haveItem_.resetEquipmentWithItemIndex(haveEquipment_.getEquipment(ITEM_ACCESSORY, 0));
        break;
    }
    haveItem_.setEquipment(index);
}

THUMB void status::HaveStatusInfo::setEquipment(HaveItem& haveItem, HaveEquipment& haveEquipment, int index)
{
    switch (UseItem::getEquipItemType(haveItem.getItem(index))) {
    case ITEM_WEAPON:
        haveItem.resetEquipmentWithItemIndex(haveItem.getEquipmentItem(ITEM_WEAPON, 0));
        break;
    case ITEM_ARMOR:
        haveItem.resetEquipmentWithItemIndex(haveItem.getEquipmentItem(ITEM_ARMOR, 0));
        break;
    case ITEM_SHIELD:
        haveItem.resetEquipmentWithItemIndex(haveItem.getEquipmentItem(ITEM_SHIELD, 0));
        break;
    case ITEM_HELMET:
        haveItem.resetEquipmentWithItemIndex(haveItem.getEquipmentItem(ITEM_HELMET, 0));
        break;
    case ITEM_ACCESSORY:
        haveItem.resetEquipmentWithItemIndex(haveEquipment.getEquipment(ITEM_ACCESSORY, 0));
        break;
    }
    haveItem.setEquipment(index);
}

THUMB void status::HaveStatusInfo::resetEquipment(int index)
{
    haveEquipment_.resetEquipment(haveItem_.getItem(index));
    haveItem_.resetEquipment(index);
}

THUMB void status::HaveStatusInfo::resetEquipment(ItemType itemType)
{
    int itemIndex = haveEquipment_.getEquipment(itemType, 0);
    haveEquipment_.resetEquipment(itemIndex);
    haveItem_.resetEquipmentWithItemIndex(itemIndex);
}

THUMB void status::HaveStatusInfo::clearAllItem()
{
    haveItem_.clear();
    haveEquipment_.clear();
}

THUMB int status::HaveStatusInfo::setItemEquipment(int itemIndex)
{
    if (itemIndex == 0) {
        return BaseHaveItem::ITEM_NONE;
    }
    int index = haveItem_.add(itemIndex);
    setEquipment(index);
    return index;
}

THUMB bool status::HaveStatusInfo::isEquipEnable(int itemIndex) const
{
    if (UseItem::isEquipEnable(haveStatus_.equipAttrIndex_, itemIndex)) {
        return true;
    }
    return false;
}

THUMB void status::HaveStatusInfo::execThrow(int index)
{
    int itemIndex = 0;
    if (haveItem_.isEquipment(index)) {
        itemIndex = haveItem_.getItem(index);
    }
    haveItem_.del(index);
    haveEquipment_.resetEquipment(itemIndex);
}

THUMB void status::HaveStatusInfo::recovery()
{
    revival();
    statusChange_.clear();
}

THUMB void status::HaveStatusInfo::revival()
{
    if (haveStatus_.getHp() < getHpMax()) {
        setHp(getHpMax());
    }
    if (haveStatus_.getMp() < getMpMax()) {
        short mp = getMpMax();
        if (noDamage_ == 0) {
            haveStatus_.setMp(mp);
        }
    }
}

THUMB void status::HaveStatusInfo::setUseActionEffectValue(int value, int value2)
{
    effectValue_ = value;
    effectValueTotal_ += value;
    effectValue2_ = value2;
    effectValue2Total_ += value2;
    if (targetFlag_.check(FLAG_DAMAGE)) {
        if (effectValueMax_ < effectValue_) {
            effectValueMax_ = effectValue_;
        }
        if (effectValueMin_ > effectValue_) {
            effectValueMin_ = effectValue_;
        }
        effectValueCount_++;
    }
}

THUMB void status::HaveStatusInfo::clearUseActionEffectValue()
{
    effectValue_ = 0;
    effectValue2_ = 0;
    effectValueTotal_ = 0;
    effectValue2Total_ = 0;
}

THUMB void status::HaveStatusInfo::setSpecialTargetDamage(int value)
{
    specialTargetDamage_ = value;
}

THUMB int status::HaveStatusInfo::getSpecialTargetDamage()
{
    return specialTargetDamage_;
}

THUMB void status::HaveStatusInfo::addSpecialTargetCount()
{
    specialTargetCount_++;
}

#define FLAG_SET(func, field, bit) \
    THUMB void status::HaveStatusInfo::func(bool flag) \
    { \
        if (flag) { \
            field.set(bit); \
        } else { \
            field.remove(bit); \
        } \
    }

#define FLAG_IS(func, field, bit) \
    THUMB bool status::HaveStatusInfo::func() \
    { \
        return field.check(bit); \
    }

FLAG_SET(setFubahaFlag, battleFlag_, FLAG_FUBAHA)
FLAG_IS(isFubahaFlag, battleFlag_, FLAG_FUBAHA)
FLAG_SET(setFollowWindFlag, battleFlag_, FLAG_FOLLOW_WIND)
FLAG_IS(isFollowWindFlag, battleFlag_, FLAG_FOLLOW_WIND)
FLAG_SET(setMagicAttackFlag, battleFlag_, FLAG_MAGIC_ATTACK)
FLAG_IS(isMagicAttackFlag, battleFlag_, FLAG_MAGIC_ATTACK)
FLAG_SET(setDanceAttackFlag, battleFlag_, FLAG_DANCE_ATTACK)
FLAG_IS(isDanceAttackFlag, battleFlag_, FLAG_DANCE_ATTACK)
FLAG_SET(setDisappearFlag, battleFlag_, FLAG_DISAPPEAR)
FLAG_IS(isDisappearFlag, battleFlag_, FLAG_DISAPPEAR)
FLAG_SET(setEscapeFlag, battleFlag_, FLAG_ESCAPE)
FLAG_IS(isEscapeFlag, battleFlag_, FLAG_ESCAPE)
FLAG_SET(setAllKaishin, battleFlag_, FLAG_ALL_KAISHIN)
FLAG_IS(isAllKaishin, battleFlag_, FLAG_ALL_KAISHIN)
FLAG_SET(setCloseDoor, battleFlag_, FLAG_CLOSE_DOOR)
FLAG_IS(isCloseDoor, battleFlag_, FLAG_CLOSE_DOOR)
FLAG_SET(setDeathLessly, battleFlag_, FLAG_DEATH_LESSLY)
FLAG_SET(setMosyasExec, battleFlag_, FLAG_MOSYAS_EXEC)
FLAG_IS(isMosyasExec, battleFlag_, FLAG_MOSYAS_EXEC)
FLAG_SET(setMosyasTarget, battleFlag_, FLAG_MOSYAS_TARGET)
FLAG_IS(isMosyasTarget, battleFlag_, FLAG_MOSYAS_TARGET)
FLAG_SET(setMeganteRing, battleFlag_, FLAG_MEGANTE_RING)
FLAG_IS(isMeganteRing, battleFlag_, FLAG_MEGANTE_RING)
FLAG_SET(setMegazaruRing, battleFlag_, FLAG_MEGAZARU_RING)
FLAG_IS(isMegazaruRing, battleFlag_, FLAG_MEGAZARU_RING)
FLAG_SET(setVenomAction, battleFlag_, FLAG_VENOM_ACTION)
FLAG_IS(isVenomAction, battleFlag_, FLAG_VENOM_ACTION)
FLAG_SET(setCallFriend, battleFlag_, FLAG_CALL_FRIEND)
FLAG_IS(isCallFriend, battleFlag_, FLAG_CALL_FRIEND)
FLAG_SET(setMonsterLeave, battleFlag_, FLAG_MONSTER_LEAVE)
FLAG_IS(isMonsterLeave, battleFlag_, FLAG_MONSTER_LEAVE)
FLAG_IS(isDeathLesslyDeath, battleFlag_, FLAG_DEATH_LESSLY_DEATH)
FLAG_SET(setRebirthReserved, battleFlag_, FLAG_REBIRTH_RESERVED)
FLAG_IS(isRebirthReserved, battleFlag_, FLAG_REBIRTH_RESERVED)
FLAG_SET(setSpiritSong, battleFlag_, FLAG_SPIRIT_SONG)
FLAG_SET(setAsobiSelect, battleFlag_, FLAG_ASOBI_SELECT)
FLAG_IS(isAsobiSelect, battleFlag_, FLAG_ASOBI_SELECT)
FLAG_SET(setShoved, battleFlag_, FLAG_SHOVED)
FLAG_IS(isShoved, battleFlag_, FLAG_SHOVED)
FLAG_SET(setStrawOneSelect, battleFlag_, FLAG_STRAW_ONE_SELECT)
FLAG_IS(isStrawOneSelect, battleFlag_, FLAG_STRAW_ONE_SELECT)
FLAG_SET(setStrawOneSelectTarget, battleFlag_, FLAG_STRAW_ONE_SELECT_TARGET)
FLAG_IS(isStrawOneSelectTarget, battleFlag_, FLAG_STRAW_ONE_SELECT_TARGET)
FLAG_SET(setCharacterChange, battleFlag_, FLAG_CHARACTER_CHANGE)
FLAG_IS(isCharacterChange, battleFlag_, FLAG_CHARACTER_CHANGE)
FLAG_SET(setStrawOneActor, roundFlag_, FLAG_STRAW_ONE_ACTOR)
FLAG_IS(isStrawOneActor, roundFlag_, FLAG_STRAW_ONE_ACTOR)
FLAG_SET(setStrawOneTarget, roundFlag_, FLAG_STRAW_ONE_TARGET)
FLAG_IS(isStrawOneTarget, roundFlag_, FLAG_STRAW_ONE_TARGET)
FLAG_SET(setStrawOneExec, roundFlag_, FLAG_STRAW_ONE_EXEC)
FLAG_IS(isStrawOneExec, roundFlag_, FLAG_STRAW_ONE_EXEC)
FLAG_SET(setManeMane, roundFlag_, FLAG_MANE_MANE)
FLAG_IS(isManeMane, roundFlag_, FLAG_MANE_MANE)
FLAG_IS(isSleepTurn, roundFlag_, FLAG_SLEEP_TURN)
FLAG_SET(setStatusChangeRelease, roundFlag_, FLAG_STATUS_CHANGE_RELEASE)
FLAG_IS(isStatusChangeRelease, roundFlag_, FLAG_STATUS_CHANGE_RELEASE)
FLAG_SET(setActionMultiple, roundFlag_, FLAG_ACTION_MULTIPLE)
FLAG_IS(isActionMultiple, roundFlag_, FLAG_ACTION_MULTIPLE)
FLAG_SET(setActionMultipleAnimation, roundFlag_, FLAG_ACTION_MULTIPLE_ANIMATION)
FLAG_IS(isActionMultipleAnimation, roundFlag_, FLAG_ACTION_MULTIPLE_ANIMATION)
FLAG_SET(setDeathForRing, roundFlag_, FLAG_DEATH_FOR_RING)
FLAG_IS(isDeathForRing, roundFlag_, FLAG_DEATH_FOR_RING)
FLAG_SET(setRoundAfterRecoveryAction, roundFlag_, FLAG_ROUND_AFTER_RECOVERY_ACTION)
FLAG_IS(isRoundAfterRecoveryAction, roundFlag_, FLAG_ROUND_AFTER_RECOVERY_ACTION)
FLAG_SET(setActionDisable, actorFlag_, FLAG_ACTION_DISABLE)
FLAG_IS(isActionDisable, actorFlag_, FLAG_ACTION_DISABLE)
FLAG_SET(setTsukon1, actorFlag_, FLAG_TSUKON1)
FLAG_IS(isTsukon1, actorFlag_, FLAG_TSUKON1)
FLAG_SET(setTsukon2, actorFlag_, FLAG_TSUKON2)
FLAG_IS(isTsukon2, actorFlag_, FLAG_TSUKON2)
FLAG_SET(setMiss, actorFlag_, FLAG_MISS)
FLAG_IS(isMiss, actorFlag_, FLAG_MISS)
FLAG_SET(setMonsterChange, actorFlag_, FLAG_MONSTER_CHANGE)
FLAG_IS(isMonsterChange, actorFlag_, FLAG_MONSTER_CHANGE)
FLAG_SET(setKillMyself, actorFlag_, FLAG_KILL_MYSELF)
FLAG_IS(isKillMyself, actorFlag_, FLAG_KILL_MYSELF)
FLAG_SET(setImmediateDeathItem, actorFlag_, FLAG_IMMEDIATE_DEATH_ITEM)
FLAG_IS(isImmediateDeathItem, actorFlag_, FLAG_IMMEDIATE_DEATH_ITEM)
FLAG_IS(isSelfImmolation, actorFlag_, FLAG_SELF_IMMOLATION)
FLAG_SET(setDisableTextureCache, actorFlag_, FLAG_DISABLE_TEXTURE_CACHE)
FLAG_IS(isCommandRandom, actorFlag_, FLAG_COMMAND_RANDOM)
FLAG_SET(setManemaneExec, roundFlag_, FLAG_MANEMANE_EXEC)
FLAG_IS(isManemaneExec, roundFlag_, FLAG_MANEMANE_EXEC)
FLAG_SET(setYamabikoHat, actorFlag_, FLAG_YAMABIKO_HAT)
FLAG_IS(isYamabikoHat, actorFlag_, FLAG_YAMABIKO_HAT)
FLAG_SET(setActionExec, actorFlag_, FLAG_ACTION_EXEC)
FLAG_SET(setNoExecMessage, actorFlag_, FLAG_NO_EXEC_MESSAGE)
FLAG_IS(isNoExecMessage, actorFlag_, FLAG_NO_EXEC_MESSAGE)
FLAG_SET(setNoExecMessage2, actorFlag_, FLAG_NO_EXEC_MESSAGE2)
FLAG_IS(isNoExecMessage2, actorFlag_, FLAG_NO_EXEC_MESSAGE2)
FLAG_SET(setMegazaruDanceSuccess, actorFlag_, FLAG_MEGAZARU_DANCE_SUCCESS)
FLAG_IS(isMegazaruDanceSuccess, actorFlag_, FLAG_MEGAZARU_DANCE_SUCCESS)
FLAG_SET(setMegazaruDanceExecute, actorFlag_, FLAG_MEGAZARU_DANCE_EXECUTE)
FLAG_IS(isMegazaruDanceExecute, actorFlag_, FLAG_MEGAZARU_DANCE_EXECUTE)
FLAG_SET(setParryExecute, actorFlag_, FLAG_PARRY_EXECUTE)
FLAG_IS(isParryExecute, actorFlag_, FLAG_PARRY_EXECUTE)
FLAG_SET(setParrySuccess, actorFlag_, FLAG_PARRY_SUCCESS)
FLAG_IS(isParrySuccess, actorFlag_, FLAG_PARRY_SUCCESS)
FLAG_SET(setActionAnimationDisable, actorFlag_, FLAG_ACTION_ANIMATION_DISABLE)
FLAG_IS(isActionAnimationDisable, actorFlag_, FLAG_ACTION_ANIMATION_DISABLE)
FLAG_SET(setMagicDisable, actorFlag_, FLAG_MAGIC_DISABLE)
FLAG_IS(isMagicDisable, actorFlag_, FLAG_MAGIC_DISABLE)
FLAG_SET(setActorJouk, actorFlag_, FLAG_ACTOR_JOUK)
FLAG_IS(isActorJouk, actorFlag_, FLAG_ACTOR_JOUK)
FLAG_SET(setMahokantaCounter, actorFlag_, FLAG_MAHOKANTA_COUNTER)
FLAG_SET(setActionDestroy, actorFlag_, FLAG_ACTION_DESTROY)
FLAG_IS(isActionDestroy, actorFlag_, FLAG_ACTION_DESTROY)
FLAG_SET(setNotEnoughMp, actorFlag_, FLAG_NOT_ENOUGH_MP)
FLAG_IS(isNotEnoughMp, actorFlag_, FLAG_NOT_ENOUGH_MP)
FLAG_SET(setMultiAttack, actionFlag_, FLAG_MULTI_ATTACK)
FLAG_IS(isMultiAttack, actionFlag_, FLAG_MULTI_ATTACK)
FLAG_SET(setKaishin, actionFlag_, FLAG_KAISHIN)
FLAG_IS(isKaishin, actionFlag_, FLAG_KAISHIN)
FLAG_SET(setSoundKaishin, actionFlag_, FLAG_SOUND_KAISHIN)
FLAG_IS(isSoundKaishin, actionFlag_, FLAG_SOUND_KAISHIN)
FLAG_SET(setSoundTsukon, actionFlag_, FLAG_SOUND_TSUKON)
FLAG_IS(isSoundTsukon, actionFlag_, FLAG_SOUND_TSUKON)
FLAG_SET(setPrayRingBreak, actionFlag_, FLAG_PRAY_RING_BREAK)
FLAG_IS(isPrayRingBreak, actionFlag_, FLAG_PRAY_RING_BREAK)
FLAG_SET(setActionDefenceSuccess, actionFlag_, FLAG_ACTION_DEFENCE_SUCCESS)
FLAG_IS(isActionDefenceSuccess, actionFlag_, FLAG_ACTION_DEFENCE_SUCCESS)
FLAG_SET(setManusaFailed, targetFlag_, FLAG_MANUSA_FAILED)
FLAG_IS(isManusaFailed, targetFlag_, FLAG_MANUSA_FAILED)
FLAG_SET(setAstoronFailed, actionFlag_, FLAG_ASTORON_FAILED)
FLAG_IS(isAstoronFailed, actionFlag_, FLAG_ASTORON_FAILED)
FLAG_SET(setConditionAliveAction, actionFlag_, FLAG_CONDITION_ALIVE_ACTION)
FLAG_SET(setZaoraruFailed, actionFlag_, FLAG_ZAORARU_FAILED)
FLAG_IS(isZaoraruFailed, actionFlag_, FLAG_ZAORARU_FAILED)
FLAG_SET(setConditionAlive, targetFlag_, FLAG_CONDITION_ALIVE)
FLAG_IS(isConditionAlive, targetFlag_, FLAG_CONDITION_ALIVE)
FLAG_SET(setConditionDeath, targetFlag_, FLAG_CONDITION_DEATH)
FLAG_IS(isConditionDeath, targetFlag_, FLAG_CONDITION_DEATH)
FLAG_SET(setConditionSpazz, targetFlag_, FLAG_CONDITION_SPAZZ)
FLAG_IS(isConditionSpazz, targetFlag_, FLAG_CONDITION_SPAZZ)
FLAG_SET(setConditionSleep, targetFlag_, FLAG_CONDITION_SLEEP)
FLAG_IS(isConditionSleep, targetFlag_, FLAG_CONDITION_SLEEP)
FLAG_SET(setConditionMP0, targetFlag_, FLAG_CONDITION_MP0)
FLAG_IS(isConditionMP0, targetFlag_, FLAG_CONDITION_MP0)
FLAG_SET(setConditionManusa, targetFlag_, FLAG_CONDITION_MANUSA)
FLAG_IS(isConditionManusa, targetFlag_, FLAG_CONDITION_MANUSA)
FLAG_SET(setTargetJouk, targetFlag_, FLAG_TARGET_JOUK)
FLAG_IS(isTargetJouk, targetFlag_, FLAG_TARGET_JOUK)
FLAG_SET(setTargetJoukForTest, targetFlag_, FLAG_TARGET_JOUK_FOR_TEST)
FLAG_SET(setRebirth, targetFlag_, FLAG_REBIRTH)
FLAG_IS(isRebirth, targetFlag_, FLAG_REBIRTH)
FLAG_SET(setImmidiateDeath, targetFlag_, FLAG_IMMIDIATE_DEATH)
FLAG_IS(isImmidiateDeath, targetFlag_, FLAG_IMMIDIATE_DEATH)
FLAG_SET(setMosyasRelease, targetFlag_, FLAG_MOSYAS_RELEASE)
FLAG_IS(isMosyasRelease, targetFlag_, FLAG_MOSYAS_RELEASE)
FLAG_SET(setMegazaruRebirth, targetFlag_, FLAG_MEGAZARU_REBIRTH)
FLAG_IS(isMegazaruRebirth, targetFlag_, FLAG_MEGAZARU_REBIRTH)
FLAG_SET(setMosyasStart, targetFlag_, FLAG_MOSYAS_START)
FLAG_IS(isMosyasStart, targetFlag_, FLAG_MOSYAS_START)
FLAG_SET(setAnimationDamage, targetFlag_, FLAG_ANIMATION_DAMAGE)
FLAG_IS(isAnimationDamage, targetFlag_, FLAG_ANIMATION_DAMAGE)
FLAG_SET(setAnimationImmidiateDeath, targetFlag_, FLAG_ANIMATION_IMMIDIATE_DEATH)
FLAG_IS(isAnimationImmidiateDeath, targetFlag_, FLAG_ANIMATION_IMMIDIATE_DEATH)
FLAG_SET(setAnimationDisappear, targetFlag_, FLAG_ANIMATION_DISAPPEAR)
FLAG_IS(isAnimationDisappear, targetFlag_, FLAG_ANIMATION_DISAPPEAR)
FLAG_IS(isAnimationEscape, targetFlag_, FLAG_ANIMATION_ESCAPE)
FLAG_SET(setAnimationRebirth, targetFlag_, FLAG_ANIMATION_REBIRTH)
FLAG_IS(isAnimationRebirth, targetFlag_, FLAG_ANIMATION_REBIRTH)
FLAG_SET(setMahokantaDeath, targetFlag_, FLAG_MAHOKANTA_DEATH)
FLAG_IS(isMahokantaDeath, targetFlag_, FLAG_MAHOKANTA_DEATH)
FLAG_SET(setParadhinImmidiateDeath, targetFlag_, FLAG_PARADHIN_IMMIDIATE_DEATH)
FLAG_IS(isParadhinImmidiateDeath, targetFlag_, FLAG_PARADHIN_IMMIDIATE_DEATH)
FLAG_SET(setDamage, targetFlag_, FLAG_DAMAGE)

THUMB void status::HaveStatusInfo::setDrawCtrlId(int ctrl)
{
    if (ctrl == -1) {
        haveStatus_.getHp();
    }
    drawCtrlId_ = ctrl;
}

THUMB void status::HaveStatusInfo::releaseMosyas()
{
    int hp = haveStatus_.getHp();
    int mp = haveStatus_.getMp();
    haveStatus_.setup(index_, false);
    if (noDamage_ == 0) {
        haveStatus_.setHp(hp);
        execDeath();
    }
    if (noDamage_ == 0) {
        haveStatus_.setMp(mp);
    }
}

THUMB void status::HaveStatusInfo::execStartOfBattle()
{
    battleFlag_.clear();
    specialTargetCount_ = 0;
    effectValueMax_ = 0;
    effectValueMin_ = 0;
    effectValueCount_ = 0;
    if (statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_WALK_SLEEP)) {
        statusChange_.setup(dq6::level::ActionParam::ACTIONTYPE_NEMURI, false);
        statusChange_.setTurn(dq6::level::ActionParam::ACTIONTYPE_NEMURI, 2);
    }
}

THUMB void status::HaveStatusInfo::execEndOfBattle()
{
    battleFlag_.clear();
    roundFlag_.clear();
    actorFlag_.clear();
    actionFlag_.clear();
    targetFlag_.clear();
    actionDefence_.execEndOfBattle();
    defenceAdd2_ = 0;
    agilityChange_ = 0;
    joukCount_ = 0;
    damagedCount_ = 0;
}

THUMB void status::HaveStatusInfo::execStartOfRound()
{
    roundFlag_.clear();
}

THUMB void status::HaveStatusInfo::execEndOfRound()
{
    roundFlag_.clear();
    battleFlag_.remove(FLAG_STRAW_ONE_SELECT_TARGET);
}

THUMB void status::HaveStatusInfo::execStartOfActor()
{
    actorFlag_.clear();
}

THUMB void status::HaveStatusInfo::execStartOfAction()
{
    actionFlag_.clear();
}

THUMB void status::HaveStatusInfo::execStartOfTarget()
{
}

THUMB void status::HaveStatusInfo::execEndOfTarget()
{
    targetFlag_.clear();
}

THUMB bool status::HaveStatusInfo::isActionEnable()
{
    if (isDeath()) {
        return false;
    }
    if (statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_NEMURI)) {
        return false;
    }
    if (statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHI)) {
        return false;
    }
    if (statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_ASTORON)) {
        return false;
    }
    if (statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_PATH_1)) {
        return false;
    }
    if (statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_DORAGORAM)) {
        return false;
    }
    if (statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_SPIRIT_SONG)) {
        return false;
    }
    return true;
}

THUMB bool status::HaveStatusInfo::isActionEnableWithoutDragoram()
{
    if (isDeath()) {
        return false;
    }
    if (statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_NEMURI)) {
        return false;
    }
    if (statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHI)) {
        return false;
    }
    if (characterType_ == PLAYER) {
        if (statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_ASTORON)) {
            return false;
        }
    } else {
        if (statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_ASTORON2)) {
            return false;
        }
    }
    if (statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_PATH_1)) {
        return false;
    }
    return true;
}

THUMB bool status::HaveStatusInfo::isActionEnableForMacro()
{
    if (isDeath()) {
        return false;
    }
    if (statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_NEMURI)) {
        return false;
    }
    if (statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_MAHI)) {
        return false;
    }
    if (characterType_ == PLAYER) {
        if (statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_ASTORON)) {
            return false;
        }
    } else {
        if (statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_ASTORON2)) {
            return false;
        }
    }
    if (statusChange_.isEnable(dq6::level::ActionParam::ACTIONTYPE_PATH_1)) {
        return false;
    }
    return true;
}

// Mane Mane copies the players' and the monsters' version of the same action
THUMB int status::HaveStatusInfo::getManeManeActionIndex()
{
    if (maneManeActionIndex_ == 0x5e && characterType_ == MONSTER) {
        maneManeActionIndex_ = 0x10b;
    }
    if (maneManeActionIndex_ == 0x10b && characterType_ == PLAYER) {
        maneManeActionIndex_ = 0x5e;
    }
    return maneManeActionIndex_;
}
