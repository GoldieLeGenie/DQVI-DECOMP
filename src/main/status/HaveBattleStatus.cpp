#include "main/status/HaveBattleStatus.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/leveldata/MonsterData.hpp"
#include "main/leveldata/CharacterInitData.hpp"
#include "main/dss/RandomGenerator.hpp"
#pragma always_inline off

inline unsigned short dq6::level::CharacterInitData::getActionMonsterID()
{
    return actionMonsterID;
}

inline char dq6::level::MonsterData::getFocus()
{
    return (byte_1 & 0x80) >> 7;
}

inline char dq6::level::MonsterData::getSlime()
{
    return byte_2 & 0x1;
}

inline char dq6::level::MonsterData::getInteger()
{
    return (byte_2 & 0x6) >> 1;
}

inline char dq6::level::MonsterData::getTimes()
{
    return (byte_2 & 0x18) >> 3;
}

inline char dq6::level::MonsterData::getAvoid()
{
    return byte_3 & 0x3;
}

inline char dq6::level::MonsterData::getInit()
{
    return (byte_3 & 0xC) >> 2;
}

inline char dq6::level::MonsterData::getInitRatio()
{
    return (byte_3 & 0x30) >> 4;
}

inline char dq6::level::MonsterData::getDragon()
{
    return byte_9 & 0x3;
}

inline char dq6::level::MonsterData::getMetal()
{
    return (byte_9 & 0xC) >> 2;
}

inline char dq6::level::MonsterData::getZombi()
{
    return byte_10 & 0x3;
}

inline char dq6::level::MonsterData::getAir()
{
    return (byte_11 & 0xC) >> 2;
}

inline dq6::level::CharacterInitData* dq6::level::CharacterInitData::getRecord(int index)
{
    return (CharacterInitData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::MonsterData* dq6::level::MonsterData::getRecord(int index)
{
    return (MonsterData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline status::StatusChange& status::HaveStatusInfo::getStatusChange()
{
    return statusChange_;
}

using namespace dq6::level;

THUMB status::HaveBattleStatus::HaveBattleStatus() : originalIndex_(0), originalType_(PLAYER), haveStatusInfo_(NULL)
{
}

THUMB status::HaveBattleStatus::~HaveBattleStatus()
{
}

THUMB void status::HaveBattleStatus::setup(CharacterType type, int index)
{
    index_ = index;
    type_ = type;
    if (type == PLAYER) {
        monsterIndexForNpc_ = CharacterInitData::getRecord(index_)->getActionMonsterID();
        if (monsterIndexForNpc_ != 0) {
            index_ = monsterIndexForNpc_;
            type_ = MONSTER;
        }
    }
    change_ = false;
    if (type == PLAYER) {
        setupPlayer();
    }
    if (type_ == MONSTER) {
        setupMonster();
    }
}

THUMB void status::HaveBattleStatus::setupPlayer()
{
    brains_ = 0;
    dragon_ = 0;
    metal_ = 0;
    zombi_ = 0;
    air_ = 0;
    slime_ = 0;
    jouk_ = 1;
    multi_ = 0;
}

THUMB void status::HaveBattleStatus::setupMonster()
{
    brains_ = MonsterData::getRecord(index_)->getInteger();
    multi_ = MonsterData::getRecord(index_)->getTimes();
    multiCount_ = 0;
    multiCount2_ = 0;
    crossFire_ = MonsterData::getRecord(index_)->getFocus();
    crossFireTarget_ = -1;
    dragon_ = MonsterData::getRecord(index_)->getDragon();
    metal_ = MonsterData::getRecord(index_)->getMetal();
    zombi_ = MonsterData::getRecord(index_)->getZombi();
    air_ = MonsterData::getRecord(index_)->getAir();
    slime_ = MonsterData::getRecord(index_)->getSlime();
    jouk_ = MonsterData::getRecord(index_)->getAvoid();
}

THUMB void status::HaveBattleStatus::setStartStatus()
{
    int rate = MonsterData::getRecord(index_)->getInitRatio();
    bool setup = false;
    switch (rate) {
    case 0:
        setup = false;
        break;
    case 1:
        if (DssRand::rand(4) == 0) {
            setup = true;
        }
        break;
    case 2:
        if (DssRand::rand(2) == 0) {
            setup = true;
        }
        break;
    case 3:
        setup = true;
        break;
    }
    if (setup) {
        switch (MonsterData::getRecord(index_)->getInit()) {
        case 0:
            haveStatusInfo_->getStatusChange().setup(ActionParam::ACTIONTYPE_NEMURI, true);
            break;
        case 1:
            haveStatusInfo_->getStatusChange().setup(0x1F, true);
            break;
        }
    }
}

THUMB void status::HaveBattleStatus::newBaseChangeMonster(int index)
{
    multiCount2_ = 0;
    index_ = index;
    if (type_ == PLAYER) {
        haveStatusInfo_->setupStatus(index_, true);
        setupMonster();
    } else if (type_ == MONSTER) {
        haveStatusInfo_->setupStatus(index, false);
        setupMonster();
    }
}

THUMB void status::HaveBattleStatus::newBaseChangeMonsterDragoram(int index)
{
    if (!change_) {
        originalIndex_ = index_;
        originalType_ = type_;
    }
    index_ = index;
    type_ = MONSTER;
    if (type_ == MONSTER) {
        haveStatusInfo_->setupActionDefence(index, false);
        setupMonster();
    }
    change_ = true;
}

THUMB void status::HaveBattleStatus::newBaseChangeMonsterDragoramReverse()
{
    change_ = false;
    index_ = originalIndex_;
    type_ = originalType_;
    if (type_ == PLAYER) {
        haveStatusInfo_->setupActionDefence();
        brains_ = 0;
    } else if (type_ == MONSTER) {
        haveStatusInfo_->setupActionDefence(index_, false);
        setupMonster();
        brains_ = 0;
    }
}

THUMB bool status::HaveBattleStatus::isJouk()
{
    switch (jouk_) {
    case 0:
        return false;
    case 1:
        if (DssRand::rand(64) <= 0) {
            return true;
        }
        return false;
    case 2:
        if (DssRand::rand(16) <= 0) {
            return true;
        }
        return false;
    case 3:
        if (DssRand::rand(4) <= 0) {
            return true;
        }
        return false;
    case 4:
        return false;
    }
    return false;
}

THUMB void status::HaveBattleStatus::execStartOfRound()
{
    multiTurnCount_ = 0;
    multiExecCount_ = 0;
}

THUMB void status::HaveBattleStatus::setMultiAction()
{
    multiCount2_++;
}

THUMB bool status::HaveBattleStatus::isMultiAction()
{
    bool ret = false;
    switch (multi_) {
    case 0:
        multiCount_ = 0;
        break;
    case 1:
        if (multiTurnCount_ == 0 && DssRand::rand(2) != 0) {
            ret = true;
        }
        break;
    case 2:
        ret = true;
        break;
    case 3:
        if (multiCount_ < 2) {
            ret = true;
        }
        break;
    case 4:
        switch (multiCount2_ % 3) {
        case 0:
            ret = true;
            break;
        case 1:
            break;
        case 2:
            ret = true;
            break;
        }
        break;
    case 5:
        break;
    case 6:
        switch (multiCount2_ % 3) {
        case 0:
            break;
        case 1:
            ret = true;
            break;
        case 2:
            break;
        }
        break;
    }
    multiTurnCount_++;
    return ret;
}
