#include "ov001/town/TownSystem.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownWindowSystem.hpp"
#include "main/town/TownCommandEncount.hpp"
#include "main/dss/Pad.hpp"
#include "main/global/Global.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/window/MenuStateControl.hpp"
#include "main/window/MessageControl.hpp"

#pragma thumb on

static inline twn::TownPlayerAction& getTownPlayerAction(twn::TownPlayerManager& manager)
{
    return *(twn::TownPlayerAction*)((char*)&manager + 0x1554);
}

int twn::TownMenuCommand::isExec()
{
    if (dss::g_Pad.edge() & 0x400) {
        if (!fadeEffector.isFadeEnd()) {
            return false;
        }
        message_ = false;
        if (status::g_StageAttribute.isOpenMenuDisable() == true) {
            if (g_Global.areaNo_ == 0x7f || g_Global.areaNo_ == 0xd8) {
                TownWindowSystem::getSingleton().openSystemMessage(0xcc9ca, 1);
                TownWindowSystem::getSingleton().setMessageFlag(false);
                window::gMessageControl.setup();
                message_ = true;
                return true;
            }
            return false;
        }
        window::gMenuStateControl.setupTownMenu();
        return true;
    }
    return false;
}

int twn::TownMenuCommand::isEnd()
{
    if (message_ == true) {
        return window::gMessageControl.messageEnd_;
    }
    return window::gMenuStateControl.menuEnd_;
}

void twn::TownMenuCommand::exec()
{
    if (message_ == true) {
        CommandObjectDefineTownSystem::setMessage();
    } else {
        CommandObjectDefineTownSystem::setXmenu();
    }
}

int twn::TownMessageCommand::isExec()
{
    if (TownWindowSystem::getSingleton().isMessageStart()) {
        window::gMessageControl.setup();
        TownWindowSystem::getSingleton().setMessageFlag(false);
        return true;
    }
    return false;
}

int twn::TownMessageCommand::isEnd()
{
    return window::gMessageControl.messageEnd_;
}

void twn::TownMessageCommand::exec()
{
    CommandObjectDefineTownSystem::setMessage();
}

int twn::TownMaterielMenuCommand::isExec()
{
    if (window::gMenuStateControl.state_ == 0) {
        window::gMenuStateControl.setup();
        return true;
    }
    return false;
}

int twn::TownMaterielMenuCommand::isEnd()
{
    return window::gMenuStateControl.menuEnd_;
}

void twn::TownMaterielMenuCommand::exec()
{
    CommandObjectDefineTownSystem::setMateriel();
}

int twn::TownPlayerLockCommand::isExec()
{
    if (TownPlayerManager::getSingleton().isLock() == true) {
        return true;
    }
    return false;
}

int twn::TownPlayerLockCommand::isEnd()
{
    return true;
}

void twn::TownPlayerLockCommand::exec()
{
    CommandObjectDefineTownSystem::setPlayerLock();
}

int twn::TownPlayerMoveCommand::isExec()
{
    TownPlayerManager& manager = TownPlayerManager::getSingleton();
    manager.update();
    if (getTownPlayerAction(manager).isRemote() == true) {
        return true;
    }
    if (TownWindowSystem::getSingleton().isMessageStart()) {
        return true;
    }
    return false;
}

int twn::TownPlayerMoveCommand::isEnd()
{
    return true;
}

void twn::TownPlayerMoveCommand::exec()
{
    if (TownWindowSystem::getSingleton().isMessageStart()) {
        CommandObjectDefineTownSystem::setMessage();
    } else {
        CommandObjectDefineTownSystem::setPlayer();
    }
}

int twn::TownNormalCommand::isExec()
{
    status::g_MenuStatusWork.clearList();
    status::g_MenuStatusWork.menuEventMagic_ = 0;
    return true;
}

int twn::TownNormalCommand::isEnd()
{
    return true;
}

void twn::TownNormalCommand::exec()
{
    CommandObjectDefineTownSystem::setNormal();
}
