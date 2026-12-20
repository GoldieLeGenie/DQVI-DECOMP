#include "ov001/town/TownSystem.hpp"
#include "ov001/town/TownCharacterManager.hpp"
#include "ov001/script/ScriptMapCommand.hpp"
#include "main/cmn/SaveScriptManager.hpp"
#include "main/global/Global.hpp"
#include "main/script/ScriptSystem.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/StoryStatus.hpp"
#include "main/status/StageTemporary.hpp"

#pragma thumb on

inline void MapObjGimmickMove::clear()
{
    count_ = 0;
    execNo_ = -1;
}

twn::TownSystemScript::TownSystemScript()
{
}

twn::TownSystemScript::~TownSystemScript()
{
}

// DQ VI: no Kimera symbol set-up here
void twn::TownSystemScript::initialize()
{
    eventLock_ = 0;
    scriptSearch_ = 0;
    g_MapObjGimmickMove.clear();
    if (g_Global.nextMapNameId != g_Global.prevMapNameId) {
        cmn::SaveScriptManager::getSingleton()->initialize();
    }
    if (status::g_BattleResult.playerDemolitionMessage_ != 2) {
        g_StageTemporary.returnGame_ = 1;
    }
    ScriptSystem::getSingleton()->initialize(status::g_Story.chapter_, 0);
    g_StageTemporary.returnGame_ = 0;
    TownCharacterManager::getSingleton()->setupAfterScriptStartup();
}

void twn::TownSystemScript::terminate()
{
    ScriptSystem::getSingleton()->terminate();
}

void twn::TownSystemScript::execute()
{
    trigger_ = true;
    ScriptSystem::getSingleton()->execute();
    scriptSearch_ = 0;
}

void twn::TownSystemScript::draw()
{
}

void twn::TownSystemScript::setEventLock(bool flag)
{
    if (flag == true) {
        eventLock_++;
    } else {
        eventLock_--;
    }
}

bool twn::TownSystemScript::isEventLock()
{
    if (eventLock_ > 0) {
        return true;
    }
    return false;
}
