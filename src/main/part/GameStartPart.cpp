#include "main/part/GameStartPart.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Pad.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/dss/DisplayPlugin.hpp"
#include "main/dss/OverlaySlot.hpp"
#include "main/global/Global.hpp"
#include "main/leveldata/LoadMessage.hpp"
#include "main/menu/MenuAPI.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/part/GameEndPart.hpp"
#include "main/profile/SaveLoad.hpp"
#include "main/sound/Sound.hpp"
#include "main/sound/SoundManager.hpp"

inline int* dq6::level::LoadMessage::getRecord(int index)
{
    return (int*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

static int active;
GameStartPart g_GameStartPart;

THUMB void GameStartPart::initialize()
{
    changeDisplayPlugin(&dss::g_DISPLAYPLUGIN_SINGLE3D);
    Sound::strmStop(0);
    SoundManager::stop(0);
    g_Global.fadeIn(30);
    loadOverlayByChunks((int)&OVERLAY_1_ID);
    loadWindowOverlay(4, 0);
    cardcheck_ = profile::SaveLoad::isCardOK();
    if (cardcheck_ == 0) {
        return;
    }
    switch (profile::SaveLoad::checkBackup()) {
    case 1:
        break;
    case -1:
        break;
    case -2:
        g_GameEndPart.startWithNextPart(5, MENU_PART);
        return;
    case -3:
        g_GameEndPart.startWithNextPart(6, MENU_PART);
        return;
    case -4:
        g_GameEndPart.start(1);
        return;
    case -5:
        g_GameEndPart.start(4);
        return;
    case -6:
        g_GameEndPart.start(3);
        return;
    case -7:
        g_GameEndPart.start(7);
        return;
    }
    MenuAPI::openMenu(&gMaterielMenu_LOAD);
    active = 1;
    SoundManager::play(2, 5);
    dss::g_Pad.setInputWait(15);
}

THUMB void GameStartPart::terminate()
{
    SoundManager::stop(0);
    unloadWindowOverlay();
    unloadOverlay((int)&OVERLAY_1_ID);
}

THUMB void GameStartPart::onExecutePart()
{
    if (cardcheck_ == 0) {
        if (gTownMenu_MESSAGE.isOpen()) {
            return;
        }
        gTownMenu_MESSAGE.openMessageForMENU();
        if (gMaterielMenu_LOAD.menuMode_ == 3) {
            gTownMenu_MESSAGE.addMessage(*dq6::level::LoadMessage::getRecord(10));
        } else {
            gTownMenu_MESSAGE.addMessage(*dq6::level::LoadMessage::getRecord(6));
        }
        return;
    }
    if (active == 0) {
        return;
    }
    if (gMaterielMenu_LOAD.stat_ == menu::MenuBase::MENUBASE_STAT_OK) {
        gMaterielMenu_LOAD.close();
        cardcheck_ = 0;
        active = 0;
    }
    if (gMaterielMenu_LOAD.stat_ == menu::MenuBase::MENUBASE_STAT_CANCEL) {
        gMaterielMenu_LOAD.close();
        g_Global.startDebugTown();
        active = 0;
    }
}

THUMB void GameStartPart::onDrawPart()
{
}

THUMB void GameStartPart::onWindowPart()
{
}

THUMB void GameStartPart::onDebugPart()
{
}
