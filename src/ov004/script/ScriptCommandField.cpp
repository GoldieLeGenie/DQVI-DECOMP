#pragma ipa file
#include "main/script/ScriptBaseCommand.hpp"

// Like DQ V's script units: a weak vtable that the linker drops (it takes part in the ipa ordering).
struct ScriptCommandWeakVtable : ScriptCommand {
    virtual void initialize(char* scriptParam) {}
    virtual int isEnd() { return 0; }
};

#include "ov004/script/ScriptCommandField.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/CommonCalculate.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/VehicleBase.hpp"
#include "main/cmn/VehicleManager.hpp"
#include "main/global/Global.hpp"
#include "main/script/ScriptTypesUtility.hpp"
#include "ov004/fld/FieldActionCalculate.hpp"
#include "ov004/fld/FieldCollMapManager.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"
#include "ov004/fld/FieldStage.hpp"

#pragma thumb on

inline ScriptCommand::ScriptCommand()
{
}

inline ScriptCommand::~ScriptCommand()
{
}

inline cmn::PlayerManager* cmn::GameManager::getPlayerManager()
{
    return playerManager_;
}

inline void CmdFieldPlayerMoveTo::execute()
{
}

inline void CmdFieldPlayerMoveTo::terminate()
{
}

inline void CmdFieldMoveLine::execute()
{
}

inline void CmdFieldMoveLine::terminate()
{
}

inline void CmdFieldSymbolAnim::terminate()
{
}

inline void CmdMoveVehicleFieldFrame::terminate()
{
}

inline void CmdMoveVehicleFieldSpeed::terminate()
{
}

THUMB bool cmdSetFieldPlayerPos(void* scriptParam)
{
    PARAM_SET_FIELD_PLAYER_POS* param = (PARAM_SET_FIELD_PLAYER_POS*)scriptParam;
    dss::Fix32Vector3 pos = cmn::CommonCalculate::setVecByParam(param->posX, param->posY, param->posZ);
    fld::FieldPlayerManager::getSingleton().setPosition(pos);
    fld::FieldPlayerManager::getSingleton().party_.setAllPlayerAtFirst();
    return true;
}

THUMB void CmdFieldPlayerMoveTo::initialize(char* scriptParam)
{
    PARAM_FIELD_PLAYER_MOVE_TO* param = (PARAM_FIELD_PLAYER_MOVE_TO*)scriptParam;
    dss::Fix32Vector3 target;
    target.vx.value = param->endX;
    target.vy.value = param->endY;
    target.vz.value = param->endZ;
    dss::Fix32 rate;
    rate.value = script::ScriptTypesUtility::speedTableToSpeedValue(param->speed);
    fld::FieldPlayerManager::getSingleton().setSimpleMove(target, rate, param->absFlag);
}

THUMB int CmdFieldPlayerMoveTo::isEnd()
{
    return fld::FieldPlayerManager::getSingleton().scriptMoveFlag_ == 0;
}

CmdFieldPlayerMoveTo gCmdFieldPlayerMoveTo;

THUMB void CmdFieldMoveLine::initialize(char* scriptParam)
{
    PARAM_FIELD_MOVE_LINE* param = (PARAM_FIELD_MOVE_LINE*)scriptParam;
    int dir = script::ScriptTypesUtility::typeToDirection(param->direction);
    dss::Fix32 target;
    target.value = param->target;
    fld::FieldPlayerManager::getSingleton().setDirectionMove(target, param->direction);
}

THUMB int CmdFieldMoveLine::isEnd()
{
    return fld::FieldPlayerManager::getSingleton().scriptMoveFlag_ == 0;
}

CmdFieldMoveLine gCmdFieldMoveLine;

THUMB void CmdFieldSymbolAnim::initialize(char* scriptParam)
{
    anim_.setup("data/field/symbol/watergate.pack");
}

THUMB void CmdFieldSymbolAnim::execute()
{
    anim_.calcAnim(fld::FieldStage::getSingleton()->fieldData.symbolTexture_[21]);
}

THUMB int CmdFieldSymbolAnim::isEnd()
{
    return anim_.enable_ == 0;
}

CmdFieldSymbolAnim gCmdFieldSymbolAnim;

THUMB bool cmd_field_trriger(void* scriptParam)
{
    PARAM_FIELD_TRRIGER* param = (PARAM_FIELD_TRRIGER*)scriptParam;
    dss::Fix32Vector3 pos = cmn::GameManager::getSingleton().getPlayerManager()->getPosition();
    short idx = cmn::GameManager::getSingleton().getPlayerManager()->getDirection();
    dss::Fix32Vector3 start;
    dss::Fix32Vector3 end;
    start.set(param->startX, param->startY, -1);
    end.set(param->endX, param->endY, 1);
    pos.vz = 0L;
    dss::Fix32Vector3 center = (start + end) / 2 - pos;
    int checkDir = 0;
    int checkArea = param->flag == 0 ? 7 : 6;
    return cmn::CommonCalculate::areaCheck(pos, idx, start, end, checkDir, checkArea);
}

THUMB bool cmdFieldPartyMove2Formation(void* scriptParam)
{
    PARAM_FIELD_PARTY_MOVE2_FORMATION* param = (PARAM_FIELD_PARTY_MOVE2_FORMATION*)scriptParam;
    int charaDir = script::ScriptTypesUtility::typeToDirection(param->charaDir);
    int frmDir = script::ScriptTypesUtility::typeToDirection(param->frmDir);
    int charaIdx = fld::FieldActionCalculate::getIdxByParam4(charaDir);
    dss::Fix32Vector3 fmDir = fld::FieldActionCalculate::getVector3ByDir8(fld::FieldActionCalculate::getIdxByParam4(frmDir));
    fld::FieldPlayerManager::getSingleton().party_.setFormation(fmDir, charaIdx);
    return true;
}

THUMB void CmdMoveVehicleFieldFrame::initialize(char* scriptParam)
{
    PARAM_MOVE_VEHICLE_FIELD* param = (PARAM_MOVE_VEHICLE_FIELD*)scriptParam;
    dss::Fix32Vector3 start;
    dss::Fix32Vector3 target;
    type_ = param->type + 2;
    cmn::VehicleBase* vehicle = cmn::VehicleManager::getVehicle(type_);
    start = vehicle->getPosition();
    switch (param->mode) {
    case 0:
        target.vx.value = param->x;
        target.vy.value = param->y;
        target.vz.value = 0;
        break;
    case 1:
        target.vx.value = param->x + start.vx.value;
        target.vy.value = param->y + start.vy.value;
        target.vz.value = 0;
        break;
    }
    move_.setActionMove(vehicle->getPosition(), target);
    move_.setMoveFrame(param->value);
}

THUMB void CmdMoveVehicleFieldFrame::execute()
{
    cmn::VehicleBase* vehicle = cmn::VehicleManager::getVehicle(type_);
    dss::Fix32Vector3 prev = vehicle->getPosition();
    dss::Fix32Vector3 pos = prev;
    move_.execMove(pos);
    vehicle->setPosition(pos);
    vehicle->setDirection(cmn::VehicleManager::getMoveDiraction(prev, pos));
    move_.moveUpdate();
}

THUMB int CmdMoveVehicleFieldFrame::isEnd()
{
    return move_.isEnd();
}

CmdMoveVehicleFieldFrame gCmdMoveVehicleFieldFrame;

THUMB void CmdMoveVehicleFieldSpeed::initialize(char* scriptParam)
{
    PARAM_MOVE_VEHICLE_FIELD* param = (PARAM_MOVE_VEHICLE_FIELD*)scriptParam;
    dss::Fix32Vector3 start;
    dss::Fix32Vector3 target;
    dss::Fix32Vector3 diff;
    dss::Fix32 speed;
    type_ = param->type + 2;
    cmn::VehicleBase* vehicle = cmn::VehicleManager::getVehicle(type_);
    start = vehicle->getPosition();
    switch (param->mode) {
    case 0:
        target.vx.value = param->x;
        target.vy.value = param->y;
        target.vz.value = 0;
        break;
    case 1:
        target.vx.value = param->x + start.vx.value;
        target.vy.value = param->y + start.vy.value;
        target.vz.value = 0;
        break;
    }
    diff = target - start;
    speed.value = script::ScriptTypesUtility::speedTableToSpeedValue(param->value);
    move_.setActionMove(vehicle->getPosition(), target);
    move_.setMoveSpeed(speed);
}

THUMB void CmdMoveVehicleFieldSpeed::execute()
{
    cmn::VehicleBase* vehicle = cmn::VehicleManager::getVehicle(type_);
    dss::Fix32Vector3 prev = vehicle->getPosition();
    dss::Fix32Vector3 pos = prev;
    move_.execMove(pos);
    vehicle->setPosition(pos);
    vehicle->setDirection(cmn::VehicleManager::getMoveDiraction(prev, pos));
    move_.moveUpdate();
}

THUMB int CmdMoveVehicleFieldSpeed::isEnd()
{
    return move_.isEnd();
}

CmdMoveVehicleFieldSpeed gCmdMoveVehicleFieldSpeed;

THUMB bool cmdSetFieldCollision(void* scriptParam)
{
    PARAM_SET_FIELD_COLLISION* param = (PARAM_SET_FIELD_COLLISION*)scriptParam;
    int x = param->x / 4096 / 16;
    int y = param->y / 4096 / 16;
    int fieldType;
    switch (param->type) {
    case 2:
        fieldType = 1;
        break;
    case 3:
        fieldType = 0;
        break;
    case 5:
        fieldType = 2;
        break;
    default:
        fieldType = g_Global.getFieldType();
        break;
    }
    fld::FieldCollMapManager::getSingleton()->changeColl(param->type, fieldType, x, y, param->erase == 0);
    return true;
}

THUMB bool cmdAvoidLinks(void* scriptParam)
{
    PARAM_AVOID_LINKS* param = (PARAM_AVOID_LINKS*)scriptParam;
    if (param->symbol[0] != 0) {
        cmn::g_BasicMapLink.setNullSymbol(param->symbol[0] + 0x70000);
    }
    if (param->symbol[1] != 0) {
        cmn::g_BasicMapLink.setNullSymbol(param->symbol[1] + 0x70000);
    }
    if (param->symbol[2] != 0) {
        cmn::g_BasicMapLink.setNullSymbol(param->symbol[2] + 0x70000);
    }
    if (param->symbol[3] != 0) {
        cmn::g_BasicMapLink.setNullSymbol(param->symbol[3] + 0x70000);
    }
    if (param->symbol[4] != 0) {
        cmn::g_BasicMapLink.setNullSymbol(param->symbol[4] + 0x70000);
    }
    if (param->symbol[5] != 0) {
        cmn::g_BasicMapLink.setNullSymbol(param->symbol[5] + 0x70000);
    }
    if (param->symbol[6] != 0) {
        cmn::g_BasicMapLink.setNullSymbol(param->symbol[6] + 0x70000);
    }
    if (param->symbol[7] != 0) {
        cmn::g_BasicMapLink.setNullSymbol(param->symbol[7] + 0x70000);
    }
    return true;
}

void ScriptCommandField_weakVtable()
{
    ScriptCommandWeakVtable unused;
}
