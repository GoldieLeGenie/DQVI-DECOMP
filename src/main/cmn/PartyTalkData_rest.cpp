// PartyTalkData.cpp, part 2 (0x0207f2d4-0x0207f494), after the initializeFloorRecordData gap.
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

void cmn::PartyTalkData::setFloorRecordData(int recordNo, int count, int floor, int flag)
{
    floorRecord_[floorRecordCount_].flag_ = flag;
    floorRecord_[floorRecordCount_].recordNo_ = recordNo;
    floorRecord_[floorRecordCount_].count_ = count;
    floorRecord_[floorRecordCount_].floor_ = floor;
    floorRecordCount_++;
}

void cmn::PartyTalkData::sortFloorRecord()
{
    for (int i = 0; i < floorRecordCount_ - 1; i++) {
        for (int j = i + 1; j < floorRecordCount_; j++) {
            if (floorRecord_[i].flag_ < floorRecord_[j].flag_) {
                FLOOR_RECORD work;
                work.flag_ = floorRecord_[j].flag_;
                work.recordNo_ = floorRecord_[j].recordNo_;
                work.count_ = floorRecord_[j].count_;
                work.floor_ = floorRecord_[j].floor_;
                floorRecord_[j].flag_ = floorRecord_[i].flag_;
                floorRecord_[j].recordNo_ = floorRecord_[i].recordNo_;
                floorRecord_[j].count_ = floorRecord_[i].count_;
                floorRecord_[j].floor_ = floorRecord_[i].floor_;
                floorRecord_[i].flag_ = work.flag_;
                floorRecord_[i].recordNo_ = work.recordNo_;
                floorRecord_[i].count_ = work.count_;
                floorRecord_[i].floor_ = work.floor_;
            }
        }
    }
    for (int i = 0; i < floorRecordCount_ - 1; i++) {
        for (int j = i + 1; j < floorRecordCount_; j++) {
            if (floorRecord_[i].count_ > floorRecord_[j].count_) {
                FLOOR_RECORD work;
                work.flag_ = floorRecord_[j].flag_;
                work.recordNo_ = floorRecord_[j].recordNo_;
                work.count_ = floorRecord_[j].count_;
                work.floor_ = floorRecord_[j].floor_;
                floorRecord_[j].flag_ = floorRecord_[i].flag_;
                floorRecord_[j].recordNo_ = floorRecord_[i].recordNo_;
                floorRecord_[j].count_ = floorRecord_[i].count_;
                floorRecord_[j].floor_ = floorRecord_[i].floor_;
                floorRecord_[i].flag_ = work.flag_;
                floorRecord_[i].recordNo_ = work.recordNo_;
                floorRecord_[i].count_ = work.count_;
                floorRecord_[i].floor_ = work.floor_;
            }
        }
    }
}

void cmn::PartyTalkData::setRecordNo(short recordNo)
{
    talkData_.recordNo_ = recordNo;
    for (int i = 0; i < floorRecordCount_; i++) {
        if (recordNo == floorRecord_[i].recordNo_) {
            floorRecord_[i].count_++;
        }
    }
}

int cmn::PartyTalkData::isPreMessageNo(int mesNo)
{
    for (int i = 0; i < preMessageCount_; i++) {
        if (mesNo == preMessage_[i]) {
            return i;
        }
    }
    return -1;
}
