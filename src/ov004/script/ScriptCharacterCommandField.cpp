#pragma ipa file
#include "main/script/ScriptBaseCommand.hpp"

// Like DQ V's script units: a weak vtable that the linker drops (it takes part in the ipa ordering).
struct ScriptCommandWeakVtable : ScriptCommand {
    virtual void initialize(char* scriptParam) {}
    virtual int isEnd() { return 0; }
};

#include "ov004/script/ScriptCharacterCommandField.hpp"
#include "main/script/ScriptSleepOffset.hpp"
#include "main/cmn/CommonCalculate.hpp"
#include "main/script/ScriptTypesUtility.hpp"
#include "ov004/fld/FieldCharacterManager.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"

#pragma thumb on

inline ScriptCommand::ScriptCommand()
{
}

inline ScriptCommand::~ScriptCommand()
{
}

inline void CmdFieldCharaMoveParty::terminate()
{
}

inline void CmdFieldCharacterMoveTo::terminate()
{
}

inline void CmdFieldCharacterMove2To::terminate()
{
}

void CmdFieldCharaMoveParty::initialize(char* scriptParam)
{
    PARAM_FIELD_CHARA_MOVE_PARTY* param = (PARAM_FIELD_CHARA_MOVE_PARTY*)scriptParam;
    int ctrl = getPlacementCtrlId();
    dss::Fix32Vector3 pos = fld::FieldCharacterManager::getSingleton()->getPosition(ctrl);
    int last = fld::FieldPlayerManager::getSingleton().getPartyDrawCount();
    target_ = fld::FieldPlayerManager::getSingleton().party_.getMemberPos(last);
    posX_ = pos;
    posX_.vx = target_.vx;
    dss::Fix32 lengthX = posX_.length(pos);
    posY_ = pos;
    posY_.vy = target_.vy;
    dss::Fix32 lengthY = posY_.length(pos);
    dss::Fix32 total = lengthX + lengthY;
    frameX_ = lengthX / total * param->frame;
    frameX_ = frameX_ / 4096;
    frameY_ = lengthY / total * param->frame;
    frameY_ = frameY_ / 4096;
    mode_ = param->mode;
    switch (mode_) {
    case 0:
        fld::FieldCharacterManager::getSingleton()->setSimpleMove(ctrl, posX_, frameX_.value);
        break;
    case 1:
        fld::FieldCharacterManager::getSingleton()->setSimpleMove(ctrl, posY_, frameY_.value);
        break;
    case 2:
        fld::FieldCharacterManager::getSingleton()->setSimpleMove(ctrl, target_, param->frame);
        break;
    }
}

void CmdFieldCharaMoveParty::execute()
{
}

int CmdFieldCharaMoveParty::isEnd()
{
    int ctrl = getPlacementCtrlId();
    dss::Fix32Vector3 pos = fld::FieldCharacterManager::getSingleton()->getPosition(ctrl);
    switch (mode_) {
    case 0:
        if (fld::FieldCharacterManager::getSingleton()->isSimpleMoveEnd(ctrl)) {
            if (pos == target_) {
                return true;
            }
            fld::FieldCharacterManager::getSingleton()->setSimpleMove(ctrl, target_, frameY_.value);
        }
        break;
    case 1:
        if (fld::FieldCharacterManager::getSingleton()->isSimpleMoveEnd(ctrl)) {
            if (pos == target_) {
                return true;
            }
            fld::FieldCharacterManager::getSingleton()->setSimpleMove(ctrl, target_, frameX_.value);
        }
        break;
    case 2:
        if (fld::FieldCharacterManager::getSingleton()->isSimpleMoveEnd(ctrl)) {
            return true;
        }
        break;
    }
    return false;
}

CmdFieldCharaMoveParty gCmdFieldCharaMoveParty;

void CmdFieldCharacterMoveTo::initialize(char* scriptParam)
{
    PARAM_FIELD_CHARACTER_MOVE_TO* param = (PARAM_FIELD_CHARACTER_MOVE_TO*)scriptParam;
    int ctrl = getPlacementCtrlId();
    dss::Fix32Vector3 pos = fld::FieldCharacterManager::getSingleton()->getPosition(ctrl);
    dss::Fix32Vector3 target;
    target.vx.value = param->x;
    target.vy.value = param->y;
    target.vz = pos.vz;
    if (param->relative == 1) {
        target.vx += pos.vx;
        target.vy += pos.vy;
    }
    fld::FieldCharacterManager::getSingleton()->setSimpleMove(ctrl, target, param->value);
}

void CmdFieldCharacterMoveTo::execute()
{
}

int CmdFieldCharacterMoveTo::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (fld::FieldCharacterManager::getSingleton()->isSimpleMoveEnd(ctrl)) {
        return true;
    }
    return false;
}

CmdFieldCharacterMoveTo gCmdFieldCharacterMoveTo;

void CmdFieldCharacterMove2To::initialize(char* scriptParam)
{
    PARAM_FIELD_CHARACTER_MOVE_TO* param = (PARAM_FIELD_CHARACTER_MOVE_TO*)scriptParam;
    int ctrl = getPlacementCtrlId();
    dss::Fix32Vector3 pos = fld::FieldCharacterManager::getSingleton()->getPosition(ctrl);
    dss::Fix32Vector3 target;
    target.vx.value = param->x;
    target.vy.value = param->y;
    target.vz = pos.vz;
    if (param->relative == 1) {
        target.vx += pos.vx;
        target.vy += pos.vy;
    }
    dss::Fix32 speed;
    speed.value = script::ScriptTypesUtility::speedTableToSpeedValue(param->value);
    int frame = cmn::CommonCalculate::getFrameByVector(pos, target, speed);
    fld::FieldCharacterManager::getSingleton()->setSimpleMove(ctrl, target, frame);
}

void CmdFieldCharacterMove2To::execute()
{
}

int CmdFieldCharacterMove2To::isEnd()
{
    int ctrl = getPlacementCtrlId();
    if (fld::FieldCharacterManager::getSingleton()->isSimpleMoveEnd(ctrl)) {
        return true;
    }
    return false;
}

CmdFieldCharacterMove2To gCmdFieldCharacterMove2To;

bool cmdSetFieldCharacterPosition(void* scriptParam)
{
    PARAM_SET_FIELD_CHARACTER_POSITION* param = (PARAM_SET_FIELD_CHARACTER_POSITION*)scriptParam;
    int ctrl = getPlacementCtrlId();
    dss::Fix32Vector3 pos;
    pos.vx.value = param->x;
    pos.vy.value = param->y;
    fld::FieldCharacterManager::getSingleton()->setPosition(ctrl, pos);
    return true;
}

void ScriptCharacterCommandField_weakVtable()
{
    ScriptCommandWeakVtable unused;
}
