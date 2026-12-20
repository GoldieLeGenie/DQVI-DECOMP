#pragma ipa file
#include "main/global/StageLink.hpp"
#include "main/dss/DssCore.hpp"
#include "main/data/FileLoader.hpp"
#include "main/leveldata/LevelDataUtility.hpp"

MAP_LINK_TBL util::StageLink::link_;
CMapLink util::StageLink::mapLink_;
int util::StageLink::townExitIndex_ = -1;
int util::StageLink::fieldSymbolIndex_ = -1;
DataObject util::StageLink::mapLinkData_;
DataObject util::StageLink::mapLinkOneData_;

THUMB void util::StageLink::initialize()
{
    mapLinkData_.setup("data/map/map_link.bin", 1, 0);
    mapLink_.setup(mapLinkData_.getAddr());
    if (dss::g_File.isExist("data/map/map_link_one.bin", dss::File::Switching)) {
        mapLinkOneData_.setup("data/map/map_link_one.bin", 1, 0);
        mapLink_.setup_oneway(mapLinkOneData_.getAddr(), mapLinkOneData_.getSize());
    } else {
        mapLink_.setup_oneway(0, 0);
    }
}

THUMB int util::StageLink::searchLink(int id, int exit)
{
    MAP_LINK_TBL tbl;
    if (id == 9999) {
        tbl = mapLink_.search(id, exit | 0x70000);
    } else {
        tbl = mapLink_.search(id, exit);
    }
    link_ = tbl;
    return tbl.map_id;
}

THUMB util::StageLinkTarget util::StageLink::getLink(int id, int exit)
{
    MAP_LINK_TBL tbl;
    if (id == 9999) {
        tbl = mapLink_.search(id, exit | 0x70000);
    } else {
        tbl = mapLink_.search(id, exit);
    }
    StageLinkTarget target;
    target.mapId_ = tbl.map_id;
    target.target_ = tbl.target_id;
    return target;
}

THUMB int util::StageLink::getLinkTarget()
{
    return link_.target_id;
}

THUMB void util::StageLink::setTownExitIndex(int index)
{
    townExitIndex_ = index;
}

THUMB void util::StageLink::resetTownExitIndex()
{
    townExitIndex_ = -1;
}

THUMB int util::StageLink::getTownExitIndex()
{
    return townExitIndex_;
}

THUMB void util::StageLink::setFieldSymbolIndex(int index)
{
    fieldSymbolIndex_ = index;
}

THUMB int util::StageLink::getFieldSymbolIndex()
{
    return fieldSymbolIndex_;
}

THUMB int util::StageLink::getOnewayOut(int exit, int index)
{
    return mapLink_.search_oneway_out(exit, index);
}

THUMB unsigned int util::StageLink::getOnewaySize()
{
    return mapLink_.m_noneway;
}

THUMB unsigned short util::StageLink::getStageTypeByMapId(int mapId)
{
    int area = dq6::level::g_LevelDataUtility.getAreaNoByMapId(mapId);
    for (int id = mapId; area == dq6::level::g_LevelDataUtility.getAreaNoByMapId(id); id--) {
        MAP_LINK_TBL tbl;
        tbl = mapLink_.search(id, 0x70001);
        if (tbl.map_id != 0 && tbl.target_id != 0) {
            return tbl.target_id;
        }
    }
    for (int id = mapId + 1; area == dq6::level::g_LevelDataUtility.getAreaNoByMapId(id); id++) {
        MAP_LINK_TBL tbl;
        tbl = mapLink_.search(id, 0x70001);
        if (tbl.map_id != 0 && tbl.target_id != 0) {
            return tbl.target_id;
        }
    }
    return 0;
}
