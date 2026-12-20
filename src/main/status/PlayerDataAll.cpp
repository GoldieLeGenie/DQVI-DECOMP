#pragma ipa file
#pragma thumb on
#include "main/status/PlayerData.hpp"
#include "main/text/TextAPI.hpp"
#pragma always_inline off

__declspec(section "npdata") status::PlayerData status::PlayerDataAll::playerData_[PLAYER_ALL_MAX];
dss::BitFlag<unsigned char> status::PlayerDataAll::playerFlag_[PLAYER_ALL_MAX];

THUMB void status::PlayerDataAll::initialize(bool flag)
{
    int i = 0;
    do {
        nameIndex_[i] = 0;
        i++;
    } while (i < PLAYER_ALL_MAX);
    if (flag) {
        TextAPI::Init();
        TextAPI::update();
    }
    int playerIndex = 1;
    do {
        playerData_[playerIndex].setup(flag, playerIndex, playerIndex, 0);
        playerFlag_[playerIndex].clear();
        playerIndex++;
    } while (playerIndex < PLAYER_ALL_MAX);
    if (flag) {
        TextAPI::terminate();
    }
}

__declspec(align(4)) unsigned char status::PlayerDataAll::nameIndex_[PLAYER_ALL_MAX];

THUMB int status::PlayerDataAll::getCtrlFromFriendMonsterIndex(int playerIndex)
{
    return (playerIndex - 31) * 3 + 31;
}

THUMB int status::PlayerDataAll::getPlayerCountInRuida()
{
    int count = 0;
    for (int i = 0; i < PLAYER_ALL_MAX; i++) {
        if (isRuidaFlag(i)) {
            count++;
        }
    }
    return count;
}

THUMB int status::PlayerDataAll::getPlayerCtrlInRuida(int index)
{
    int count = 0;
    for (int i = 0; i < PLAYER_ALL_MAX; i++) {
        if (isRuidaFlag(i)) {
            if (index == count) {
                return i;
            }
            count++;
        }
    }
    return -1;
}

THUMB void status::PlayerDataAll::setRuidaFlag(int index, bool flag)
{
    if (flag) {
        playerFlag_[index].set(FLAG_RUIDA);
    } else {
        playerFlag_[index].remove(FLAG_RUIDA);
    }
}

THUMB bool status::PlayerDataAll::isRuidaFlag(int index)
{
    return playerFlag_[index].check(FLAG_RUIDA);
}
