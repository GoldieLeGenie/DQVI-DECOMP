#include "main/status/BattleResult.hpp"
#include "main/leveldata/MonsterData.hpp"
#include "main/leveldata/BookData.hpp"

namespace dss {
    template <typename T> inline T max(T a, T b)
    {
        return (a > b) ? a : b;
    }

    template <typename T> inline T min(T a, T b)
    {
        return (a < b) ? a : b;
    }

    template <typename T> inline T clamp(T a, T b, T c)
    {
        return min(max(a, b), c);
    }
}

inline unsigned short dq6::level::BookData::getIndex()
{
    return index;
}

inline unsigned short dq6::level::MonsterData::getMoney()
{
    return money;
}

inline unsigned short dq6::level::MonsterData::getExp()
{
    return exp;
}

inline unsigned short dq6::level::MonsterData::getItem()
{
    return item;
}

inline unsigned int ExcelBinaryData::getRecordCount()
{
    return record_;
}

inline unsigned int dq6::level::BookData::getArraySize()
{
    return binary_.getRecordCount();
}

inline dq6::level::BookData* dq6::level::BookData::getRecord(int index)
{
    return (BookData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::MonsterData* dq6::level::MonsterData::getRecord(int index)
{
    return (MonsterData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

// the encount flags are built by their own constructor
#pragma dont_inline on
THUMB status::BattleResult::BattleResult()
{
}
#pragma dont_inline reset

THUMB status::BattleResult::~BattleResult()
{
}

THUMB void status::BattleResult::initialize()
{
    for (int i = 0; i < 197; i++) {
        result_[i].monsterCount_ = 0;
        result_[i].itemCount_ = 0;
        result_[i].level_ = 0;
        setMonsterEncount(i, false);
    }
    playerVictory_ = 0;
    playerDemolition_ = 0;
    playerDemolitionMessage_ = 2;
    disablePlayerDemolition_ = 0;
    battleExecute_ = 0;
    demolitionPartyTalk_ = 0;
    firstAttack_ = 2;
    battleTurnCount_ = 0;
}

THUMB void status::BattleResult::addMonsterCount(int index)
{
    result_[index].monsterCount_++;
    result_[index].monsterCount_ = dss::clamp<unsigned short>(result_[index].monsterCount_, 0, 999);
}

THUMB void status::BattleResult::addMonsterItemCount(int index)
{
    result_[index].itemCount_++;
    result_[index].itemCount_ = dss::clamp<unsigned short>(result_[index].itemCount_, 0, 999);
}

THUMB unsigned int status::BattleResult::getMonsterExp(int index)
{
    return dq6::level::MonsterData::getRecord(dq6::level::BookData::getRecord(index + 1)->getIndex())->getExp();
}

THUMB unsigned int status::BattleResult::getMonsterGold(int index)
{
    return dq6::level::MonsterData::getRecord(dq6::level::BookData::getRecord(index + 1)->getIndex())->getMoney();
}

THUMB void status::BattleResult::regenesisMonsterLevel(int index, unsigned char level)
{
    if (result_[index].level_ == 0) {
        result_[index].level_ = level;
        result_[index].level_ = dss::clamp<unsigned int>(result_[index].level_, 1, 99);
    }
}

THUMB void status::BattleResult::setMonsterEncount(unsigned int index, bool flag)
{
    if (flag == true) {
        encountFlag_.flag_[index >> 5].flag_ |= 1 << (index & 0x1f);
    } else {
        encountFlag_.flag_[index >> 5].flag_ &= ~(1 << (index & 0x1f));
    }
}

THUMB bool status::BattleResult::isMonsterEncount(unsigned int index)
{
    if (index > 197) {
        return false;
    }
    return encountFlag_.flag_[index >> 5].check(1 << (index & 0x1f));
}

THUMB int status::BattleResult::getMonsterEncountCount()
{
    int count = 0;
    for (unsigned int i = 0; i < 197; i++) {
        if (encountFlag_.flag_[i >> 5].check(1 << (i & 0x1f)) == true) {
            count++;
        }
    }
    return count;
}

// getMonsterExp/getMonsterGold are called, not inlined
#pragma dont_inline on
THUMB unsigned int status::BattleResult::getMonsterTotalExp(int index)
{
    return getMonsterExp(index) * result_[index].monsterCount_;
}

THUMB unsigned int status::BattleResult::getMonsterTotalGold(int index)
{
    return getMonsterGold(index) * result_[index].monsterCount_;
}

#pragma dont_inline reset

THUMB short status::BattleResult::getMonsterItemIndex(int index)
{
    short item = -1;
    int monsterIndex = dq6::level::BookData::getRecord(index + 1)->getIndex();
    if (monsterIndex == -1) {
        return 0;
    }
    if (result_[index].itemCount_ == 0) {
        if (result_[index].monsterCount_ > 10) {
            item = dq6::level::MonsterData::getRecord(monsterIndex)->getItem();
        }
    } else {
        item = dq6::level::MonsterData::getRecord(monsterIndex)->getItem();
    }
    return item;
}

THUMB int status::BattleResult::getMonsterIndex(int index)
{
    return dq6::level::BookData::getRecord(index + 1)->getIndex();
}

THUMB int status::BattleResult::getMonsterBookIndex(int monsterIndex)
{
    unsigned int max = dq6::level::BookData::getArraySize();
    int i = 0;
    while (i < max) {
        if (monsterIndex == dq6::level::BookData::getRecord(i)->getIndex()) {
            return i - 1;
        }
        i++;
    }
    return -1;
}

THUMB void status::BattleResult::setDisablePlayerDemolition(int flag)
{
    disablePlayerDemolition_ = flag;
}

THUMB int status::BattleResult::isDisablePlayerDemolition()
{
    return disablePlayerDemolition_;
}
