// PartyTalkData.cpp, part 1 (0x0207efc0-0x0207f2d4); the rest is in PartyTalkData_rest.cpp.
#include "main/cmn/PartyTalkData.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/StageTemporary.hpp"

#pragma thumb on

inline cmn::PlayerManager* cmn::GameManager::getPlayerManager()
{
    return playerManager_;
}

inline void cmn::PlayerManager::resetTalkRefresh()
{
    talkRefresh_ = 0;
}

inline void status::BattleResult::setDemolitionPartyTalk(bool flag)
{
    demolitionPartyTalk_ = flag;
}

cmn::PartyTalkData::PartyTalkData()
{
    initialize();
}

cmn::PartyTalkData::~PartyTalkData()
{
}

void cmn::PartyTalkData::initialize()
{
    initializeTalkData();
    initializeFloorRecordData(-1);
    resetWalkPartyTalk();
    battleReturn_ = 0;
    intoFloor_ = 0;
    lastExit_ = 0;
    treasureUid_ = 0;
    prevItem_ = 0;
    useItem_ = 0;
    for (int i = 0; i < ADD_PLAYER_COUNT_MAX; i++) {
        player_[i] = 0;
    }
    addPlayerCount_ = 0;
}

void cmn::PartyTalkData::initializeTalkData()
{
    for (int i = 0; i < MESSAGE_COUNT_MAX; i++) {
        talkData_.mesSoundIndex_[i] = 0x30;
        talkData_.message_[i] = 0;
    }
    for (int i = 0; i < YES_NO_COUNT; i++) {
        talkData_.yesnoCount_[i] = 0;
    }
    talkData_.record_ = 0;
    talkData_.recordNo_ = 0;
    talkData_.mesCount_ = 0;
}

void cmn::PartyTalkData::resetPreMessage()
{
    resetWalkPartyTalk();
    prevItem_ = 0;
    useItem_ = 0;
    treasureUid_ = 0;
    intoFloor_ = 0;
    GameManager::getSingleton().getPlayerManager()->resetTalkRefresh();
    status::g_BattleResult.setDemolitionPartyTalk(false);
}

void cmn::PartyTalkData::resetPartyTalk()
{
    resetWalkPartyTalk();
    prevItem_ = 0;
    useItem_ = 0;
    treasureUid_ = 0;
    intoFloor_ = 0;
    for (int i = 0; i < ADD_PLAYER_COUNT_MAX; i++) {
        player_[i] = 0;
    }
    addPlayerCount_ = 0;
    status::g_BattleResult.setDemolitionPartyTalk(false);
}

void cmn::PartyTalkData::resetWalkPartyTalk()
{
    for (int i = 0; i < PRE_MESSAGE_COUNT_MAX; i++) {
        preMessage_[i] = 0;
    }
    preMessageCount_ = 0;
}

void cmn::PartyTalkData::setPreMessageNo(int mesNo)
{
    if (preMessageCount_ >= PRE_MESSAGE_COUNT_MAX) {
        for (int i = 0; i < PRE_MESSAGE_COUNT_MAX - 1; i++) {
            preMessage_[i] = preMessage_[i + 1];
        }
        preMessage_[PRE_MESSAGE_COUNT_MAX - 1] = mesNo;
    } else {
        preMessage_[preMessageCount_] = mesNo;
        preMessageCount_++;
    }
}

void cmn::PartyTalkData::setExitNo(int exitNo)
{
    if (g_StageTemporary.returnBookFlag_ == 1) {
        g_StageTemporary.returnBookFlag_ = 0;
        return;
    }
    lastExit_ = exitNo;
    prevItem_ = 0;
    useItem_ = 0;
    treasureUid_ = 0;
    if (battleReturn_ == 0) {
        intoFloor_ = 1;
    }
    for (int i = 0; i < ADD_PLAYER_COUNT_MAX; i++) {
        player_[i] = 0;
    }
    addPlayerCount_ = 0;
    battleReturn_ = 0;
}

void cmn::PartyTalkData::setPreItem(int itemID)
{
    prevItem_ = itemID;
}

void cmn::PartyTalkData::setUseItem(int itemID)
{
    useItem_ = itemID;
}

void cmn::PartyTalkData::setTreasureUid(int uid)
{
    treasureUid_ = uid;
}

void cmn::PartyTalkData::setAddPlayer(int playerIndex)
{
    if (addPlayerCount_ != ADD_PLAYER_COUNT_MAX) {
        player_[addPlayerCount_] = playerIndex;
        addPlayerCount_++;
    }
}

void cmn::PartyTalkData::initializeFloorRecordData(int floor)
{
    FLOOR_RECORD work[FLOOR_RECORD_COUNT_MAX];
    if (floor == -1) {
        for (int i = 0; i < FLOOR_RECORD_COUNT_MAX; i++) {
            floorRecord_[i].clear();
        }
        floorRecordCount_ = 0;
        return;
    }
    // one counter for the erased records, then for the kept ones (a separate count gets other registers)
    int count = 0;
    for (int i = 0; i < floorRecordCount_; i++) {
        if (floor == floorRecord_[i].floor_) {
            floorRecord_[i].clear();
            count++;
        }
    }
    floorRecordCount_ -= count;
    count = 0;
    for (int i = 0; i < FLOOR_RECORD_COUNT_MAX; i++) {
        if (floorRecord_[i].recordNo_ != -1) {
            work[count] = floorRecord_[i];
            count++;
        }
        floorRecord_[i].clear();
    }
    for (int i = 0; i < count; i++) {
        floorRecord_[i] = work[i];
    }
}
