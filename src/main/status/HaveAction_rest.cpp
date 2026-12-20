#include "main/status/HaveAction.hpp"
#include "main/status/HaveStatus.hpp"
#include "main/status/PlayerData.hpp"
#include "main/leveldata/PlayerData1.hpp"
#pragma always_inline off

// Second half of HaveAction (the ROM TU is one file); execLevelup (0x02059cf4) is in HaveActionLevelup.cpp.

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
