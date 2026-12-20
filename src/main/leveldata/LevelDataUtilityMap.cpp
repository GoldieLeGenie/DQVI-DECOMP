#include "main/leveldata/LevelDataUtility.hpp"
#include "main/leveldata/FloorList.hpp"
#include "main/dss/DssUtils.hpp"
#pragma always_inline off

THUMB int dq6::level::LevelDataUtility::getMapNameIdByName(const char* name)
{
    int count = FloorList::binary_.record_;
    for (int i = 0; i < count; i++) {
        FloorList* record = (FloorList*)FloorList::binary_.getRecord(
            i, FloorList::addr_, FloorList::filename_, FloorList::loadSwitch_);
        char* mapName = record->floor;
        if (name[0] == mapName[0] && name[1] == mapName[1] && name[2] == mapName[2]
            && dss::strcmp(name, mapName) == 0) return record->floorIndex;
    }
    return 0;
}

THUMB const char* dq6::level::LevelDataUtility::getMapNameById(int no)
{
    int count = FloorList::binary_.record_;
    for (int i = 0; i < count; i++) {
        FloorList* record = (FloorList*)FloorList::binary_.getRecord(
            i, FloorList::addr_, FloorList::filename_, FloorList::loadSwitch_);
        if (no == record->floorIndex) return record->floor;
    }
    return NULL;
}

THUMB int dq6::level::LevelDataUtility::getAreaNoByMapId(int id)
{
    int count = FloorList::binary_.record_;
    for (int i = 0; i < count; i++) {
        FloorList* record = (FloorList*)FloorList::binary_.getRecord(
            i, FloorList::addr_, FloorList::filename_, FloorList::loadSwitch_);
        if (id == record->floorIndex) return record->area;
    }
    return 0;
}
