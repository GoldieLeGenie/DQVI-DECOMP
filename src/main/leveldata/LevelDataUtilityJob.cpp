#include "main/leveldata/LevelDataUtility.hpp"
#include "main/leveldata/PlayerJob.hpp"

THUMB int dq6::level::LevelDataUtility::getPlayerJobMagic(
    DQ6_PLAYER_JOB job, int level, bool battle, int& action1, int& action2)
{
    PlayerJob* data = (PlayerJob*)PlayerJob::binary_.getRecord(
        job, PlayerJob::addr_, PlayerJob::filename_, PlayerJob::loadSwitch_);
    int count = 0;
    int battle1[8] = {
        data->battleAction1Level1, data->battleAction1Level2,
        data->battleAction1Level3, data->battleAction1Level4,
        data->battleAction1Level5, data->battleAction1Level6,
        data->battleAction1Level7, data->battleAction1Level8,
    };
    int battle2[8] = {
        data->battleAction2Level1, data->battleAction2Level2,
        data->battleAction2Level3, data->battleAction2Level4,
        data->battleAction2Level5, data->battleAction2Level6,
        data->battleAction2Level7, data->battleAction2Level8,
    };
    int field1[8] = {
        data->fieldActionLevel1, data->fieldActionLevel2,
        data->fieldActionLevel3, data->fieldActionLevel4,
        data->fieldActionLevel5, data->fieldActionLevel6,
        data->fieldActionLevel7, data->fieldActionLevel8,
    };
    int field2[8] = {
        (char)((data->byte_34 & 0x08) >> 3),
        (char)((data->byte_34 & 0x10) >> 4),
        (char)((data->byte_34 & 0x20) >> 5),
        (char)((data->byte_34 & 0x40) >> 6),
        (char)((data->byte_34 & 0x80) >> 7),
        (char)(data->byte_35 & 0x01),
        (char)((data->byte_35 & 0x02) >> 1),
        (char)((data->byte_35 & 0x04) >> 2),
    };
    if (battle == true) {
        if (battle1[level - 1] != 0) count++;
        if (battle2[level - 1] != 0) count++;
        action1 = battle1[level - 1];
        action2 = battle2[level - 1];
    } else {
        if (field1[level - 1] != 0) count++;
        if (field2[level - 1] != 0) count++;
        action1 = field1[level - 1];
        action2 = field2[level - 1];
    }
    return count;
}
