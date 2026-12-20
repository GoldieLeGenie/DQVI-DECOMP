#include "main/status/StageInfo.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/global/StageLink.hpp"
#pragma always_inline off

#include "main/cmn/BasicMapLink.hpp"


THUMB void status::StageInfo::setFieldChange(int value)
{
    fieldChangeIndex_ = value;
}

// DQ VI: stage type of a map, from its data or else from the 4th letter of its name ('d': 1, 'm': 3)
THUMB int status::StageInfo::getStageType(int mapId, const char* mapName)
{
    int type = util::StageLink::getStageTypeByMapId(mapId);
    if (type == 0) {
        const char* dungeon = "d";
        const char* mountain = "m";
        char letter[2] = {0};
        for (int i = 0; i < 2; i++) {
            letter[i] = 0;
        }
        letter[0] = mapName[3];
        if (dss::strcmp(letter, dungeon) == 0) {
            return 1;
        }
        if (dss::strcmp(letter, mountain) == 0) {
            return 3;
        }
        return 0;
    }
    return cmn::g_BasicMapLink.getFieldTypeBySymbol(type);
}
