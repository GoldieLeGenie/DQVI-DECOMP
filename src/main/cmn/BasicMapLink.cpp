#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/CommonCalculate.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/global/Global.hpp"
#include "main/global/StageLink.hpp"
#include "main/leveldata/FieldSymbol.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "main/leveldata/VehicleData.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/StageInfo.hpp"
#include "main/status/StageTemporary.hpp"
#include "main/util/PartUtility.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"
#include "ov004/fld/FieldStage.hpp"
#include "ov004/fld/FieldSystem.hpp"

#pragma thumb on

inline dq6::level::FieldSymbol* dq6::level::FieldSymbol::getRecord(int index)
{
    return (FieldSymbol*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline unsigned int dq6::level::FieldSymbol::getArraySize()
{
    return binary_.record_;
}

inline unsigned short dq6::level::FieldSymbol::getUid()
{
    return uid;
}

inline char dq6::level::FieldSymbol::getWorld()
{
    return byte_1 & 7;
}

inline char dq6::level::FieldSymbol::getWalkType()
{
    return (byte_2 & 0xf0) >> 4;
}

inline dq6::level::VehicleData* dq6::level::VehicleData::getRecord(int index)
{
    return (VehicleData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline unsigned short dq6::level::VehicleData::getPlaceNum()
{
    return placeNum;
}

inline unsigned short dq6::level::VehicleData::getFloor()
{
    return unknown12_;
}

inline int Global::getMapNameId()
{
    return nextMapNameId;
}

void cmn::BasicMapLink::setup()
{
    mapLinkDataCount_ = 0;
    rectLinkCount_ = 0;
}

void cmn::BasicMapLink::execMapLink(LINK_WHERE_TO where, int index, int mapNameId)
{
    if (where == LINK_TO_TOWN) {
        util::StageLink::setTownExitIndex(index);
        g_Global.startTown(mapNameId);
    } else if (where == LINK_TO_FIELD) {
        util::StageLink::setFieldSymbolIndex(index);
        g_Global.nextFieldType_ = getFieldTypeBySurface(index);
        g_Global.startField(g_Global.getFieldMapId((dq6::FIELD_TYPE)g_Global.nextFieldType_));
    }
}

dss::Fix32Vector3& cmn::BasicMapLink::getLinkEndPosition(dss::Fix32Vector3& pos)
{
    static dss::Fix32Vector3 result(0, 0, 0);
    result = pos;
    switch (linkType_) {
    case LINK_EXTRA_TOWN:
        return linkPos_;
    case LINK_TOWN_TO_FIELD:
    case LINK_TOWN_OFFSET:
        result += offset_;
        return result;
    case LINK_FIELD_ABS_POS:
        return offset_;
    }
    return pos;
}

short cmn::BasicMapLink::getLinkEndDirection(short dir)
{
    if (linkType_ == LINK_TOWN_TO_FIELD || linkType_ == LINK_EXTRA_TOWN || linkType_ == LINK_FIELD_ABS_POS) {
        return linkDir_;
    }
    return dir;
}

int cmn::BasicMapLink::checkFieldChangeLink(int symbol)
{
    if (checkNullSymbol(symbol)) {
        return 4;
    }
    for (int i = 0; i < mapLinkDataCount_; i++) {
        if (symbol == mapLinkData_[i].nowId) {
            switch (mapLinkData_[i].type) {
            case NOT_LINK_THIS_TOWN:
                return 4;
            case LINK_FIELD_TO_TOWN:
                execMapLink(LINK_TO_TOWN, mapLinkData_[i].nextId, mapLinkData_[i].nextMapNameId);
                fld::FieldPlayerManager::getSingleton();
                PlayerManager::setLock(true);
                return 3;
            case LINK_FIELD_TO_FIELD:
                execMapLink(LINK_TO_FIELD, mapLinkData_[i].nextId, mapLinkData_[i].nextMapNameId);
                fld::FieldPlayerManager::getSingleton();
                PlayerManager::setLock(true);
                offset_ = mapLinkData_[i].offsetData;
                linkType_ = LINK_FIELD_TO_FIELD;
                linkDir_ = 4;
                switch (mapLinkData_[i].nowId) {
                case 0x36:
                    g_AreaFlag.set(0x1e7);
                    break;
                case 0x3d:
                    g_AreaFlag.set(0x1e9);
                    break;
                case 0x45:
                    g_AreaFlag.set(0x1e8);
                    break;
                case 0x59:
                    g_AreaFlag.set(0x1e6);
                    break;
                }
                return 9;
            }
        }
    }
    return 0;
}

void cmn::BasicMapLink::setDirectLinkTownSurface(int mapNameId, int exitIndex)
{
    execMapLink(LINK_TO_TOWN, exitIndex, mapNameId);
    linkType_ = EXIT_TOWN;
    PlayerManager::setLock(true);
}

void cmn::BasicMapLink::setDirectLinkTownPosition(int mapNameId, dss::Fix32Vector3& pos, short dir)
{
    linkType_ = LINK_EXTRA_TOWN;
    g_Global.startTown(mapNameId);
    linkPos_ = pos;
    linkDir_ = dir;
}

void cmn::BasicMapLink::changeLinkData(int nowId, int nextId, LINK_TYPE type, int nowMapNameId, int nextMapNameId,
                                       dss::Fix32Vector3& offset)
{
    if (nowMapNameId != 0 && nowMapNameId != g_Global.getMapNameId()) {
        return;
    }
    for (int i = 0; i < mapLinkDataCount_; i++) {
        if (nowId == mapLinkData_[i].nowId) {
            setData(i, nowId, nextId, type, nowMapNameId, nextMapNameId, offset);
            return;
        }
    }
    if (mapLinkDataCount_ < LINK_DATA_COUNT) {
        setData(mapLinkDataCount_, nowId, nextId, type, nowMapNameId, nextMapNameId, offset);
        mapLinkDataCount_++;
    }
}

void cmn::BasicMapLink::changeLinkData(int nowId, int nextId, LINK_TYPE type, int nowMapNameId, int nextMapNameId)
{
    dss::Fix32Vector3 offset(0, 0, 0);
    changeLinkData(nowId, nextId, type, nowMapNameId, nextMapNameId, offset);
}

int cmn::BasicMapLink::checkTownChangeLink(int surface)
{
    switch (linkType_) {
    case EXIT_TOWN:
        return 6;
    case LINK_EXTRA_TOWN:
        return 5;
    }
    for (int i = 0; i < mapLinkDataCount_; i++) {
        if (surface != mapLinkData_[i].nowId) {
            continue;
        }
        MAP_LINK_DATA& data = mapLinkData_[i];
        if (data.nowMapNameId == g_Global.getMapNameId()) {
            switch (data.type) {
            case LINK_TOWN_TO_TOWN:
                execMapLink(LINK_TO_TOWN, data.nextId, data.nextMapNameId);
                twn::TownPlayerManager::getSingleton().setLock(true);
                linkType_ = LINK_TOWN_TO_TOWN;
                return 1;
            case LINK_TOWN_TO_FIELD:
                offset_ = data.offsetData;
                linkType_ = LINK_TOWN_TO_FIELD;
                linkDir_ = 4;
                execMapLink(LINK_TO_FIELD, data.nextId, 0);
                twn::TownPlayerManager::getSingleton().setLock(true);
                g_StageTemporary.idoLinkInFlag_ = 0;
                g_StageTemporary.idoLinkOutFlag_ = 0;
                return 2;
            case NOT_LINK_THIS_TOWN:
                return 4;
            case LINK_TOWN_OFFSET:
                offset_ = data.offsetData;
                linkType_ = LINK_TOWN_OFFSET;
                return 0;
            case LINK_TOWN_TO_TOWN_OFFSET:
                offset_ = data.offsetData;
                linkType_ = LINK_TOWN_OFFSET;
                execMapLink(LINK_TO_TOWN, data.nextId, data.nextMapNameId);
                twn::TownPlayerManager::getSingleton().setLock(true);
                return 1;
            case LINK_DEFAULT:
                return 0;
            }
        }
    }
    return 0;
}

void cmn::BasicMapLink::setDirectFieldSymbol(int symbol, dss::Fix32Vector3& pos)
{
    linkType_ = LINK_TOWN_TO_FIELD;
    offset_ = pos;
    linkDir_ = 4;
    execMapLink(LINK_TO_FIELD, symbol, 0);
    PlayerManager::setLock(true);
    g_StageTemporary.idoLinkInFlag_ = 0;
    g_StageTemporary.idoLinkOutFlag_ = 0;
    PlayerManager::setLock(true);
}

void cmn::BasicMapLink::setTownINN()
{
    dss::Fix32Vector3 pos = twn::TownPlayerManager::getSingleton().getPosition();
    short dir = twn::TownPlayerManager::getSingleton().getDirection();
    setDirectLinkTownPosition(g_Global.getMapNameId(), pos, dir);
}

void cmn::BasicMapLink::setMonstarBookLink()
{
    g_cmnPartyInfo.prevLocation_ = 1;
    if (g_Global.partChangeFlag_ != 0) {
        dss::Fix32Vector3 pos = twn::TownPlayerManager::getSingleton().getPosition();
        short dir = twn::TownPlayerManager::getSingleton().getDirection();
        setDirectLinkTownPosition(g_Global.prevMapNameId, pos, dir);
    } else {
        dss::Fix32Vector3 pos = g_cmnPartyInfo.position_;
        setDirectFieldPosition(g_Global.getFieldType(), pos, g_cmnPartyInfo.dirIdx_);
    }
}

int cmn::BasicMapLink::getFieldTypeBySurface(int surface)
{
    unsigned short id = surface;
    for (unsigned int i = 0; i < dq6::level::FieldSymbol::getArraySize(); i++) {
        if (id == dq6::level::FieldSymbol::getRecord(i)->getUid()) {
            return dq6::level::FieldSymbol::getRecord(i)->getWorld();
        }
    }
    return 0;
}

void cmn::BasicMapLink::eraseSurface(int surface, LINK_TYPE type, int mapNameId)
{
    if (mapNameId == 0) {
        return;
    }
    if (type == NOT_LINK_THIS_TOWN) {
        twn::TownStageManager::getSingleton()->coll_.setEraseSurface(surface, true);
    } else {
        twn::TownStageManager::getSingleton()->coll_.setEraseSurface(surface, false);
    }
}

int cmn::BasicMapLink::getFieldTypeBySymbol(int symbol)
{
    for (unsigned int i = 0; i < dq6::level::FieldSymbol::getArraySize(); i++) {
        if (symbol == dq6::level::FieldSymbol::getRecord(i)->getUid()) {
            return dq6::level::FieldSymbol::getRecord(i)->getWorld();
        }
    }
    return 0;
}

int cmn::BasicMapLink::checkFieldRectLinkNumber(dss::Fix32Vector3& pos)
{
    for (int i = 0; i < rectLinkCount_; i++) {
        if (CommonCalculate::simpleAreaInCheck(rectLinkData_[i].posTopLeft, rectLinkData_[i].posBottomRight, pos) == true) {
            return i;
        }
    }
    return -1;
}

int cmn::BasicMapLink::checkFieldRectLinkByType(dss::Fix32Vector3& pos, int type)
{
    int no = checkFieldRectLinkNumber(pos);
    if (no != -1) {
        RECT_LINK_DATA& rect = rectLinkData_[no];
        MAP_LINK_DATA& link = mapLinkData_[no];
        if (rect.type == type) {
            if (rect.type == RECT_FIELD_TO_TOWN) {
                offset_ = rect.nextPos;
                execMapLink(LINK_TO_TOWN, link.nextId, link.nextMapNameId);
                fld::FieldPlayerManager::getSingleton();
                PlayerManager::setLock(true);
                return rect.nowId;
            }
            linkType_ = LINK_FIELD_ABS_POS;
            offset_ = rect.nextPos;
            linkDir_ = 4;
            execMapLink(LINK_TO_FIELD, rect.type, 0);
            return 1;
        }
    }
    return 0;
}

bool cmn::BasicMapLink::checkEraseSymbolNumber(int symbol)
{
    if (checkNullSymbol(symbol)) {
        return true;
    }
    for (int i = 0; i < mapLinkDataCount_; i++) {
        if (mapLinkData_[i].type == NOT_LINK_THIS_TOWN && symbol == mapLinkData_[i].nowId) {
            return true;
        }
    }
    return false;
}

bool cmn::BasicMapLink::checkChangeLinkSymbolNumber(int symbol)
{
    for (int i = 0; i < mapLinkDataCount_; i++) {
        if (mapLinkData_[i].type != NOT_LINK_THIS_TOWN && symbol == mapLinkData_[i].nowId) {
            return true;
        }
    }
    return false;
}

void cmn::BasicMapLink::setDirectFieldPosition(int fieldType, dss::Fix32Vector3& pos, short dir)
{
    PlayerManager::setLock(true);
    linkType_ = LINK_FIELD_ABS_POS;
    offset_ = pos;
    g_Global.nextFieldType_ = fieldType;
    g_Global.startField();
    PlayerManager::setLock(true);
    linkDir_ = dir;
}

void cmn::BasicMapLink::setRuraLink()
{
    int townId = g_StageTemporary.getRuraTownID();
    int index = dq6::level::g_LevelDataUtility.getRuraIndex(townId);
    dq6::level::VehicleData* data = dq6::level::VehicleData::getRecord(index);
    if (data->getPlaceNum() == 0) {
        dss::Fix32Vector3 pos;
        switch (townId) {
        case 0x16:
            pos.vx = 1L;
            pos.vy = 5L;
            pos.vz = 7L;
            break;
        case 0x25:
            pos.vx = 0L;
            pos.vy = 5L;
            pos.vz = 5L;
            break;
        case 0xe:
            pos.vx = -7L;
            pos.vy = 5L;
            pos.vz = 8L;
            break;
        }
        g_cmnPartyInfo.playFallSe_ = 0;
        setDirectLinkTownPosition(data->getFloor(), pos, 0);
    } else {
        execMapLink(LINK_TO_FIELD, data->getPlaceNum(), 0);
        status::g_StageInfo.initDoorOpenFlag();
    }
}

void cmn::BasicMapLink::setData(int index, int nowId, int nextId, LINK_TYPE type, int nowMapNameId, int nextMapNameId,
                                dss::Fix32Vector3& offset)
{
    MAP_LINK_DATA* data = &mapLinkData_[index];
    data->nowId = nowId;
    data->nextId = nextId;
    data->type = type;
    data->offsetData = offset;
    if (nowMapNameId != 0) {
        data->nowMapNameId = nowMapNameId;
    }
    if (nextMapNameId != 0) {
        data->nextMapNameId = nextMapNameId;
    }
    if (utl::PartUtility::isTownPart()) {
        eraseSurface(nowId, type, nowMapNameId);
    }
}

int cmn::BasicMapLink::townPlayerMoveLink()
{
    twn::TownStageManager* stage = twn::TownStageManager::getSingleton();
    int exitIndex = stage->getExitIndex();
    if (exitIndex == -1) {
        moveLink_ = 0;
        return 0;
    }
    if (stage->getHitSurfaceIdByType(5) != -1 && stage->getHitSurfaceIdByType(6) == -1 && g_StageTemporary.idoLinkEnterFlag_ == 0) {
        return 0;
    }
    if (moveLink_ == 0) {
        if (checkTownChangeLink(exitIndex) == 4) {
            return 0;
        }
        if (linkType_ != 0) {
            if (g_StageTemporary.exitSEEnable_ == 1) {
                g_StageTemporary.playExitSE_ = 1;
            }
            moveLink_ = 1;
            return 1;
        }
        int mapNameId = stage->getLinkMapNameId();
        if (mapNameId == 0) {
            return 0;
        }
        if (g_StageTemporary.exitSEEnable_ == 1) {
            g_StageTemporary.playExitSE_ = 1;
        }
        moveLink_ = 1;
        if (mapNameId == 9999) {
            execMapLink(LINK_TO_FIELD, util::StageLink::getLinkTarget(), 0);
            g_StageTemporary.idoLinkInFlag_ = 0;
            g_StageTemporary.idoLinkOutFlag_ = 0;
            return 1;
        }
        char name[12];
        g_Global.getMapNameById(name, mapNameId);
        if (stage->isStageExist(name)) {
            execMapLink(LINK_TO_TOWN, util::StageLink::getLinkTarget(), mapNameId);
            return 1;
        }
    }
    return 0;
}

int cmn::BasicMapLink::fieldPlayerMoveLink()
{
    fld::FieldStage* stage = fld::FieldStage::getSingleton();
    fld::FieldSystem* system = fld::FieldSystem::getSingleton();
    dss::Fix32Vector3 pos = fld::FieldPlayerManager::getSingleton().getPosition();
    int symbol = -1;
    fld::FieldSymbolData* data = stage->fieldData.getSearchSymbolAttach(-14, -12, 14, 6, pos);
    if (data) {
        symbol = data->uid_;
    }
    if (symbol == -1) {
        if (moveLink_ != 0) {
            if (checkFieldRectLinkNumber(pos) == -1) {
                moveLink_ = 0;
            }
        } else if (checkFieldRectLinkByType(pos, RECT_FIELD_TO_TOWN) > 0) {
            system->exitSound_ = 1;
            moveLink_ = 1;
            return 1;
        }
    } else if (moveLink_ == 0) {
        int result = checkFieldChangeLink(symbol);
        if (result == 4) {
            return 0;
        }
        if (result == 3 || result == 9) {
            system->exitSound_ = 1;
            stage->setSymbolFlag(symbol);
            moveLink_ = 1;
            return 0;
        }
        int mapId = util::StageLink::searchLink(9999, symbol);
        if (mapId) {
            if (!isSymbolWalkTypeEnable(symbol)) {
                return 0;
            }
            stage->setSymbolFlag(symbol);
            int target = util::StageLink::getLinkTarget();
            if (mapId == 9999) {
                execMapLink(LINK_TO_FIELD, target, mapId);
            } else {
                execMapLink(LINK_TO_TOWN, target, mapId);
            }
            system->exitSound_ = 1;
            moveLink_ = 1;
            return 1;
        }
    }
    return 0;
}

bool cmn::BasicMapLink::isSymbolWalkTypeEnable(int symbol)
{
    int num = dq6::level::FieldSymbol::getArraySize();
    for (int i = 0; i < num; i++) {
        dq6::level::FieldSymbol* data = dq6::level::FieldSymbol::getRecord(i);
        if (symbol == data->getUid()) {
            if (data->getWalkType() != 0) {
                if (g_cmnPartyInfo.rideOnType_ == 2) {
                    return true;
                }
            } else if (g_cmnPartyInfo.rideOnType_ == 0) {
                return true;
            }
        }
    }
    return false;
}

void cmn::BasicMapLink::setNullSymbol(int symbol)
{
    if (nullSymbolCount_ < NULL_SYMBOL_COUNT) {
        nullSymbol_[nullSymbolCount_] = symbol;
        nullSymbolCount_++;
    }
}

bool cmn::BasicMapLink::checkNullSymbol(int symbol)
{
    for (int i = 0; i < nullSymbolCount_; i++) {
        if (symbol == nullSymbol_[i]) {
            return true;
        }
    }
    return false;
}

void cmn::BasicMapLink::clearNullSymbol()
{
    for (int i = 0; i < NULL_SYMBOL_COUNT; i++) {
        nullSymbol_[i] = 0;
    }
    nullSymbolCount_ = 0;
}

int cmn::BasicMapLink::isSpecialLinkSymbol(int symbol)
{
    if (checkNullSymbol(symbol)) {
        return 4;
    }
    if (checkEraseSymbolNumber(symbol)) {
        return 4;
    }
    if (checkChangeLinkSymbolNumber(symbol)) {
        return 3;
    }
    return 0;
}

namespace cmn {
    BasicMapLink g_BasicMapLink;
}
