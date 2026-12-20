// Reference unit. The matching build uses HaveAction.cpp, HaveActionLevelup.cpp and HaveAction_rest.cpp.
#include "main/status/HaveAction.hpp"
#include "main/status/HaveStatus.hpp"
#include "main/status/PlayerData.hpp"
#include "main/leveldata/PlayerData1.hpp"
#pragma always_inline off

status::HaveAction::PairAction status::HaveAction::pairAction_[] = {
    {0x2D, 0xAB},
    {0x30, 0xAC},
    {0x33, 0xAD},
    {0x36, 0xAE},
    {0x37, 0xAF},
    {0x3B, 0xB0},
    {0x38, 0xB1},
    {0x39, 0xB2},
    {-1, -1},
};

status::HaveAction::ActionMode status::HaveAction::mode_;

template <> inline int dss::max<int>(int a, int b)
{
    return (a > b) ? a : b;
}

template <> inline int dss::min<int>(int a, int b)
{
    return (a < b) ? a : b;
}

template <> inline int dss::clamp<int>(int a, int b, int c)
{
    return min(max(a, b), c);
}

inline status::PlayerData& status::PlayerDataAll::getPlayerData(int index)
{
    return playerData_[index];
}

inline int status::PlayerData::getKindIndex()
{
    return kindIndex_;
}

inline status::HaveAction& status::PlayerData::getHaveAction()
{
    return haveAction_;
}

inline void status::PlayerData::setHaveAction(HaveAction& action)
{
    haveAction_ = action;
}

THUMB int status::HaveAction::getPairBattleAction(int normalAction)
{
    for (int i = 0;; i++) {
        if (pairAction_[i].battleAction == -1) {
            break;
        }
        if (pairAction_[i].normalAction == normalAction) {
            return pairAction_[i].battleAction;
        }
    }
    return ACTION_NONE;
}

THUMB int status::HaveAction::getPairNormalAction(int battleAction)
{
    for (int i = 0;; i++) {
        if (pairAction_[i].battleAction == -1) {
            break;
        }
        if (pairAction_[i].battleAction == battleAction) {
            return pairAction_[i].normalAction;
        }
    }
    return ACTION_NONE;
}

THUMB status::HaveAction::HaveAction()
{
    clear();
}

THUMB status::HaveAction::~HaveAction()
{
}

THUMB void status::HaveAction::setBattleMode()
{
    mode_ = BattleMode;
}

THUMB bool status::HaveAction::isBattleMode()
{
    return mode_ == BattleMode;
}

THUMB void status::HaveAction::setTownMode()
{
    mode_ = TownMode;
}

THUMB bool status::HaveAction::isTownMode()
{
    return mode_ == TownMode;
}

THUMB status::HaveAction::ActionMode status::HaveAction::getActionMode()
{
    return mode_;
}

THUMB void status::HaveAction::setActionMode(ActionMode md)
{
    mode_ = md;
}

THUMB void status::HaveAction::setup(int index, int level)
{
    clear();
    PlayerData& playerData = PlayerDataAll::getPlayerData(index);
    *this = playerData.getHaveAction();
    index_ = index;
    kind_ = playerData.getKindIndex();
}

THUMB void status::HaveAction::cleanup(int index)
{
    PlayerData& playerData = PlayerDataAll::getPlayerData(index);
    playerData.setHaveAction(*this);
}

THUMB void status::HaveAction::clear()
{
    level_ = 0;
    battleAction_.clear();
    normalAction_.clear();
    action_.clear();
    remembering_.clear();
}

THUMB void status::HaveAction::add(int battleAction, int normalAction, int flag)
{
    bool haveBattle = false;
    bool haveNormal = false;
    if (battleAction != ACTION_NONE) {
        if (battleAction_.check(battleAction)) {
            haveBattle = true;
        }
        battleAction_.set(battleAction);
    }
    if (normalAction != ACTION_NONE) {
        if (normalAction_.check(normalAction)) {
            haveNormal = true;
        }
        normalAction_.set(normalAction);
    }
    if (battleAction != ACTION_NONE && normalAction != ACTION_NONE) {
        action_.set(battleAction);
        if (!flag && !haveBattle) {
            remembering_.set(battleAction);
        }
    } else if (battleAction != ACTION_NONE) {
        action_.set(battleAction);
        if (!flag && !haveBattle) {
            remembering_.set(battleAction);
        }
    } else if (normalAction != ACTION_NONE) {
        action_.set(normalAction);
        if (!flag && !haveNormal) {
            remembering_.set(normalAction);
        }
    }
}

THUMB void status::HaveAction::levelup(int index, int level, bool flag)
{
    execLevelup(level, false);
}

THUMB void status::HaveAction::execLevelup(int level, int flag)
{
    if (level > level_) {
        int tempLevel = dss::clamp<int>(level_ + 1, 1, 99);
    do {
        dq6::level::PlayerData1* levelData = HaveStatus::getLevelupData(kind_, tempLevel);
        if (levelData->battleAction[0] != ACTION_NONE || levelData->normalAction[0] != ACTION_NONE) {
            level_ = tempLevel;
            add(levelData->battleAction[0], levelData->normalAction[0], flag);
            if (levelData->battleAction[1] != ACTION_NONE || levelData->normalAction[1] != ACTION_NONE) {
                add(levelData->battleAction[1], levelData->normalAction[1], flag);
            }
            if (levelData->battleAction[2] != ACTION_NONE || levelData->normalAction[2] != ACTION_NONE) {
                add(levelData->battleAction[2], levelData->normalAction[2], flag);
            }
            if (levelData->battleAction[3] != ACTION_NONE || levelData->normalAction[3] != ACTION_NONE) {
                add(levelData->battleAction[3], levelData->normalAction[3], flag);
            }
        }
        tempLevel++;
    } while (tempLevel <= level);
        return;
    }
    level_ = level;
}

THUMB void status::HaveAction::debugLevelup(int level)
{
    execLevelup(level, true);
}

THUMB void status::HaveAction::loadLevelup(int level, int unk1, int unk2)
{
    clear();
    execLevelup(level, true);
    clearRememberingAction();
}

THUMB int status::HaveAction::getAction(int index)
{
    if (mode_ == TownMode) {
        return getTownAction(index);
    }
    return getBattleAction(index);
}

THUMB int status::HaveAction::getActionDown(int index)
{
    if (mode_ == TownMode) {
        return getTownActionDown(index);
    }
    return getBattleActionDown(index);
}

THUMB int status::HaveAction::getTownAction(int index)
{
    int count = 0;
    for (int i = 0; i < ACTION_MAX; i++) {
        if (normalAction_.check(i)) {
            if (count == index) {
                return i;
            }
            count++;
        }
    }
    return ACTION_NONE;
}

THUMB int status::HaveAction::getTownActionDown(int index)
{
    int count = 0;
    for (int i = ACTION_MAX; i < 0; i--) {
        if (normalAction_.check(i)) {
            if (count == index) {
                return i;
            }
            count++;
        }
    }
    return ACTION_NONE;
}

THUMB int status::HaveAction::getBattleAction(int index)
{
    int count = 0;
    for (int i = 0; i < ACTION_MAX; i++) {
        if (battleAction_.check(i)) {
            if (count == index) {
                return i;
            }
            count++;
        }
    }
    return ACTION_NONE;
}

THUMB int status::HaveAction::getBattleActionDown(int index)
{
    int count = 0;
    for (int i = ACTION_MAX; i >= 0; i--) {
        if (battleAction_.check(i)) {
            if (count == index) {
                return i;
            }
            count++;
        }
    }
    return ACTION_NONE;
}

THUMB int status::HaveAction::getCount()
{
    if (mode_ == TownMode) {
        return getNormalCount();
    }
    if (mode_ == BattleMode) {
        return getBattleCount();
    }
    return 0;
}

THUMB int status::HaveAction::getBattleCount()
{
    int count = 0;
    for (int i = 0; i < ACTION_MAX; i++) {
        if (battleAction_.check(i)) {
            count++;
        }
    }
    return count;
}

THUMB int status::HaveAction::getNormalCount()
{
    int count = 0;
    for (int i = 0; i < ACTION_MAX; i++) {
        if (normalAction_.check(i)) {
            count++;
        }
    }
    return count;
}

THUMB int status::HaveAction::getCountAll()
{
    int count = 0;
    for (int i = 0; i < ACTION_MAX; i++) {
        if (action_.check(i)) {
            count++;
        }
    }
    return count;
}

THUMB int status::HaveAction::getActionAll(int index)
{
    int count = 0;
    for (int i = 0; i < ACTION_MAX; i++) {
        if (action_.check(i)) {
            if (count == index) {
                return i;
            }
            count++;
        }
    }
    return ACTION_NONE;
}

THUMB bool status::HaveAction::isAction(int actionIndex)
{
    if (mode_ == TownMode && normalAction_.check(actionIndex)) {
        return true;
    }
    if (mode_ == BattleMode && battleAction_.check(actionIndex)) {
        return true;
    }
    return false;
}

THUMB int status::HaveAction::getRememberingAction()
{
    for (int i = 0; i < ACTION_MAX; i++) {
        if (remembering_.check(i)) {
            remembering_.remove(i);
            return i;
        }
    }
    return ACTION_NONE;
}

THUMB void status::HaveAction::clearRememberingAction()
{
    for (int i = 0; i < ACTION_MAX; i++) {
        if (remembering_.check(i)) {
            remembering_.remove(i);
        }
    }
}

THUMB bool status::HaveAction::isRemembering()
{
    for (int i = 0; i < ACTION_MAX; i++) {
        if (remembering_.check(i)) {
            return true;
        }
    }
    return false;
}
