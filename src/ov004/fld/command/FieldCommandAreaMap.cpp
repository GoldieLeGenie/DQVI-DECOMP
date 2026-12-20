#pragma thumb on
#include "ov004/fld/FieldCommand.hpp"
#include "main/cmn/CommandObjectField.hpp"
#include "main/dss/Pad.hpp"
#include "main/global/Global.hpp"
#include "main/status/StageAttribute.hpp"
#include "ov004/fld/FieldSystem.hpp"
#include "ov019/commonmenu/CommonMenu_Dummy.hpp"
#include "nitro/pad.h"

int fld::FieldCommandAreaMap::isExec()
{
    if (dss::g_Pad.edge() & PAD_BUTTON_Y) {
        if (!fadeEffector.isFadeEnd()) {
            return false;
        }
        if (!status::g_StageAttribute.isMapIcon()) {
            return false;
        }
        FieldSystem::getSingleton()->getWorldMapSystem().openAreaMap();
        gTownMenu_MapInfo.setMapInfo(1);
        return true;
    }
    return false;
}

int fld::FieldCommandAreaMap::isEnd()
{
    FieldSystemWorldMap& map = FieldSystem::getSingleton()->getWorldMapSystem();
    if (dss::g_Pad.edge() & PAD_BUTTON_Y || dss::g_Pad.edge() & PAD_BUTTON_B || dss::g_Pad.edge() & PAD_BUTTON_A ||
        dss::g_Pad.edge() & PAD_BUTTON_X) {
        if (map.isAreaMapOpen()) {
            map.closeAreaMap();
            gTownMenu_MapInfo.close();
        }
    }
    return map.isAreaMapClose();
}

void fld::FieldCommandAreaMap::exec()
{
    CommandObjectDefineFieldSystem::setAreaMap();
}
