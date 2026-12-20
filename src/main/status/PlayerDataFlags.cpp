#include "main/status/PlayerData.hpp"
#pragma always_inline off

THUMB void status::PlayerData::setSleep(bool flag)
{
    if (flag) {
        flag_.set(FLAG_STATUS_CHANGE_SLEEP);
    } else {
        flag_.remove(FLAG_STATUS_CHANGE_SLEEP);
    }
}

THUMB bool status::PlayerData::isSleep()
{
    return flag_.check(FLAG_STATUS_CHANGE_SLEEP);
}

THUMB void status::PlayerData::setPoison(bool flag)
{
    if (flag) {
        flag_.set(FLAG_STATUS_CHANGE_POISON);
    } else {
        flag_.remove(FLAG_STATUS_CHANGE_POISON);
    }
}

THUMB bool status::PlayerData::isPoison()
{
    return flag_.check(FLAG_STATUS_CHANGE_POISON);
}

THUMB void status::PlayerData::setVenom(bool flag)
{
    if (flag) {
        flag_.set(FLAG_STATUS_CHANGE_VENOM);
    } else {
        flag_.remove(FLAG_STATUS_CHANGE_VENOM);
    }
}

THUMB bool status::PlayerData::isVenom()
{
    return flag_.check(FLAG_STATUS_CHANGE_VENOM);
}

