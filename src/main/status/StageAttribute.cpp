#include "main/status/StageAttribute.hpp"
#include "main/status/StageInfo.hpp"
#include "main/leveldata/FloorParam.hpp"
#include "main/leveldata/BattleMap.hpp"
#include "main/leveldata/LevelDataUtility.hpp"
#include "nitro/gx.h"

inline unsigned char dq6::level::BattleMap::getR()
{
    return R;
}

inline unsigned char dq6::level::BattleMap::getG()
{
    return G;
}

inline unsigned char dq6::level::BattleMap::getB()
{
    return B;
}

inline unsigned char dq6::level::BattleMap::getMapIndex()
{
    return mapIndex;
}

inline char* dq6::level::BattleMap::getMap()
{
    return map;
}

inline int dq6::level::BattleMap::getType()
{
    return byte_1 & 7;
}

inline char dq6::level::FloorParam::getBattlefloor()
{
    return battlefloor;
}

inline char dq6::level::FloorParam::getEventfloor()
{
    return eventfloor;
}

inline char dq6::level::FloorParam::getOogoe()
{
    return byte_1 & 1;
}

inline char dq6::level::FloorParam::getKeepModelTexture()
{
    return (byte_1 & 2) >> 1;
}

inline char dq6::level::FloorParam::getHiddenCharaAlt()
{
    return (byte_1 & 0xc) >> 2;
}

inline char dq6::level::FloorParam::getIcon_map()
{
    return (byte_1 & 0xf0) >> 4;
}

inline char dq6::level::FloorParam::getIcon_shop()
{
    return byte_2 & 0xf;
}

inline char dq6::level::FloorParam::getRula()
{
    return (byte_2 & 0xf0) >> 4;
}

inline char dq6::level::FloorParam::getRiremito()
{
    return byte_3 & 0xf;
}

inline char dq6::level::FloorParam::getHorsepict()
{
    return (byte_3 & 0xf0) >> 4;
}

inline char dq6::level::FloorParam::getNohorse()
{
    return byte_4 & 0xf;
}

inline char dq6::level::FloorParam::getNopict()
{
    return (byte_4 & 0xf0) >> 4;
}

inline char dq6::level::FloorParam::getSave()
{
    return byte_5 & 0xf;
}

inline char dq6::level::FloorParam::getEncount()
{
    return (byte_5 & 0xf0) >> 4;
}

inline unsigned int ExcelBinaryData::getRecordCount()
{
    return record_;
}

inline unsigned int dq6::level::BattleMap::getArraySize()
{
    return binary_.getRecordCount();
}

inline dq6::level::BattleMap* dq6::level::BattleMap::getRecord(int index)
{
    return (BattleMap*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

inline dq6::level::FloorParam* dq6::level::FloorParam::getRecord(int index)
{
    return (FloorParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

THUMB status::StageAttribute::StageAttribute()
{
}

THUMB status::StageAttribute::~StageAttribute()
{
}

THUMB void status::StageAttribute::initialize()
{
    flag_.clear();
    dss::strcpy_s(mapName_, sizeof(mapName_), "caf1");
    map_ = NULL;
    dss::strcpy_s(btlMapName_, sizeof(btlMapName_), "btl_pl_d");
    btlMap_ = NULL;
    dss::strcpy_s(evBtlMapName_, sizeof(evBtlMapName_), "btl_pl_d");
    evBtlMap_ = NULL;
    mapCorrectIndex_ = -1;
    shopDataIndex_ = -1;
    unknown90_ = 0;
    normalBtlMapIndex_ = 0;
    eventBtlMapIndex_ = 0;
    battleBackColor_ = 0;
    unknown94_ = 0;
    timestop_ = 0;
    unknown90_ = 0;
}

THUMB void status::StageAttribute::setup(int mapId, int areaIndex)
{
    flag_.clear();
    field_ = 0;
    dss::strcpy_s(mapName_, sizeof(mapName_), dq6::level::g_LevelDataUtility.getMapNameById(mapId));
    map_ = mapName_;
    setupFloor(mapId);
    dq6::level::FloorParam* floorparam = dq6::level::FloorParam::getRecord(dq6::level::g_LevelDataUtility.getFloorDataIndex(mapId));
    setBtlMapIndex(floorparam->getBattlefloor());
    setEvBtlMapIndex(floorparam->getEventfloor());
    mapCorrectIndex_ = dq6::level::g_LevelDataUtility.searchMapCorrectIndex(mapId);
    shopDataIndex_ = dq6::level::g_LevelDataUtility.searchShopDataIndex(areaIndex);
    furnitureIndex_ = dq6::level::g_LevelDataUtility.searchFurnDataIndex(mapId);
}

THUMB void status::StageAttribute::setupField(int fieldType, int mapId)
{
    flag_.clear();
    field_ = 1;
    fieldType_ = fieldType;
    setupFloor(mapId);
    setBtlMapNameOnField(fieldType, dq6::Field);
    dss::strcpy_s(evBtlMapName_, sizeof(evBtlMapName_), btlMapName_);
    evBtlMap_ = evBtlMapName_;
}

THUMB void status::StageAttribute::setupFloor(int mapId)
{
    dq6::level::FloorParam* floorparam = dq6::level::FloorParam::getRecord(dq6::level::g_LevelDataUtility.getFloorDataIndex(mapId));
    setMapIcon(floorparam->getIcon_map());
    setShopIcon(floorparam->getIcon_shop());
    switch (floorparam->getRula()) {
    case 0:
        flag_.flag_ &= ~FLAG_RULA;
        flag_.flag_ &= ~FLAG_RULA_DISABLE;
        break;
    case 1:
        flag_.flag_ |= FLAG_RULA;
        flag_.flag_ &= ~FLAG_RULA_DISABLE;
        break;
    case 2:
        flag_.flag_ |= FLAG_RULA;
        flag_.flag_ |= FLAG_RULA_DISABLE;
        break;
    }
    switch (floorparam->getRiremito()) {
    case 0:
        flag_.flag_ &= ~FLAG_RIREMITO;
        flag_.flag_ &= ~FLAG_RIREMITO_DISABLE;
        break;
    case 1:
        flag_.flag_ |= FLAG_RIREMITO;
        flag_.flag_ &= ~FLAG_RIREMITO_DISABLE;
        break;
    case 2:
        flag_.flag_ |= FLAG_RIREMITO;
        flag_.flag_ |= FLAG_RIREMITO_DISABLE;
        break;
    }
    setAbortSave(floorparam->getSave());
    setOogoe(floorparam->getOogoe());
    setHiddenCharaAlt1(floorparam->getHiddenCharaAlt() == 1);
    setHiddenCharaAlt2(floorparam->getHiddenCharaAlt() == 2);
    setKeepModelTexture(floorparam->getKeepModelTexture());
    unknown94_ = 0;
    if (floorparam->getHorsepict()) {
        flag_.flag_ |= FLAG_BASHA_ENABLE;
        flag_.flag_ |= FLAG_BASHA_ENTER;
    } else {
        flag_.flag_ &= ~FLAG_BASHA_ENABLE;
        flag_.flag_ &= ~FLAG_BASHA_ENTER;
    }
    if (floorparam->getNohorse()) {
        flag_.flag_ &= ~FLAG_BASHA_ENABLE;
    } else {
        flag_.flag_ |= FLAG_BASHA_ENABLE;
    }
    if (floorparam->getNopict()) {
        flag_.flag_ |= FLAG_BASHA_ENABLE;
        flag_.flag_ &= ~FLAG_BASHA_ENTER;
    }
    bool encount = false;
    if (floorparam->getEncount() == 1 || floorparam->getEncount() == 2) {
        encount = true;
    }
    if (encount) {
        flag_.flag_ |= FLAG_ENCOUNT;
    } else {
        flag_.flag_ &= ~FLAG_ENCOUNT;
    }
    bool eventEncount = false;
    if (floorparam->getEncount() == 3 || floorparam->getEncount() == 4) {
        eventEncount = true;
    }
    if (eventEncount) {
        flag_.flag_ |= FLAG_EVENT_ENCOUNT;
    } else {
        flag_.flag_ &= ~FLAG_EVENT_ENCOUNT;
    }
}

THUMB void status::StageAttribute::cleanup()
{
}

THUMB void status::StageAttribute::setMapIcon(int flag)
{
    if (flag) {
        flag_.flag_ |= FLAG_MAPICON;
    } else {
        flag_.flag_ &= ~FLAG_MAPICON;
    }
}

THUMB bool status::StageAttribute::isMapIcon() const
{
    return flag_.check(FLAG_MAPICON);
}

THUMB void status::StageAttribute::setShopIcon(int flag)
{
    if (flag) {
        flag_.flag_ |= FLAG_SHOPICON;
    } else {
        flag_.flag_ &= ~FLAG_SHOPICON;
    }
}

THUMB bool status::StageAttribute::isShopIcon() const
{
    return flag_.check(FLAG_SHOPICON);
}

THUMB bool status::StageAttribute::isRula() const
{
    return flag_.check(FLAG_RULA);
}

THUMB void status::StageAttribute::setRulaDisable(int flag)
{
    if (flag) {
        flag_.flag_ |= FLAG_RULA_DISABLE;
    } else {
        flag_.flag_ &= ~FLAG_RULA_DISABLE;
    }
}

THUMB bool status::StageAttribute::isRulaDisable() const
{
    return flag_.check(FLAG_RULA_DISABLE);
}

THUMB bool status::StageAttribute::isRiremito() const
{
    return flag_.check(FLAG_RIREMITO);
}

THUMB void status::StageAttribute::setRiremitoDisable(int flag)
{
    if (flag) {
        flag_.flag_ |= FLAG_RIREMITO_DISABLE;
    } else {
        flag_.flag_ &= ~FLAG_RIREMITO_DISABLE;
    }
}

THUMB bool status::StageAttribute::isRiremitoDisable() const
{
    return flag_.check(FLAG_RIREMITO_DISABLE);
}

THUMB void status::StageAttribute::setShopListDisable(int flag)
{
    if (flag) {
        flag_.flag_ |= FLAG_SHOP_LIST_DISABLE;
    } else {
        flag_.flag_ &= ~FLAG_SHOP_LIST_DISABLE;
    }
}

THUMB bool status::StageAttribute::isShopListDisable() const
{
    return flag_.check(FLAG_SHOP_LIST_DISABLE);
}

THUMB void status::StageAttribute::setOpenMenuDisable(int flag)
{
    if (flag) {
        flag_.flag_ |= FLAG_OPEN_MENU_DISABLE;
    } else {
        flag_.flag_ &= ~FLAG_OPEN_MENU_DISABLE;
    }
}

THUMB bool status::StageAttribute::isOpenMenuDisable() const
{
    return flag_.check(FLAG_OPEN_MENU_DISABLE);
}

THUMB void status::StageAttribute::setCarriageEnter(int flag)
{
    if (flag) {
        flag_.flag_ |= FLAG_BASHA_ENTER;
    } else {
        flag_.flag_ &= ~FLAG_BASHA_ENTER;
    }
}

THUMB bool status::StageAttribute::isCarriageEnter() const
{
    return flag_.check(FLAG_BASHA_ENTER);
}

THUMB void status::StageAttribute::setCarriageEnable(int flag)
{
    if (flag) {
        flag_.flag_ |= FLAG_BASHA_ENABLE;
    } else {
        flag_.flag_ &= ~FLAG_BASHA_ENABLE;
    }
}

THUMB bool status::StageAttribute::isCarriageEnable() const
{
    return flag_.check(FLAG_BASHA_ENABLE);
}

THUMB void status::StageAttribute::setEncount(int flag)
{
    if (flag) {
        flag_.flag_ |= FLAG_ENCOUNT;
    } else {
        flag_.flag_ &= ~FLAG_ENCOUNT;
    }
}

THUMB bool status::StageAttribute::isEncount() const
{
    return flag_.check(FLAG_ENCOUNT);
}

THUMB void status::StageAttribute::setOogoe(int flag)
{
    if (flag) {
        flag_.flag_ |= FLAG_OOGOE;
    } else {
        flag_.flag_ &= ~FLAG_OOGOE;
    }
}

THUMB bool status::StageAttribute::isOogoe() const
{
    return flag_.check(FLAG_OOGOE);
}

THUMB void status::StageAttribute::setHiddenCharaAlt1(int flag)
{
    if (flag) {
        flag_.flag_ |= FLAG_HIDDEN_CHARA_ALT1;
    } else {
        flag_.flag_ &= ~FLAG_HIDDEN_CHARA_ALT1;
    }
}

THUMB bool status::StageAttribute::isHiddenCharaAlt1() const
{
    return flag_.check(FLAG_HIDDEN_CHARA_ALT1);
}

THUMB void status::StageAttribute::setHiddenCharaAlt2(int flag)
{
    if (flag) {
        flag_.flag_ |= FLAG_HIDDEN_CHARA_ALT2;
    } else {
        flag_.flag_ &= ~FLAG_HIDDEN_CHARA_ALT2;
    }
}

THUMB bool status::StageAttribute::isHiddenCharaAlt2() const
{
    return flag_.check(FLAG_HIDDEN_CHARA_ALT2);
}

THUMB void status::StageAttribute::setAbortSave(int flag)
{
    if (flag) {
        flag_.flag_ |= FLAG_ABORT_SAVE;
    } else {
        flag_.flag_ &= ~FLAG_ABORT_SAVE;
    }
}

THUMB void status::StageAttribute::setIkadaArea(int flag)
{
    if (flag) {
        flag_.flag_ |= FLAG_IKADA_AREA;
    } else {
        flag_.flag_ &= ~FLAG_IKADA_AREA;
    }
}

THUMB void status::StageAttribute::setDisableGround(int flag)
{
    if (flag) {
        flag_.flag_ |= FLAG_DISABLE_GROUND;
    } else {
        flag_.flag_ &= ~FLAG_DISABLE_GROUND;
    }
}

THUMB bool status::StageAttribute::isDisableGround() const
{
    return flag_.check(FLAG_DISABLE_GROUND);
}

THUMB void status::StageAttribute::setEnableGroundFailed(int flag)
{
    if (flag) {
        flag_.flag_ |= FLAG_ENABLE_GROUND_FAILED;
    } else {
        flag_.flag_ &= ~FLAG_ENABLE_GROUND_FAILED;
    }
}

THUMB bool status::StageAttribute::isKeepModelTexture() const
{
    return flag_.check(FLAG_KEEP_MODEL_TEXTURE);
}

THUMB void status::StageAttribute::setKeepModelTexture(int flag)
{
    if (flag) {
        flag_.flag_ |= FLAG_KEEP_MODEL_TEXTURE;
    } else {
        flag_.flag_ &= ~FLAG_KEEP_MODEL_TEXTURE;
    }
}

THUMB bool status::StageAttribute::isEnableGroundFailed() const
{
    return flag_.check(FLAG_ENABLE_GROUND_FAILED);
}

THUMB void status::StageAttribute::setBtlMapName(const char* name)
{
    dss::strcpy_s(btlMapName_, sizeof(btlMapName_), name);
    btlMap_ = btlMapName_;
}

THUMB void status::StageAttribute::setBtlMapNameOnField(int fieldType, int land)
{
    if ((unsigned int)fieldType <= 1) {
        switch (land) {
        case dq6::Floor:
            setBtlMapIndex(1);
            break;
        case dq6::Sea:
            setBtlMapIndex(7);
            break;
        case dq6::Desert:
            setBtlMapIndex(3);
            break;
        case dq6::Mountain:
        case dq6::Lock:
            setBtlMapIndex(5);
            break;
        case dq6::Pond:
            setBtlMapIndex(8);
            break;
        case dq6::Bush:
        case dq6::Field:
            setBtlMapIndex(1);
            break;
        case dq6::Forest:
            setBtlMapIndex(9);
            break;
        case dq6::Island:
            setBtlMapIndex(0xb);
            break;
        case 10:
            setBtlMapIndex(0xc);
            break;
        }
    } else if (fieldType == 3) {
        switch (land) {
        case dq6::Desert:
            setBtlMapIndex(0xf);
            break;
        case dq6::Mountain:
        case dq6::Lock:
            setBtlMapIndex(0x10);
            break;
        case dq6::Pond:
            setBtlMapIndex(0x11);
            break;
        case dq6::Bush:
        case dq6::Field:
            setBtlMapIndex(0xe);
            break;
        case dq6::Forest:
            setBtlMapIndex(0x12);
            break;
        case dq6::Sea:
        case dq6::Floor:
            setBtlMapIndex(0xe);
            break;
        }
    } else if (fieldType == 2) {
        setBtlMapIndex(0xd);
    }
    getBtlMapName();
    dq6::level::BattleMap* battleMap = getBattleMap(normalBtlMapIndex_);
    battleBackColor_ = GX_RGB(battleMap->getR(), battleMap->getG(), battleMap->getB());
    btlMap_ = btlMapName_;
}

THUMB char* status::StageAttribute::getBtlMapName()
{
    int index = btlMapIndex_;
    if (field_ == 1 && (unsigned int)fieldType_ <= 1) {
        if (getBattleMap(normalBtlMapIndex_)->getType() != 4) {
            btlMapName_[6] = '_';
            switch (g_StageInfo.getTimeZone()) {
            case 0:
            case 1:
            case 2:
                btlMapName_[7] = 'd';
                break;
            case 4:
                index++;
                btlMapName_[7] = 'n';
                break;
            }
        }
        btlMapName_[8] = 0;
    }
    if (index != 0) {
        dq6::level::BattleMap* battleMap = getBattleMap(index);
        battleBackColor_ = GX_RGB(battleMap->getR(), battleMap->getG(), battleMap->getB());
    }
    return btlMap_;
}

THUMB char* status::StageAttribute::getEvBtlMapName()
{
    dq6::level::BattleMap* battleMap = getBattleMap(eventBtlMapIndex_);
    battleBackColor_ = GX_RGB(battleMap->getR(), battleMap->getG(), battleMap->getB());
    if (eventBtlMapIndex_ != 0) {
        battleMap = getBattleMap(eventBtlMapIndex_);
        battleBackColor_ = GX_RGB(battleMap->getR(), battleMap->getG(), battleMap->getB());
    }
    return evBtlMap_;
}

// getEvBtlMapName is called, not inlined
#pragma dont_inline on
THUMB void status::StageAttribute::setEvBtlMapToBtlMap()
{
    btlMapIndex_ = eventBtlMapIndex_;
    btlMap_ = getEvBtlMapName();
}
#pragma dont_inline reset

THUMB void status::StageAttribute::setMapName(const char* name)
{
    dss::strcpy_s(mapName_, sizeof(mapName_), name);
    map_ = mapName_;
}

THUMB char* status::StageAttribute::getMapName() const
{
    return map_;
}

THUMB unsigned short status::StageAttribute::getBattleMapBackColor()
{
    return battleBackColor_;
}

THUMB void status::StageAttribute::setBtlMapIndex(int index)
{
    normalBtlMapIndex_ = index;
    btlMapIndex_ = index;
    dq6::level::BattleMap* battleMap = getBattleMap(normalBtlMapIndex_);
    dss::strcpy_s(btlMapName_, sizeof(btlMapName_), battleMap->getMap());
    btlMap_ = btlMapName_;
    battleBackColor_ = GX_RGB(battleMap->getR(), battleMap->getG(), battleMap->getB());
}

THUMB void status::StageAttribute::setEvBtlMapIndex(int index)
{
    eventBtlMapIndex_ = index;
    dss::strcpy_s(evBtlMapName_, sizeof(evBtlMapName_), getBattleMap(index)->getMap());
    evBtlMap_ = evBtlMapName_;
}

THUMB dq6::level::BattleMap* status::StageAttribute::getBattleMap(int battleIndex)
{
    int count = dq6::level::BattleMap::getArraySize();
    for (int i = 0; i < count; i++) {
        if (battleIndex == dq6::level::BattleMap::getRecord(i)->getMapIndex()) {
            return dq6::level::BattleMap::getRecord(i);
        }
    }
    return NULL;
}
