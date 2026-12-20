#include "ov000/status/MonsterStatus.hpp"
#include "main/dss/RandomGenerator.hpp"
#include "main/leveldata/CharacterInitData.hpp"

#pragma always_inline off

using dq6::level::MonsterData;
using dq6::level::CharacterInitData;

inline MonsterData* MonsterData::getRecord(int index)
{
    return (MonsterData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline CharacterInitData* CharacterInitData::getRecord(int index)
{
    return (CharacterInitData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo() { return haveStatusInfo_; }
inline status::HaveStatus& status::HaveStatusInfo::getHaveStatus() { return haveStatus_; }
inline status::HaveMonsterAction& status::CharacterStatus::getHaveMonsterAction() { return haveMonsterAction_; }
inline status::HaveAction& status::HaveStatusInfo::getHaveAction() { return haveAction_; }
inline int status::HaveStatus::getMonsterKind() const { return monsterId_; }

inline void status::ActionDefence::setChangeUp(int value)
{
    changeUp_ = value;
    if (value) {
        changeDown_ = 0;
    }
}

inline void status::ActionDefence::setChangeDown(int value)
{
    changeDown_ = value;
    if (value) {
        changeUp_ = 0;
    }
}

namespace status {
static MonsterData* monsterData_;
}

THUMB status::MonsterStatus::MonsterStatus()
{
    eventFlag_.clear();
}

THUMB status::MonsterStatus::~MonsterStatus()
{
}

THUMB void status::MonsterStatus::setup(int monsterGroup, int monsterIndex, int sortIndex)
{
    sortIndex_ = sortIndex;
    CharacterStatus::setup(MONSTER, monsterGroup, monsterIndex);
    flag_.clear();
    if (monsterIndex == 0xee) {
        getHaveStatusInfo().setDeathLessly(true);
    }
    if (monsterIndex == 0xef) {
        getHaveStatusInfo().setDeathLessly(true);
    }
    if (monsterIndex == 0xf0) {
        getHaveStatusInfo().setDeathLessly(true);
    }
    if (monsterIndex == 0xf1) {
        getHaveStatusInfo().setDeathLessly(true);
    }
}

THUMB void status::MonsterStatus::cleanup()
{
    characterIndex_ = -1;
}

THUMB bool status::MonsterStatus::isEnable()
{
    if (characterIndex_ != -1) {
        return true;
    }
    return false;
}

THUMB bool status::MonsterStatus::isBattleEnable()
{
    if (characterIndex_ == -1) {
        return false;
    }
    if (getHaveStatusInfo().isDeath()) {
        return false;
    }
    return true;
}

THUMB bool status::MonsterStatus::isBeingEnable()
{
    if (characterIndex_ != -1) {
        return true;
    }
    return false;
}

THUMB int status::MonsterStatus::getDropItem()
{
    return getDropItem(characterIndex_);
}

THUMB int status::MonsterStatus::getDropItem(int monsterIndex)
{
    monsterData_ = MonsterData::getRecord(monsterIndex);
    int itemIndex = monsterData_->item;
    int ret = 0;
    switch ((char)(monsterData_->byte_12 & 0xf)) {
    case 0:
        ret = 0;
        break;
    case 1:
        ret = itemIndex;
        break;
    case 2:
        if (DssRand::rand(8) == 0) {
            ret = itemIndex;
        }
        break;
    case 3:
        if (DssRand::rand(16) == 0) {
            ret = itemIndex;
        }
        break;
    case 4:
        if (DssRand::rand(32) == 0) {
            ret = itemIndex;
        }
        break;
    case 5:
        if (DssRand::rand(64) == 0) {
            ret = itemIndex;
        }
        break;
    case 6:
        if (DssRand::rand(128) == 0) {
            ret = itemIndex;
        }
        break;
    case 7:
        if (DssRand::rand(256) == 0) {
            ret = itemIndex;
        }
        break;
    case 8:
        if (DssRand::rand(4096) == 0) {
            ret = itemIndex;
        }
        break;
    }
    return ret;
}

THUMB int status::MonsterStatus::getStealItem(int monsterIndex, int rate)
{
    monsterData_ = MonsterData::getRecord(monsterIndex);
    int itemIndex = monsterData_->item;
    int ret = 0;
    switch ((char)(monsterData_->byte_12 & 0xf)) {
    case 0:
        ret = 0;
        break;
    case 1:
        ret = itemIndex;
        break;
    case 2:
        if (DssRand::rand(16) < rate) {
            ret = itemIndex;
        }
        break;
    case 3:
        if (DssRand::rand(24) < rate) {
            ret = itemIndex;
        }
        break;
    case 4:
        if (DssRand::rand(40) < rate) {
            ret = itemIndex;
        }
        break;
    case 5:
        if (DssRand::rand(72) < rate) {
            ret = itemIndex;
        }
        break;
    case 6:
        if (DssRand::rand(136) < rate) {
            ret = itemIndex;
        }
        break;
    case 7:
        if (DssRand::rand(264) < rate) {
            ret = itemIndex;
        }
        break;
    case 8:
        if (DssRand::rand(4104) < rate) {
            ret = itemIndex;
        }
        break;
    }
    if (rate == 9) {
        ret = itemIndex;
    }
    return ret;
}

THUMB void status::MonsterStatus::print()
{
}

THUMB void status::MonsterStatus::printAction()
{
}

THUMB void status::MonsterStatus::naturalRecovery()
{
    if (getHaveStatusInfo().isDeath()) {
        return;
    }
    monsterData_ = MonsterData::getRecord(characterIndex_);
    int hp = 0;
    switch ((char)((monsterData_->byte_2 & 0x60) >> 5)) {
    case 0:
        hp = 0;
        break;
    case 1:
        hp = DssRand::rand(9) + 16;
        break;
    case 2:
        hp = DssRand::rand(13) + 44;
        break;
    case 3:
        hp = DssRand::rand(21) + 90;
        break;
    }
    getHaveStatusInfo().addHp(hp);
}

THUMB void status::MonsterStatus::execStartOfRound()
{
    setSelectCommand((SelectCommand)6, 0);
}

THUMB bool status::MonsterStatus::isDeathDisable()
{
    return false;
}

THUMB void status::MonsterStatus::execMosyas(CharacterStatus* target)
{
    getHaveStatusInfo().setDisableTextureCache(true);
    setMosyasChange(target);
    mosyasIndex_ = target->getHaveStatusInfo().haveStatus_.playerIndex_;
    getHaveStatusInfo().statusChange_.setup(dq6::level::ActionParam::ACTIONTYPE_MOSYASU, false);
    getHaveStatusInfo().setMosyasStart(true);
}

#pragma always_inline on
THUMB void status::MonsterStatus::setMosyasChange(CharacterStatus* target)
{
    int hp = getHaveStatusInfo().getHp();
    int hpMax = getHaveStatusInfo().getHpMax();
    int mp = getHaveStatusInfo().getMp();
    int mpMax = getHaveStatusInfo().getMpMax();
    int exp = getHaveStatusInfo().haveStatus_.exp_;
    int gold = getHaveStatusInfo().haveStatus_.gold_;
    short defence = getHaveStatusInfo().getDefence(0);
    getHaveStatusInfo().setMosyasStart(true);
    getHaveStatusInfo().setMosyasExec(true);
    target->getHaveStatusInfo().setMosyasTarget(true);
    mosyasTarget_ = target;
    mosyasMonsterIndex_ = CharacterInitData::getRecord(target->getHaveStatusInfo().haveStatus_.playerIndex_)->mosyasMonster;
    getHaveStatusInfo().getHaveStatus() = target->getHaveStatusInfo().getHaveStatus();
    getHaveStatusInfo().haveStatus_.baseStatus_.strength_ = target->getHaveStatusInfo().getAttack(0);
    int targetDefence = target->getHaveStatusInfo().getDefence(0);
    if (targetDefence <= 0) {
        targetDefence = 0;
    }
    if (targetDefence >= defence + 200) {
        targetDefence = defence + 200;
    }
    getHaveStatusInfo().haveStatus_.baseStatus_.protection_ = targetDefence;
    getHaveStatusInfo().haveStatus_.baseStatus_.agility_ = target->getHaveStatusInfo().getAgility(0);
    getHaveStatusInfo().haveStatus_.baseStatus_.wisdom_ = target->getHaveStatusInfo().getWisdom(0);
    getHaveStatusInfo().haveStatus_.baseStatus_.cool_ = target->getHaveStatusInfo().getCool(0);
    getHaveStatusInfo().getHaveAction() = target->getHaveStatusInfo().getHaveAction();
    int changeUp = getHaveStatusInfo().actionDefence_.changeUp_;
    int monsterIndex = getHaveStatusInfo().getHaveStatus().getMonsterKind();
    int changeDown = getHaveStatusInfo().actionDefence_.changeDown_;
    if (target->getHaveStatusInfo().actionDefence_.characterType_ == PLAYER) {
        getHaveStatusInfo().actionDefence_.setup(monsterIndex, PLAYER);
    } else {
        getHaveStatusInfo().actionDefence_.setup(monsterIndex, MONSTER);
    }
    getHaveStatusInfo().actionDefence_.setChangeUp(changeUp);
    getHaveStatusInfo().actionDefence_.setChangeDown(changeDown);
    haveMonsterAction_ = target->getHaveMonsterAction();
    haveMonsterAction_.haveStatusInfo_ = &getHaveStatusInfo();
    haveMonsterAction_.type_ = MONSTER;
    haveMonsterAction_.brains_ = 2;
    haveMonsterAction_.setActionIndex(0x29);
    haveBattleStatus_.setup(target->haveBattleStatus_.type_, target->haveBattleStatus_.index_);
    haveBattleStatus_.brains_ = 2;
    getHaveStatusInfo().haveStatus_.command_ = 1;
    if (target->characterIndex_ == 8) {
        haveBattleStatus_.dragon_ = 1;
    }
    getHaveStatusInfo().setHpMax(hpMax);
    getHaveStatusInfo().setHp(hp);
    getHaveStatusInfo().setMpMax(mpMax);
    getHaveStatusInfo().setMp(mp);
    getHaveStatusInfo().haveStatus_.setExp(exp);
    getHaveStatusInfo().haveStatus_.gold_ = gold;
}

#pragma always_inline off
THUMB void status::MonsterStatus::setMosyasRelease()
{
    getHaveStatusInfo().statusChange_.release(dq6::level::ActionParam::ACTIONTYPE_MOSYASU);
    mosyasTarget_->getHaveStatusInfo().setMosyasTarget(false);
    mosyasTarget_ = 0;
    getHaveStatusInfo().setMosyasExec(false);
    getHaveStatusInfo().releaseMosyas();
    int group = haveMonsterAction_.groupIndex_;
    haveBattleStatus_.setup(MONSTER, characterIndex_);
    getHaveStatusInfo().actionDefence_.setup(characterIndex_, MONSTER);
    haveMonsterAction_.setup(MONSTER, group, characterIndex_);
    haveMonsterAction_.haveStatusInfo_ = &getHaveStatusInfo();
    getHaveStatusInfo().setMosyasRelease(true);
    if (getHaveStatusInfo().isDeath()) {
        getHaveStatusInfo().setMosyasRelease(false);
    }
}

THUMB void status::MonsterStatus::setTakeUpMonsterDrop(bool flag)
{
    if (flag) {
        flag_.set(FLAG_TAKE_UP_MONSTER_DROP);
    } else {
        flag_.remove(FLAG_TAKE_UP_MONSTER_DROP);
    }
}

THUMB bool status::MonsterStatus::isTakeUpMonsterDrop()
{
    return flag_.check(FLAG_TAKE_UP_MONSTER_DROP);
}

THUMB void status::MonsterStatus::changeMonsterWithHPMP(int monsterIndex)
{
    int hp = getHaveStatusInfo().getHp();
    int mp = getHaveStatusInfo().getMp();
    setup(characterGroup_, monsterIndex, sortIndex_);
    getHaveStatusInfo().setHp(hp);
    getHaveStatusInfo().setMp(mp);
}
