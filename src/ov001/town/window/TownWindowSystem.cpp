#include "ov001/town/TownWindowSystem.hpp"
#include "main/menu/MenuAPI.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/window/MessageControl.hpp"


THUMB twn::TownWindowSystem::TownWindowSystem()
{
}

THUMB twn::TownWindowSystem& twn::TownWindowSystem::getSingleton()
{
    static TownWindowSystem m_singleton;
    return m_singleton;
}

THUMB void twn::TownWindowSystem::initialize()
{
    town_message_ = false;
}

THUMB void twn::TownWindowSystem::terminate()
{
}

THUMB void twn::TownWindowSystem::openMessage(int message, int count)
{
    town_message_ = true;
    MenuAPI::openMessage(message, count);
}

THUMB void twn::TownWindowSystem::openCommonMessage()
{
    MenuAPI::openCommonMessage();
    town_message_ = true;
}

THUMB void twn::TownWindowSystem::openSystemMessage(int message, int count)
{
    town_message_ = true;
    MenuAPI::openMenu(&gTownMenu_MESSAGE);
    MenuAPI::openMessageWindowMenu();
    for (int i = 0; i < count; i++) {
        addCommonMessage(message + i);
    }
}

THUMB void twn::TownWindowSystem::openSystemMessage()
{
    MenuAPI::openMenu(&gTownMenu_MESSAGE);
    MenuAPI::openMessageWindowMenu();
    town_message_ = true;
}

THUMB void twn::TownWindowSystem::openTalkMessage()
{
    MenuAPI::openCommonMessage();
    town_message_ = true;
}

THUMB void twn::TownWindowSystem::addCommonMessage(int message)
{
    MenuAPI::addCommonMessage(message);
}

THUMB void twn::TownWindowSystem::serialCommonMessage(int message)
{
    MenuAPI::addMessageSerial(message);
    town_message_ = true;
}

THUMB void twn::TownWindowSystem::waitCommonMessage()
{
    MenuAPI::waitCommonMessage();
}

THUMB void twn::TownWindowSystem::clearCommonMessage()
{
    MenuAPI::clearCommonMessage();
}

THUMB int twn::TownWindowSystem::isMessageStart()
{
    return town_message_;
}

THUMB bool twn::TownWindowSystem::isMessageOpen()
{
    return window::gMessageControl.messageEnd_ == 0;
}

THUMB void twn::TownWindowSystem::setMessageFlag(int flag)
{
    town_message_ = flag;
}

THUMB bool twn::TownWindowSystem::isWait()
{
    return MenuAPI::isWaitMessage();
}
