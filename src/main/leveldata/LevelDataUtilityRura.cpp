#include "main/leveldata/LevelDataUtility.hpp"
#include "main/leveldata/VehicleData.hpp"
#include "main/global/Global.hpp"
#include "main/status/StoryStatus.hpp"
#include "main/status/GameFlag.hpp"
#pragma always_inline off

THUMB int dq6::level::LevelDataUtility::getRuraIndex(int flag)
{
    int fieldType = g_Global.getFieldType();
    if (flag == 38) {
        switch (fieldType) {
        case 0: return 17;
        case 1:
        case 2:
            if (status::g_Story.chapter_ < 3) return 54;
            return 5;
        case 3: return 5;
        }
    }
    int indices[39] = {0};
    for (int i = 0; i < 39; i++) indices[i] = 0;
    bool flagAD = g_AreaFlag.check(0xad);
    bool flag190 = g_AreaFlag.check(0x190);
    bool flag1A2 = g_AreaFlag.check(0x1a2);
    bool flag1AF = g_AreaFlag.check(0x1af);
    int index = 1;
    for (int i = 1; i < 46; i++) {
        VehicleData* first = (VehicleData*)VehicleData::binary_.getRecord(
            i, VehicleData::addr_, VehicleData::filename_, VehicleData::loadSwitch_);
        VehicleData* second = (VehicleData*)VehicleData::binary_.getRecord(
            i + 1, VehicleData::addr_, VehicleData::filename_, VehicleData::loadSwitch_);
        if (first->placeNum == second->placeNum) {
            if (!flagAD) {
                if ((char)((first->byte_1 & 0x10) >> 4) == 1) indices[index] = first->id;
                else indices[index] = second->id;
            } else if (!flag190) {
                if ((char)(first->byte_1 & 1) == 1) indices[index] = first->id;
                else indices[index] = second->id;
            } else if (!flag1A2) {
                if ((char)((first->byte_1 & 2) >> 1) == 1) indices[index] = first->id;
                else indices[index] = second->id;
            } else if (!flag1AF) {
                if ((char)((first->byte_1 & 4) >> 2) == 1) indices[index] = first->id;
                else indices[index] = second->id;
            } else {
                if ((char)((first->byte_1 & 8) >> 3) == 1) indices[index] = first->id;
                else indices[index] = second->id;
            }
            i++;
        } else {
            indices[index] = first->id;
        }
        index++;
    }
    return indices[flag];
}
