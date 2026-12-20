#pragma ipa file
#include "main/status/PartyStatus.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/dss/DssUtils.hpp"
#pragma always_inline off


int status::g_PartyChanged;
status::PartyStatus status::g_Party;

template <> inline unsigned long dss::max<unsigned long>(unsigned long a, unsigned long b)
{
    return (a > b) ? a : b;
}

template <> inline unsigned long dss::min<unsigned long>(unsigned long a, unsigned long b)
{
    return (a < b) ? a : b;
}

template <> inline unsigned long dss::clamp<unsigned long>(unsigned long a, unsigned long b, unsigned long c)
{
    return min(max(a, b), c);
}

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

THUMB status::BasePartyStatus::BasePartyStatus() : bashaEnable_(1), carriage_(0)
{
}

THUMB bool status::BasePartyStatus::isCarriageEnter()
{
    if (carriage_ && g_StageAttribute.isCarriageEnable() && g_StageAttribute.isCarriageEnter()) {
        return true;
    }
    return false;
}

THUMB bool status::BasePartyStatus::isCarriageEnableOnGame()
{
    if (carriage_ && g_StageAttribute.isCarriageEnable() && isCarriageEnter()) {
        return true;
    }
    return false;
}

THUMB void status::BasePartyStatus::setGold(unsigned int gold)
{
    gold_ = gold;
    gold_ = dss::clamp<unsigned long>(gold, 0, 999999);
}

THUMB void status::BasePartyStatus::addGold(int gold)
{
    gold_ = dss::clamp<int>(gold + gold_, 0, 999999);
}

THUMB void status::BasePartyStatus::setBankMoney(unsigned int money)
{
    bankMoney_ = money;
    bankMoney_ = dss::clamp<unsigned long>(money, 0, 99999000);
}

THUMB void status::BasePartyStatus::setCasinoCoin(unsigned int coin)
{
    casinoCoin_ = coin;
    casinoCoin_ = dss::clamp<unsigned long>(coin, 0, 9999999);
}

THUMB void status::BasePartyStatus::setMedalCoin(unsigned int coin)
{
    medalCoin_ = coin;
    medalCoin_ = dss::clamp<unsigned long>(coin, 0, 999);
}

THUMB void status::BasePartyStatus::setPlayerMedalCoin(unsigned int coin)
{
    playerMedalCoin_ = coin;
    playerMedalCoin_ = dss::clamp<unsigned long>(coin, 0, 999);
}

THUMB void status::BasePartyStatus::addPlayerMedalCoin(int coin)
{
    playerMedalCoin_ = dss::clamp<int>(coin + playerMedalCoin_, 0, 999);
}

THUMB int status::BasePartyStatus::getBattleExp()
{
    return battleExp_;
}

THUMB int status::BasePartyStatus::getBattleGold()
{
    return battleGold_;
}

THUMB void status::BasePartyStatus::reflectBattleGold()
{
    addGold(battleGold_);
}
