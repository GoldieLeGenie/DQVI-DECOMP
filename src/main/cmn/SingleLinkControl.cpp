#include "main/cmn/SingleLinkControl.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/global/Global.hpp"
#include "main/global/StageLink.hpp"
#include "main/util/PartUtility.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov004/fld/FieldStage.hpp"

#pragma thumb on

inline int Global::getMapNameId()
{
    return nextMapNameId;
}

namespace cmn {
    SingleLinkControl g_SingleLink;
}

// hides the one-way exits that cannot be taken from this side
void cmn::SingleLinkControl::setSingleLink()
{
    unsigned int size = util::StageLink::getOnewaySize();
    if (utl::PartUtility::isTownPart()) {
        int mapId = g_Global.getMapNameId();
        for (int i = 0; i < size; i++) {
            int surface = util::StageLink::getOnewayOut(mapId, i);
            if (surface) {
                twn::TownStageManager::getSingleton()->eraseSurface(surface);
            }
        }
    } else {
        g_BasicMapLink.clearNullSymbol();
        for (int i = 0; i < size; i++) {
            int symbol = util::StageLink::getOnewayOut(9999, i);
            if (symbol) {
                fld::FieldStage::getSingleton()->fieldData.setDispSymbol(symbol, 0);
                g_BasicMapLink.setNullSymbol(symbol);
            }
        }
    }
}
