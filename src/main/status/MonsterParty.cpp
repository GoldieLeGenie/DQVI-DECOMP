#include "ov000/status/MonsterParty.hpp"
#include "main/dss/RandomGenerator.hpp"

#pragma always_inline off

inline status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo() { return haveStatusInfo_; }
inline int status::MonsterStatus::getMonsterIndex() { return characterIndex_; }
inline int status::MonsterStatus::getMonsterGroup() { return characterGroup_; }

int status::MonsterParty::sortCountEnable_ = 1;
int status::MonsterParty::sortIndex_[SORT_MAX] = { -1, -1, -1, -1, -1, -1, -1, -1 };

THUMB status::MonsterParty::MonsterParty()
{
}

THUMB int status::MonsterParty::add(int monsterGroup, int monsterIndex, bool flag)
{
    int sortIndex = getSortIndex(monsterIndex);
    for (int i = 0; i < MONSTER_MAX; i++) {
        if (!monster_[i].isEnable()) {
            monster_[i].setup(monsterGroup, monsterIndex, sortIndex);
            monster_[i].arrayIndex_ = i;
            monster_[i].ctrlId_ = i;
            monster_[i].getHaveStatusInfo().setDrawCtrlId(i);
            return i;
        }
    }
    return -1;
}

THUMB void status::MonsterParty::del(int ctrl)
{
    if (monster_[ctrl].isEnable()) {
        monster_[ctrl].cleanup();
    }
}

THUMB void status::MonsterParty::del(MonsterStatus* monster)
{
    for (int i = 0; i < MONSTER_MAX; i++) {
        if (&monster_[i] == monster) {
            if (monster_[i].isEnable()) {
                monster_[i].cleanup();
            }
            return;
        }
    }
}

THUMB void status::MonsterParty::clear()
{
    for (int i = 0; i < MONSTER_MAX; i++) {
        if (monster_[i].isEnable()) {
            del(i);
        }
    }
    dropItem_ = 0;
    dropFlag_ = 0;
    initializeSortIndex();
}

THUMB int status::MonsterParty::getCount()
{
    monsterCount_ = 0;
    for (int i = 0; i < MONSTER_MAX; i++) {
        if (monster_[i].isEnable()) {
            monsterCount_++;
        }
    }
    return monsterCount_;
}

THUMB int status::MonsterParty::getBattleCount()
{
    monsterCount_ = 0;
    for (int i = 0; i < MONSTER_MAX; i++) {
        if (monster_[i].isBattleEnable()) {
            monsterCount_++;
        }
    }
    return monsterCount_;
}

THUMB int status::MonsterParty::getAliveCount()
{
    monsterCount_ = 0;
    for (int i = 0; i < MONSTER_MAX; i++) {
        if (monster_[i].isEnable() && !monster_[i].getHaveStatusInfo().isDeath()) {
            monsterCount_++;
        }
    }
    return monsterCount_;
}

THUMB int status::MonsterParty::getMonsterCountDeadOrAlive(int monsterIndex)
{
    int count = 0;
    for (int i = 0; i < MONSTER_MAX; i++) {
        if (monster_[i].isBeingEnable() && monsterIndex == monster_[i].getMonsterIndex()) {
            count++;
        }
    }
    return count;
}

THUMB int status::MonsterParty::getMonsterCountInGroup(int group)
{
    int count = 0;
    for (int i = 0; i < MONSTER_MAX; i++) {
        if (monster_[i].isBattleEnable() && group == monster_[i].getMonsterGroup()) {
            count++;
        }
    }
    return count;
}

THUMB int status::MonsterParty::getMonsterCountInGroupExist(int group)
{
    int count = 0;
    for (int i = 0; i < MONSTER_MAX; i++) {
        if (monster_[i].isEnable() && group == monster_[i].getMonsterGroup()) {
            count++;
        }
    }
    return count;
}

THUMB int status::MonsterParty::getMonsterCountInGroupAlive(int group)
{
    int count = 0;
    for (int i = 0; i < MONSTER_MAX; i++) {
        if (monster_[i].isEnable() && !monster_[i].getHaveStatusInfo().isDeath() && group == monster_[i].getMonsterGroup()) {
            count++;
        }
    }
    return count;
}

THUMB status::MonsterStatus& status::MonsterParty::getMonsterInGroup(int group, int index)
{
    int count = 0;
    for (int i = 0; i < MONSTER_MAX; i++) {
        if (monster_[i].isBattleEnable() && group == monster_[i].getMonsterGroup()) {
            if (count == index) {
                return monster_[i];
            }
            count++;
        }
    }
    return monster_[0];
}

THUMB int status::MonsterParty::getMonsterIndexInGroup(int group)
{
    for (int i = 0; i < MONSTER_MAX; i++) {
        if (monster_[i].isBattleEnable() && group == monster_[i].getMonsterGroup()) {
            return monster_[i].getMonsterIndex();
        }
    }
    return -1;
}

THUMB int status::MonsterParty::getMonsterGroup(int index)
{
    int count = 0;
    for (int i = 0; i < MONSTER_MAX; i++) {
        if (monster_[i].isEnable()) {
            if (count == index) {
                return monster_[i].getMonsterGroup();
            }
            count++;
        }
    }
    return -1;
}

THUMB int status::MonsterParty::getBattleMonsterGroup(int index)
{
    int count = 0;
    for (int i = 0; i < MONSTER_MAX; i++) {
        if (monster_[i].isBattleEnable()) {
            if (count == index) {
                return monster_[i].getMonsterGroup();
            }
            count++;
        }
    }
    return -1;
}

THUMB int status::MonsterParty::getMonsterIndex(int index)
{
    int count = 0;
    for (int i = 0; i < MONSTER_MAX; i++) {
        if (monster_[i].isEnable()) {
            if (count == index) {
                return monster_[i].getMonsterIndex();
            }
            count++;
        }
    }
    return -1;
}

THUMB status::MonsterStatus& status::MonsterParty::getMonsterStatus(int index)
{
    int count = 0;
    for (int i = 0; i < MONSTER_MAX; i++) {
        if (monster_[i].isEnable()) {
            if (count == index) {
                return monster_[i];
            }
            count++;
        }
    }
    return monster_[0];
}

THUMB int status::MonsterParty::getGroupCount()
{
    int group[4] = { 0, 0, 0, 0 };
    int count = getCount();
    for (int i = 0; i < count; i++) {
        int groupIndex = getMonsterGroup(i);
        if (groupIndex != -1) {
            group[groupIndex]++;
        }
    }
    int result = 0;
    for (int i = 0; i < 4; i++) {
        if (group[i] != 0) {
            result++;
        }
    }
    return result;
}

THUMB int status::MonsterParty::getMondeterIndexFromGroupIndex(int group)
{
    int index[4] = { 0, 0, 0, 0 };
    int count = getCount();
    for (int i = 0; i < count; i++) {
        if (group == getMonsterGroup(i)) {
            return getMonsterIndex(i);
        }
    }
    return -1;
}

THUMB status::MonsterStatus* status::MonsterParty::getMonsterStatusRandomForAlive()
{
    monsterCount_ = 0;
    for (int i = 0; i < MONSTER_MAX; i++) {
        if (monster_[i].isEnable() && !monster_[i].getHaveStatusInfo().isDeath()) {
            monsterCount_++;
        }
    }
    int random = DssRand::rand(monsterCount_);
    monsterCount_ = 0;
    for (int i = 0; i < MONSTER_MAX; i++) {
        if (monster_[i].isEnable() && !monster_[i].getHaveStatusInfo().isDeath()) {
            if (monsterCount_ == random) {
                return &monster_[i];
            }
            monsterCount_++;
        }
    }
    return 0;
}

THUMB status::MonsterStatus* status::MonsterParty::getMonsterStatusRandomForAliveWithout(CharacterStatus* without)
{
    monsterCount_ = 0;
    for (int i = 0; i < MONSTER_MAX; i++) {
        MonsterStatus* monster = &monster_[i];
        if (monster->isEnable() && (without == 0 || without != monster) && !monster->getHaveStatusInfo().isDeath()) {
            monsterCount_++;
        }
    }
    if (monsterCount_ == 0) {
        return 0;
    }
    int random = DssRand::rand(monsterCount_);
    monsterCount_ = 0;
    for (int i = 0; i < MONSTER_MAX; i++) {
        MonsterStatus* monster = &monster_[i];
        if (monster->isEnable() && (without == 0 || without != monster) && !monster->getHaveStatusInfo().isDeath()) {
            if (monsterCount_ == random) {
                return monster;
            }
            monsterCount_++;
        }
    }
    return 0;
}

THUMB bool status::MonsterParty::isAlive(int monsterIndex)
{
    for (int i = 0; i < MONSTER_MAX; i++) {
        if (monster_[i].isEnable() && monsterIndex == monster_[i].getMonsterIndex() && !monster_[i].getHaveStatusInfo().isDeath()) {
            return true;
        }
    }
    return false;
}

THUMB int status::MonsterParty::isBossDeath(int monsterIndex)
{
    for (int i = 0; i < MONSTER_MAX; i++) {
        if (monster_[i].isEnable() && monsterIndex == monster_[i].getMonsterIndex() && monster_[i].getHaveStatusInfo().isDeathLesslyDeath()) {
            return true;
        }
    }
    return false;
}

THUMB void status::MonsterParty::setBossMonster(int monsterIndex)
{
    for (int i = 0; i < MONSTER_MAX; i++) {
        if (monster_[i].isEnable() && monsterIndex == monster_[i].getMonsterIndex()) {
            monster_[i].getHaveStatusInfo().setDeathLessly(true);
        }
    }
}

THUMB int status::MonsterParty::getMonsterGroupForMonsterIndex(int monsterIndex)
{
    int count = getCount();
    for (int i = 0; i < count; i++) {
        if (monsterIndex == getMonsterIndex(i)) {
            return getMonsterGroup(i);
        }
    }
    return -1;
}

THUMB int status::MonsterParty::getMonsterCallType()
{
    int index[4] = { -1, -1, -1, -1 };
    int count[4] = { 0, 0, 0, 0 };
    for (int i = 0; i < 4; i++) {
        count[i] = getMonsterCountInGroup(i);
        if (count[i] != 0) {
            index[i] = getMonsterIndexInGroup(i);
        }
    }
    if (index[0] != index[1] && index[1] != -1) {
        return 2;
    }
    if (index[1] != index[2] && index[2] != -1) {
        return 2;
    }
    if (index[1] != index[3] && index[3] != -1) {
        return 2;
    }
    if (index[0] == index[1] || index[0] == index[2] || index[0] == index[3]) {
        if (count[0] + count[1] + count[2] + count[3] >= 1) {
            return 1;
        }
    }
    if (index[1] == -1 && count[0] >= 2) {
        return 1;
    }
    return 0;
}

THUMB int status::MonsterParty::getMonsterCallIndex()
{
    int index[4] = { -1, -1, -1, -1 };
    int count[4] = { 0, 0, 0, 0 };
    for (int i = 0; i < 4; i++) {
        count[i] = getMonsterCountInGroup(i);
        if (count[i] != 0) {
            index[i] = getMonsterIndexInGroup(i);
        }
    }
    if (index[0] != index[1] && index[1] != -1) {
        return 0x100;
    }
    if ((index[0] == index[1] || index[0] == index[2] || index[0] == index[3]) && count[0] + count[1] + count[2] + count[3] >= 1) {
        if (count[0] != 0) {
            return index[0];
        }
        if (count[1] != 0) {
            return index[1];
        }
        if (count[2] != 0) {
            return index[2];
        }
        if (count[3] != 0) {
            return index[3];
        }
    } else {
        if (index[1] == -1 && count[0] >= 2) {
            return index[0];
        }
        if (index[1] == -1 && count[0] == 1) {
            return index[0];
        }
    }
    return 0;
}

THUMB bool status::MonsterParty::isSameSortIndex(int monsterIndex, int sortIndex)
{
    for (int i = 0; i < MONSTER_MAX; i++) {
        if (monster_[i].isEnable() && monsterIndex == monster_[i].getMonsterIndex() && sortIndex == monster_[i].sortIndex_) {
            return true;
        }
    }
    return false;
}

THUMB void status::MonsterParty::initializeSortIndex()
{
    for (int i = 0; i < SORT_MAX; i++) {
        sortIndex_[i] = -1;
        sortCount_[i] = 0;
    }
}

THUMB int status::MonsterParty::getSortIndex(int monsterIndex)
{
    int index = 0;
    for (int i = 0; i < SORT_MAX; i++) {
        if (monsterIndex == sortIndex_[i]) {
            index = getSortIndexInGroup(i);
            break;
        }
        if (sortIndex_[i] == -1) {
            sortIndex_[i] = monsterIndex;
            index = getSortIndexInGroup(i);
            break;
        }
    }
    sortCountEnable_ = 1;
    return index;
}

THUMB int status::MonsterParty::getSortCount(int monsterIndex)
{
    for (int i = 0; i < SORT_MAX; i++) {
        if (monsterIndex == sortIndex_[i]) {
            return sortCount_[i];
        }
    }
    return 0;
}

THUMB int status::MonsterParty::getSortIndexInGroup(int index)
{
    int sort;
    while (true) {
        int count = sortCount_[index];
        if (sortCountEnable_) {
            sortCount_[index] = count + 1;
        }
        sort = count % 16;
        if (isSameSortIndex(sortIndex_[index], sort)) {
            if (!sortCountEnable_) {
                sortCount_[index]++;
            }
        } else {
            break;
        }
    }
    return sort;
}

THUMB void status::MonsterParty::setActionStartAlive()
{
    int count = g_Monster.getCount();
    for (int i = 0; i < count; i++) {
        MonsterStatus& monster = g_Monster.getMonsterStatus(i);
        if (!monster.getHaveStatusInfo().isDeath()) {
            monster.getHaveStatusInfo().setConditionAliveAction(true);
        } else {
            monster.getHaveStatusInfo().setConditionAliveAction(false);
        }
    }
}

THUMB status::MonsterStatus* status::MonsterParty::getStrawAll()
{
    int count = getCount();
    for (int i = 0; i < count; i++) {
        if (!getMonsterStatus(i).getHaveStatusInfo().isDeath() && getMonsterStatus(i).getHaveStatusInfo().statusChange_.isStrawAll()) {
            return &getMonsterStatus(i);
        }
    }
    return 0;
}

THUMB bool status::MonsterParty::isDeathLesslyDeath()
{
    int count = getCount();
    for (int i = 0; i < count; i++) {
        if (getMonsterStatus(i).getHaveStatusInfo().isDeathLesslyDeath()) {
            return true;
        }
    }
    return false;
}

THUMB bool status::MonsterParty::isSingled(int monsterIndex)
{
    if (g_Monster.getMonsterCountDeadOrAlive(monsterIndex) == 1 && getSortCount(monsterIndex) == 1) {
        return true;
    }
    return false;
}
