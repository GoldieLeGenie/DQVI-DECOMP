#include "main/script/ScriptLinkCommand.hpp"
#include "main/script/CommandParam.hpp"
#include "main/script/ScriptSystem.hpp"
#include "main/script/ScriptTypesUtility.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/CommonCalculate.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/ceremony/CeremonySetting.hpp"
#include "main/global/Global.hpp"
#include "main/global/StageLink.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/status/StageTemporary.hpp"
#include "main/status/VehicleStatus.hpp"
#include "main/util/PartUtility.hpp"
#include "ov001/town/TownCharacterManager.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov004/fld/FieldCollMapManager.hpp"
#include "ov004/fld/FieldStage.hpp"
#include "ov004/fld/FieldSystem.hpp"

inline void ScriptSystem::setEnableExecute(bool flag)
{
    executeEnable_ = flag;
}

inline void fld::FieldSystem::setExitSound(int flag)
{
    exitSound_ = flag;
}

inline int Global::getMapNameId()
{
    return nextMapNameId;
}

inline void fld::FieldStage::setSymbolDisp(int uid, int disp)
{
    fieldData.setDispSymbol(uid, disp);
}

inline void ceremony::CeremonySetting::setStaffrollIndex(int index)
{
    staffrollIndex_ = index;
}

inline void ceremony::CeremonySetting::setNextActMap(int index)
{
    nextActMap_ = index;
}

inline void ceremony::CeremonySetting::setNextActPos(dss::Fix32Vector3& pos)
{
    nextActPosition_ = pos;
}

THUMB bool cmd_floor_change(void* scriptParam)
{
    PARAM_FLOOR_CHANGE* param = (PARAM_FLOOR_CHANGE*)scriptParam;
    dss::Fix32Vector3 pos = cmn::CommonCalculate::setVecByParam(param->exitX, param->exitY, param->exitZ);
    short dir = script::ScriptTypesUtility::scriptDirToProgramDir((unsigned char)param->direction);
    cmn::g_BasicMapLink.setDirectLinkTownPosition(param->floor, pos, dir);
    ScriptSystem::getSingleton()->setEnableExecute(false);
    if (utl::PartUtility::isTownPart()) {
        BillboardCharacter::setAllCharaAnim(true);
        TownCharacterManager::getSingleton()->restoreCharacterAnim();
        twn::TownPlayerManager::getSingleton().setAnimation(2);
        if (param->flag == 1) {
            g_StageTemporary.playExitSE_ = 1;
        }
    } else if (utl::PartUtility::isFieldPart() && param->flag == 1) {
        fld::FieldSystem::getSingleton()->setExitSound(true);
    }
    return true;
}

THUMB bool cmd_floor_exit(void* scriptParam)
{
    PARAM_FLOOR_EXIT* param = (PARAM_FLOOR_EXIT*)scriptParam;
    cmn::g_BasicMapLink.setDirectLinkTownSurface(param->floor, param->exitNo);
    ScriptSystem::getSingleton()->setEnableExecute(false);
    if (utl::PartUtility::isTownPart()) {
        BillboardCharacter::setAllCharaAnim(true);
        TownCharacterManager::getSingleton()->restoreCharacterAnim();
        twn::TownPlayerManager::getSingleton().setAnimation(2);
        if (param->flag == 1) {
            g_StageTemporary.playExitSE_ = 1;
        }
    } else if (utl::PartUtility::isFieldPart() && param->flag == 1) {
        fld::FieldSystem::getSingleton()->setExitSound(true);
    }
    return true;
}

THUMB bool cmd_set_map_link_on_off(void* scriptParam)
{
    PARAM_SET_MAP_LINK_ON_OFF* param = (PARAM_SET_MAP_LINK_ON_OFF*)scriptParam;
    cmn::LINK_TYPE type;
    if (param->on_off == 0) {
        type = cmn::NOT_LINK_THIS_TOWN;
    } else {
        type = cmn::LINK_DEFAULT;
    }
    if (utl::PartUtility::isFieldPart()) {
        cmn::g_BasicMapLink.changeLinkData(param->surfaceNo, -1, type, 0, 0);
    }
    if (utl::PartUtility::isTownPart()) {
        cmn::g_BasicMapLink.changeLinkData(param->surfaceNo, -1, type, g_Global.getMapNameId(), 0);
    }
    return true;
}

THUMB bool cmd_change_map_link(void* scriptParam)
{
    PARAM_CHANGE_MAP_LINK* param = (PARAM_CHANGE_MAP_LINK*)scriptParam;
    cmn::g_BasicMapLink.changeLinkData(param->nowId, param->nextId, cmn::LINK_TOWN_TO_TOWN, g_Global.getMapNameId(), param->nextMapName);
    return true;
}

THUMB bool cmd_map_link_field_direct(void* scriptParam)
{
    PARAM_MAP_LINK_FIELD_DIRECT* param = (PARAM_MAP_LINK_FIELD_DIRECT*)scriptParam;
    dss::Fix32Vector3 pos;
    pos.vx.value = param->posX;
    pos.vy.value = param->posY;
    pos.vz = 0L;
    cmn::g_BasicMapLink.setDirectFieldSymbol(param->symbol, pos);
    if (utl::PartUtility::isTownPart()) {
        BillboardCharacter::setAllCharaAnim(true);
        TownCharacterManager::getSingleton()->restoreCharacterAnim();
        twn::TownPlayerManager::getSingleton().setAnimation(2);
        if (param->flag == 1) {
            g_StageTemporary.playExitSE_ = 1;
        }
    } else if (utl::PartUtility::isFieldPart() && param->flag == 1) {
        fld::FieldSystem::getSingleton()->setExitSound(true);
    }
    return true;
}

THUMB bool cmd_is_doorway(void* scriptParam)
{
    PARAM_IS_DOORWAY* param = (PARAM_IS_DOORWAY*)scriptParam;
    if (utl::PartUtility::isTownPart() && util::StageLink::getTownExitIndex() == param->doorway) {
        return true;
    }
    if (utl::PartUtility::isFieldPart() && util::StageLink::getFieldSymbolIndex() == param->doorway) {
        return true;
    }
    return false;
}

THUMB bool cmd_set_town_to_field_link(void* scriptParam)
{
    PARAM_SET_TOWN_TO_FIELD_LINK* param = (PARAM_SET_TOWN_TO_FIELD_LINK*)scriptParam;
    dss::Fix32Vector3 pos;
    pos.set(param->posX, param->posY, 0);
    cmn::g_BasicMapLink.changeLinkData(param->surfaceId, param->symbolNo, cmn::LINK_TOWN_TO_FIELD, g_Global.getMapNameId(), 0, pos);
    return true;
}

THUMB bool cmn_set_field_to_town_link(void* scriptParam)
{
    PARAM_SET_FIELD_TO_TOWN_LINK* param = (PARAM_SET_FIELD_TO_TOWN_LINK*)scriptParam;
    cmn::g_BasicMapLink.changeLinkData(param->symbolNo, param->surfaceId, cmn::LINK_FIELD_TO_TOWN, 0, param->townNameID);
    return true;
}

THUMB bool cmd_field_erase_symbol(void* scriptParam)
{
    PARAM_FIELD_ERASE_SYMBOL* param = (PARAM_FIELD_ERASE_SYMBOL*)scriptParam;
    if (param->disp == 0) {
        fld::FieldStage::getSingleton()->eraseSymbol(param->uid);
        fld::FieldCollMapManager::getSingleton()->pushEraseCollSymbol(param->uid);
    } else {
        fld::FieldStage::getSingleton()->setSymbolDisp(param->uid, param->visible);
        if (param->visible) {
            fld::FieldCollMapManager::getSingleton()->popEraseCollSymbol(param->uid);
        } else {
            fld::FieldCollMapManager::getSingleton()->pushEraseCollSymbol(param->uid);
        }
    }
    return true;
}

THUMB bool cmd_floor_change_ending(void* scriptParam)
{
    PARAM_FLOOR_CHANGE_ENDING* param = (PARAM_FLOOR_CHANGE_ENDING*)scriptParam;
    g_CeremonySetting.setNextActMap(param->floor);
    dss::Fix32Vector3 pos;
    pos.set(param->exitX, param->exitY, param->exitZ);
    g_CeremonySetting.setNextActPos(pos);
    g_CeremonySetting.setStaffrollIndex(param->index);
    g_Global.startStaffroll();
    return true;
}

THUMB bool cmd_maplink_field_vehicle()
{
    cmn::g_cmnPartyInfo.rideOnType_ = 2;
    cmn::g_cmnPartyInfo.keepRideOn_ = 1;
    cmn::g_BasicMapLink.setDirectFieldPosition(0, g_Vehicle.vehicle_[3].position_, g_Vehicle.vehicle_[3].area_);
    return true;
}

THUMB bool cmd_set_field_to_field_link(void* scriptParam)
{
    PARAM_SET_FIELD_TO_FIELD_LINK* param = (PARAM_SET_FIELD_TO_FIELD_LINK*)scriptParam;
    dss::Fix32Vector3 pos;
    pos.set(param->posX, param->posY, 0);
    cmn::g_BasicMapLink.changeLinkData(param->symbolNo, param->nextSymbolNo, cmn::LINK_FIELD_TO_FIELD, 0, 0, pos);
    return true;
}
