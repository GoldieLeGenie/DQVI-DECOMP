#include "main/leveldata/LevelDataUtility.hpp"
#include "main/leveldata/FloorList.hpp"
#include "main/leveldata/MapChurch.hpp"
#include "main/global/Global.hpp"

THUMB int dq6::level::LevelDataUtility::getFloorDataIndex(int mapId)
{
    int count = FloorList::binary_.record_;
    for (int i = 0; i < count; i++) {
        FloorList* record = (FloorList*)FloorList::binary_.getRecord(
            i, FloorList::addr_, FloorList::filename_, FloorList::loadSwitch_);
        if (mapId == record->floorIndex) return i;
    }
    return 0;
}

// DQ VI: the MapChurch record of the current map (0: none)
THUMB int dq6::level::LevelDataUtility::getChurchRecordNo()
{
    int mapId = g_Global.nextMapNameId;
    int index = 0;
    MapChurch::setup();
    int count = MapChurch::binary_.record_;
    for (int i = 0; i < count; i++) {
        MapChurch* record = (MapChurch*)MapChurch::binary_.getRecord(
            i, MapChurch::addr_, MapChurch::filename_, MapChurch::loadSwitch_);
        if (mapId == record->floor) {
            index = i;
            break;
        }
    }
    MapChurch::cleanup();
    return index;
}
