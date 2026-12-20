#include "main/part/CardCheckPart.hpp"
#include "main/dss/OverlaySlot.hpp"
#include "main/global/Global.hpp"
#include "main/part/GameEndPart.hpp"
#include "main/profile/SaveLoad.hpp"


CardCheckPart g_CardCheckPart;

THUMB void CardCheckPart::initialize()
{
    loadWindowOverlay(4, 0);
    switch (profile::SaveLoad::checkBackup()) {
    case 1:
        gGlobalSystem.setNextPart(MENU_PART);
        break;
    case -1:
        gGlobalSystem.setNextPart(MENU_PART);
        break;
    case -2:
        g_GameEndPart.startWithNextPart(5, MENU_PART);
        break;
    case -3:
        g_GameEndPart.startWithNextPart(6, MENU_PART);
        break;
    case -4:
        g_GameEndPart.start(1);
        break;
    case -5:
        g_GameEndPart.start(4);
        break;
    case -6:
        g_GameEndPart.start(3);
        break;
    case -7:
        g_GameEndPart.start(7);
        break;
    }
    g_Global.fadeOutBlack(1, true);
}

THUMB void CardCheckPart::terminate()
{
    unloadWindowOverlay();
}

THUMB void CardCheckPart::onExecutePart()
{
}

THUMB void CardCheckPart::onDrawPart()
{
}

THUMB void CardCheckPart::onWindowPart()
{
}

THUMB void CardCheckPart::onDebugPart()
{
}
