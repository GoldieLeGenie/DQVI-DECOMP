#pragma ipa file
#include "main/script/ScriptBaseCommand.hpp"

// Like DQ V's script units: a weak vtable that the linker drops (it takes part in the ipa ordering).
struct ScriptCommandWeakVtable : ScriptCommand {
    virtual void initialize(char* scriptParam) {}
    virtual int isEnd() { return 0; }
};

#include "ov004/script/CmdFieldEffect.hpp"
#include "ov004/fld/FieldEffect.hpp"
#include "ov004/fld/FieldVehicleManager.hpp"

#pragma thumb on

inline ScriptCommand::ScriptCommand()
{
}

inline ScriptCommand::~ScriptCommand()
{
}

CmdPlayEffectPegasus g_CmdPlayEffectPegasus;

void CmdPlayEffectPegasus::initialize(char* scriptParam)
{
    fld::FieldVehicleManager::getSingleton()->getPegasus()->startWarpAnimation();
}

void CmdPlayEffectPegasus::execute()
{
}

int CmdPlayEffectPegasus::isEnd()
{
    if (fld::FieldVehicleManager::getSingleton()->getPegasus()->isEndWarp()) {
        return true;
    }
    return false;
}

CmdEffectWaitField g_CmdEffectWaitField;

void CmdEffectWaitField::initialize(char* scriptParam)
{
    PARAM_EFFECT_WAIT_FIELD* param = (PARAM_EFFECT_WAIT_FIELD*)scriptParam;
    dss::Fix32Vector3 pos;
    pos.set(param->posX, param->posY, 0);
    wait_ = param->wait;
    int index = fld::FieldEffectManager::getSingleton().setup(param->type, pos);
    if (wait_ != 0) {
        index_ = index;
    }
}

int CmdEffectWaitField::isEnd()
{
    if (wait_ == 0) {
        return true;
    }
    if (fld::FieldEffectManager::getSingleton().isFinish(index_)) {
        return true;
    }
    return false;
}


void CmdFieldEffect_weakVtable()
{
    ScriptCommandWeakVtable unused;
}
