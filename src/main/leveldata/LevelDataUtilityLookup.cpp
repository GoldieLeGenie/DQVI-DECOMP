#include "main/leveldata/LevelDataUtility.hpp"
#include "main/leveldata/FurnitureList.hpp"
#include "main/leveldata/ShopIndex.hpp"
#include "main/leveldata/MapCamera.hpp"
#include "main/status/GameFlag.hpp"
#pragma always_inline off

THUMB int dq6::level::LevelDataUtility::searchFurnDataIndex(int floorIndex)
{
    int index = -1;
    FurnitureList::setup();
    int count = FurnitureList::binary_.record_;
    for (int i = 0; i < count; i++) {
        FurnitureList* record = (FurnitureList*)FurnitureList::binary_.getRecord(
            i, FurnitureList::addr_, FurnitureList::filename_, FurnitureList::loadSwitch_);
        if (floorIndex == record->floor) {
            index = i;
            break;
        }
    }
    FurnitureList::cleanup();
    return index;
}

THUMB int dq6::level::LevelDataUtility::searchShopDataIndex(int area)
{
    unsigned int count = ShopIndex::binary_.record_;
    for (int i = 0; i < count; i++) {
        ShopIndex* record = (ShopIndex*)ShopIndex::binary_.getRecord(
            i, ShopIndex::addr_, ShopIndex::filename_, ShopIndex::loadSwitch_);
        if (area == record->area) return i;
    }
    return -1;
}

THUMB int dq6::level::LevelDataUtility::getOverviewFloor(int mapId)
{
    int count = MapCamera::binary_.record_;
    for (int i = 0; i < count; i++) {
        MapCamera* record = (MapCamera*)MapCamera::binary_.getRecord(
            i, MapCamera::addr_, MapCamera::filename_, MapCamera::loadSwitch_);
        if (mapId == record->floorNo) return i;
    }
    return -1;
}

THUMB int dq6::level::LevelDataUtility::getOverviewArea(int areaId)
{
    int count = MapCamera::binary_.record_;
    for (int i = 0; i < count; i++) {
        MapCamera* record = (MapCamera*)MapCamera::binary_.getRecord(
            i, MapCamera::addr_, MapCamera::filename_, MapCamera::loadSwitch_);
        if (areaId == record->areaNo) {
            if (record->flagNo == 0) return i;
            if (!g_AreaFlag.check(record->flagNo)) return i;
        }
    }
    return -1;
}
