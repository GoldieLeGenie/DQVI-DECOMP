#include "main/status/StoryStatus.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/PlayerData.hpp"

THUMB status::StoryStatus::StoryStatus()
{
    chapter_ = 0;
    flag_.clear();
}

THUMB status::StoryStatus::~StoryStatus()
{
}

THUMB void status::StoryStatus::initialize()
{
    flag_.clear();
    chapter_ = 0;
    for (int i = 0; i < 9; i++) {
        heroEquip_[i] = 0;
    }
    heroEquip_[0] = 1;
    setDefaultHeroName(PlayerDataAll::playerData_[1].name_);
}

THUMB void status::StoryStatus::setDamaVisited(int flag)
{
    if (flag) {
        flag_.flag_ |= FLAG_DAMA_VISITED;
    } else {
        flag_.flag_ &= ~FLAG_DAMA_VISITED;
    }
}

THUMB bool status::StoryStatus::isDamaVisited()
{
    return flag_.check(FLAG_DAMA_VISITED);
}

THUMB void status::StoryStatus::setUseBank(bool flag)
{
    if (flag) {
        flag_.flag_ |= FLAG_USE_BANK;
    } else {
        flag_.flag_ &= ~FLAG_USE_BANK;
    }
}

THUMB bool status::StoryStatus::isUseBank()
{
    return flag_.check(FLAG_USE_BANK);
}

THUMB void status::StoryStatus::setLuidaLeaveExplained(bool flag)
{
    if (flag) {
        flag_.flag_ |= FLAG_LUIDA_LEAVE_EXPLAINED;
    } else {
        flag_.flag_ &= ~FLAG_LUIDA_LEAVE_EXPLAINED;
    }
}

THUMB bool status::StoryStatus::isLuidaLeaveExplained()
{
    return flag_.check(FLAG_LUIDA_LEAVE_EXPLAINED);
}

THUMB void status::StoryStatus::setLuidaVisited(bool flag)
{
    if (flag) {
        flag_.flag_ |= FLAG_LUIDA_VISITED;
    } else {
        flag_.flag_ &= ~FLAG_LUIDA_VISITED;
    }
}

THUMB bool status::StoryStatus::isLuidaVisited()
{
    return flag_.check(FLAG_LUIDA_VISITED);
}

THUMB void status::StoryStatus::setChangeNameVisited(bool flag)
{
    if (flag) {
        flag_.flag_ |= FLAG_CHANGE_NAME_VISITED;
    } else {
        flag_.flag_ &= ~FLAG_CHANGE_NAME_VISITED;
    }
}

THUMB bool status::StoryStatus::isChangeNameVisited()
{
    return flag_.check(FLAG_CHANGE_NAME_VISITED);
}

THUMB void status::StoryStatus::setMedalFlag(bool flag)
{
    if (flag) {
        flag_.flag_ |= FLAG_GET_MEDAL;
    } else {
        flag_.flag_ &= ~FLAG_GET_MEDAL;
    }
}

THUMB bool status::StoryStatus::isMedalFlag()
{
    return flag_.check(FLAG_GET_MEDAL);
}

THUMB bool status::StoryStatus::isHeroVisible()
{
    return g_AreaFlag.check(0x81);
}

THUMB bool status::StoryStatus::isHassanVisible()
{
    return g_AreaFlag.check(0xB4);
}

THUMB bool status::StoryStatus::isGetVehicle(int type)
{
    switch (type) {
        case 0:
            break;
        case 1:
            return g_AreaFlag.check(0x231);
        case 2:
            return g_AreaFlag.check(0xE6);
        case 3:
            return g_AreaFlag.check(0x267);
        case 4:
            break;
        case 5:
            return g_AreaFlag.check(0x208);
    }
    return false;
}

THUMB bool status::StoryStatus::isKeyFlag(int type)
{
    switch (type) {
        case 0:
        case 1:
            break;
        case 2:
            return g_AreaFlag.check(0xDB);
        case 6:
            return g_AreaFlag.check(0x211);
        case 4:
            return g_AreaFlag.check(0x190);
        case 3:
            return g_AreaFlag.check(0x169);
        case 7:
            return g_AreaFlag.check(0x270);
        case 5:
            break;
    }
    return true;
}

THUMB bool status::StoryStatus::isChurchLocationStep1()
{
    return g_AreaFlag.check(0x190);
}

THUMB bool status::StoryStatus::isChurchLocationStep2()
{
    return g_AreaFlag.check(0x1A2);
}

THUMB bool status::StoryStatus::isChurchLocationStep3()
{
    return g_AreaFlag.check(0x1AF);
}

THUMB bool status::StoryStatus::isJobOpened()
{
    return g_AreaFlag.check(0x267);
}

THUMB int status::StoryStatus::getContestRank()
{
    if (g_AreaFlag.check(0x20F)) {
        return 8;
    }
    if (g_AreaFlag.check(0x20E)) {
        return 7;
    }
    if (g_AreaFlag.check(0x20D)) {
        return 6;
    }
    if (g_AreaFlag.check(0x20C)) {
        return 5;
    }
    if (g_AreaFlag.check(0x20B)) {
        return 4;
    }
    if (g_AreaFlag.check(0x20A)) {
        return 3;
    }
    if (g_AreaFlag.check(0x209)) {
        return 2;
    }
    return 1;
}

THUMB bool status::StoryStatus::isFieldChange(int type)
{
    switch (type) {
        case 0:
            break;
        case 1:
            return g_AreaFlag.check(0xF1);
        case 2:
            return g_AreaFlag.check(0x16D);
        case 3:
            return g_AreaFlag.check(0x200);
        case 4:
            return g_AreaFlag.check(0x267);
    }
    return false;
}

THUMB bool status::StoryStatus::isChurchTalkInMap259()
{
    return g_AreaFlag.check(0x242);
}

THUMB void status::StoryStatus::setDefaultHeroName(char* name)
{
    for (int i = 0; i < 26; i++) {
        heroName_[i] = 0;
    }
    dss::strcpy_s(heroName_, 26, name);
}

status::StoryStatus status::g_Story;

// not original: the static initializer calls the constructor
#pragma dont_inline on
