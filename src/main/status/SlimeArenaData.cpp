#include "main/status/SlimeArenaData.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/GameFlag.hpp"

#pragma always_inline off

THUMB inline status::SlimeArenaData::SlimeArenaData() : winningFlag_(0) {}

status::SlimeArenaData status::g_SlimeArenaData;

THUMB void status::SlimeArenaData::initialize()
{
    winningFlag_ = 0;
    championIndex_ = 0;
    playerIndex_ = 0;
    hpMax_ = 1;
    mpMax_ = 0;
    command_ = 0;
    for (int i = 0; i < PARTY_MAX; i++) {
        partyArray_[i] = -1;
    }
    for (int i = 0; i < 4; i++) {
        partyDraw_[i] = -1;
    }
}

THUMB void status::SlimeArenaData::setHandicap()
{
    if (playerIndex_) {
        PlayerStatus& player = g_Party.getPlayerStatusForPlayerIndex(playerIndex_);
        int hp = hpMax_ / 2;
        if (hp == 0) {
            hp = 1;
        }
        player.haveStatusInfo_.setHpMax(hp);
        player.haveStatusInfo_.setMpMax(mpMax_ / 2);
    }
}

THUMB void status::SlimeArenaData::setWinningFlag(int rank)
{
    int flag = 1;
    for (int i = 0; i < rank; i++) {
        flag <<= 2;
    }
    if (winningFlag_ & flag) {
        flag += flag;
    }
    winningFlag_ |= flag;
    if (flag == 0x4000 && championIndex_ == 0) {
        championIndex_ = playerIndex_;
    }
}

THUMB bool status::SlimeArenaData::isWinningFlag(int rank)
{
    if (rank >= 15) {
        return false;
    }
    bool second = rank >= 8 ? true : false;
    if (second) {
        rank -= 8;
    }
    int flag = 1;
    for (int i = 0; i < rank; i++) {
        flag <<= 2;
    }
    if (second) {
        flag += flag;
    }
    if (winningFlag_ & flag) {
        return true;
    }
    return false;
}

THUMB void status::SlimeArenaData::checkArenaVictory()
{
    int rank = 0;
    if (g_AreaFlag.check(0x275)) {
        rank = 1;
    }
    if (g_AreaFlag.check(0x276)) {
        rank = 2;
    }
    if (g_AreaFlag.check(0x277)) {
        rank = 3;
    }
    if (g_AreaFlag.check(0x278)) {
        rank = 4;
    }
    if (g_AreaFlag.check(0x279)) {
        rank = 5;
    }
    if (g_AreaFlag.check(0x27a)) {
        rank = 6;
    }
    if (g_AreaFlag.check(0x27b)) {
        rank = 7;
    }
    if (g_AreaFlag.check(0x27c)) {
        rank = 8;
    }
    if (g_AreaFlag.check(0x27f) && rank != 8) {
        setWinningFlag(rank - 1);
    }
    if (g_AreaFlag.check(0x280)) {
        setWinningFlag(rank - 1);
    }
}

THUMB int status::SlimeArenaData::getWinningCount()
{
    int count = 0;
    unsigned short flag = winningFlag_;
    for (int i = 0; i < 15; i++) {
        if (flag & (1 << i)) {
            count++;
        }
    }
    return count;
}

THUMB void status::SlimeArenaData::setBattleSlime()
{
    PlayerStatus& player = g_Party.getPlayerStatusForPlayerIndex(playerIndex_);
    command_ = player.haveStatusInfo_.haveStatus_.command_;
    hpMax_ = player.haveStatusInfo_.getHpMax();
    mpMax_ = player.haveStatusInfo_.getMpMax();
    player.haveStatusInfo_.haveStatus_.command_ = 1;
    g_Party.setMemberShiftMode();
    g_Party.reorder(g_Party.getSortIndex(playerIndex_), -1, -1, -1);
}

THUMB void status::SlimeArenaData::savePartyArray()
{
    g_Party.setMemberShiftMode();
    int count = g_Party.getCarriageOutCount();
    for (int i = 0; i < PARTY_MAX; i++) {
        partyArray_[i] = -1;
    }
    partyArray_[0] = playerIndex_;
    int index = 1;
    for (int i = 0; i < count; i++) {
        int playerIndex = g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.playerIndex_;
        if (playerIndex != playerIndex_) {
            partyArray_[index] = playerIndex;
            index++;
        }
    }
}

THUMB void status::SlimeArenaData::loadPartyArray()
{
    g_Party.setNormalMode();
    PlayerStatus& player = g_Party.getPlayerStatusForPlayerIndex(playerIndex_);
    player.haveStatusInfo_.haveStatus_.command_ = command_;
    player.haveStatusInfo_.setHpMax(hpMax_);
    player.haveStatusInfo_.setMpMax(mpMax_);
    for (int i = 0; i < PARTY_MAX; i++) {
        if (partyArray_[i] == -1) {
            break;
        }
        partyArray_[i] = g_Party.getSortIndex(partyArray_[i]);
    }
    g_Party.reorder(partyArray_[0], partyArray_[1], partyArray_[2], partyArray_[3]);
}

THUMB void status::SlimeArenaData::setPartyDraw(int index, int draw)
{
    partyDraw_[index] = draw;
}

THUMB int status::SlimeArenaData::getPartyDraw(int index)
{
    return partyDraw_[index];
}

THUMB int status::SlimeArenaData::getMoreThanRank()
{
    if (winningFlag_ & 0x1000) {
        return 7;
    }
    if (winningFlag_ & 0x400) {
        return 6;
    }
    if (winningFlag_ & 0x100) {
        return 5;
    }
    if (winningFlag_ & 0x40) {
        return 4;
    }
    if (winningFlag_ & 0x10) {
        return 3;
    }
    if (winningFlag_ & 0x4) {
        return 2;
    }
    if (winningFlag_ & 0x1) {
        return 1;
    }
    return 0;
}
