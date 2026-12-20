#include "main/status/StageInfo.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/VehicleStatus.hpp"
#include "main/leveldata/MapChurch.hpp"
#include "main/cmn/BasicMapLink.hpp"
#pragma always_inline off

inline unsigned int ExcelBinaryData::getRecordCount()
{
    return record_;
}

inline unsigned int dq6::level::MapChurch::getArraySize()
{
    return binary_.getRecordCount();
}

inline dq6::level::MapChurch* dq6::level::MapChurch::getRecord(int index)
{
    return (MapChurch*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline unsigned short dq6::level::MapChurch::getDirection()
{
    int dir = direction;
    return dir;
}

inline unsigned short dq6::level::MapChurch::getFloor()
{
    return floor;
}

inline char dq6::level::MapChurch::getLoadOnly()
{
    return (byte_1 & 2) >> 1;
}

inline char dq6::level::MapChurch::getConditionValue()
{
    return (byte_1 & 4) >> 2;
}

inline void status::BattleResult::setDisableChurchMessage(int flag)
{
    playerDemolitionMessage_ = flag;
}

THUMB void status::StageInfo::setChurchMapNameId(unsigned short nameId)
{
    int index = -1;
    overviewPosition_ = overviewTempPosition_;
    dq6::level::MapChurch::setup();
    unsigned int count = dq6::level::MapChurch::getArraySize();
    for (unsigned int i = 0; i < count; i++) {
        dq6::level::MapChurch* church = dq6::level::MapChurch::getRecord(i);
        if (nameId == church->floor) {
            if (church->conditionflag == 0 || g_AreaFlag.check(church->conditionflag) == church->getConditionValue()) {
                index = i;
                break;
            }
        }
    }
    if (dq6::level::MapChurch::getRecord(index)->getLoadOnly()) {
        loadChurchData_ = index;
    } else {
        returnChurchData_ = index;
        loadChurchData_ = index;
    }
    dq6::level::MapChurch::cleanup();
}

THUMB void status::StageInfo::returnChurch()
{
    dss::Fix32Vector3 pos;
    int dataIndex = returnChurchData_;
    g_Vehicle.initTownVehicleData();
    initDoorOpenFlag();
    initFurnBreakFlag();
    dq6::level::MapChurch::setup();
    unsigned int i = 0;
    unsigned int count = dq6::level::MapChurch::getArraySize();
    for (; i < count; i++) {
        dq6::level::MapChurch* church = dq6::level::MapChurch::getRecord(i);
        if (church->checkflag != 0 && g_AreaFlag.check(church->checkflag)) {
            dataIndex = i;
            g_AreaFlag.set(church->settingflag);
            g_BattleResult.setDisableChurchMessage(2);
            break;
        }
    }
    dq6::level::MapChurch* church = dq6::level::MapChurch::getRecord(dataIndex);
    pos.vx = church->playerX;
    pos.vy = church->playerY;
    pos.vz = church->playerZ;
    cmn::g_BasicMapLink.setDirectLinkTownPosition(church->getFloor(), pos, church->getDirection());
    dq6::level::MapChurch::cleanup();
}

THUMB void status::StageInfo::loadChurch()
{
    dss::Fix32Vector3 pos;
    dq6::level::MapChurch::setup();
    dq6::level::MapChurch* church = dq6::level::MapChurch::getRecord(loadChurchData_);
    pos.vx = church->playerX;
    pos.vy = church->playerY;
    pos.vz = church->playerZ;
    cmn::g_BasicMapLink.setDirectLinkTownPosition(church->getFloor(), pos, church->getDirection());
    dq6::level::MapChurch::cleanup();
}
