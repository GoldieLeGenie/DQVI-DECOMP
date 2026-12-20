#pragma once
#include <globaldefs.h>
#include "main/data/DataObject.hpp"
#include "main/fld/MapLink.hpp"

namespace util {
    // DQ VI: result of StageLink::getLink
    struct StageLinkTarget {
        int mapId_;                             // 0x00
        int target_;                            // 0x04
    };

    struct StageLink {
        static MAP_LINK_TBL link_;              // DQ VI: result of the last searchLink
        static DataObject mapLinkData_;
        static DataObject mapLinkOneData_;      // DQ VI: data/map/map_link_one.bin (one-way links)
        static CMapLink mapLink_;
        static int townExitIndex_;
        static int fieldSymbolIndex_;

        static void initialize();
        static int searchLink(int id, int exit);                // DQ VI: keeps the result in link_, returns its map id
        static StageLinkTarget getLink(int id, int exit);       // DQ VI
        static int getLinkTarget();                             // DQ VI: link_.target_id
        static void setTownExitIndex(int index);
        static void resetTownExitIndex();
        static int getTownExitIndex();
        static void setFieldSymbolIndex(int index);
        static int getFieldSymbolIndex();
        static int getOnewayOut(int exit, int index);           // DQ VI
        static unsigned int getOnewaySize();
        static unsigned short getStageTypeByMapId(int mapId);      // DQ VI: stage type from the map links (exit 0x70001) of the maps of the same area, 0 if none
    };
}
