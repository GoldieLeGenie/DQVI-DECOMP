#pragma ipa file
#include "main/menu/MenuAPI.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/DisplayManager.hpp"
#include "main/dss/TextConvert.hpp"
#include "main/menu/CommonMenu_APITEST.hpp"
#include "main/menu/CommonMenu_YESNO.hpp"
#include "main/menu/MenuManager.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/dss/Utf8Iterator.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerData.hpp"
#include "main/status/StoryStatus.hpp"
#include "main/status/OptionStatus.hpp"
#include "main/text/TextAPI.hpp"
#include "ov000/btl/BattleMonsterMask.hpp"
#include "ov018/menu/BattleMenu.hpp"
#include "ov013/materielmenu/MaterielMenu_PokerEnter.hpp"
#include "ov019/townmenu/TownMenu_ROOT.hpp"

static int s_battleMessageWaitFast = 0x20;                       // message wait by battle speed
static int s_battleMessageWait[] = {0x16, 0x11, 0x1b, 0x11};

static char* s_menuName[] = {
    0,
    "gCommonMenuAPITest",
    "gTownMenu_ROOT",
    "gCommonMenuMessage",
    "gCmmonMenu_YESNO",
    "gTownMenu_TOWN",
    "gMaterielMenu_POKER",
};

static int s_menuIndex;
static menu::MenuBase* s_rootmenu;

#pragma thumb on

void MenuAPI::openMenuByIndex()
{
    char* name = 0;
    if (s_menuIndex != 0) {
        name = s_menuName[s_menuIndex];
    }
    if (name != 0) {
        menu::MenuBase* menu = 0;
        if (dss::strcmp(name, "gCommonMenuAPITest") == 0) {
            menu = &gCommonMenuAPITest;
        }
        if (dss::strcmp(name, "gTownMenuRoot") == 0) {
            menu = &gTownMenu_ROOT;
        }
        if (dss::strcmp(name, "gCommonMenuMessage") == 0) {
            menu = &gTownMenu_MESSAGE;
        }
        if (dss::strcmp(name, "gCommonMenuYesNo") == 0) {
            menu = &gCommonMenuYesNo;
        }
        if (dss::strcmp(name, "gMaterielMenuPokerRoot") == 0) {
            menu = &gMaterielMenu_PokerEnter;
        }
        if (menu != 0) {
            clearMenuAll();
            openMenu(menu);
        }
    }
}

void MenuAPI::changeMenuModeNormal()
{
    clearMenuAll();
    MenuManager::requestMenuMode(MENUDISPLAY_NORMAL);
}

void MenuAPI::changeMenuModeExtra()
{
    clearMenuAll();
    MenuManager::requestMenuMode(MENUDISPLAY_EXTRA);
}

int MenuAPI::isMenuModeNormal()
{
    return MenuManager::isMenuMode(MENUDISPLAY_NORMAL);
}

int MenuAPI::isMenuModeExtra()
{
    return MenuManager::isMenuMode(MENUDISPLAY_EXTRA);
}

void MenuAPI::openMenu(menu::MenuBase* menu)
{
    clearMenuAll();
    s_rootmenu = menu;
    menu->open();
}

int MenuAPI::isFinishMenu()
{
    if (s_rootmenu == 0) {
        return true;
    }
    if (s_rootmenu->stat_ == menu::MenuBase::MENUBASE_STAT_CANCEL) {
        return true;
    }
    if (s_rootmenu->stat_ == menu::MenuBase::MENUBASE_STAT_OK) {
        return true;
    }
    return false;
}

void MenuAPI::clearMenuAll()
{
    MenuManager::clearMenuAll();
    s_rootmenu = 0;
}

void MenuAPI::openTownMenu()
{
    if (s_menuIndex != 0) {
        openMenuByIndex();
    } else {
        openMenu(&gTownMenu_ROOT);
    }
}

int MenuAPI::isTownMenuRoot()
{
    if (s_rootmenu == &gTownMenu_ROOT) {
        return true;
    }
    return false;
}

void MenuAPI::openBattleMenu()
{
    btl::BattleMonsterMask::getSingleton()->setup();
    BattleMenuJudge::getSingleton()->baseSetup();
    openMenu(&gBattleMenu_ROOT);
}

void MenuAPI::setBattleBackDrop(unsigned short backDrop)
{
    setBackdropColor(backDrop);
}

void MenuAPI::openBattleStatusBar()
{
    gBattleMenu_STATUSBAR.open();
    gBattleMenu_STATUSBAR.BattleMenu_STATUSBAR::menuSetup();
}

void MenuAPI::closeBattleStatusBar()
{
    gBattleMenu_STATUSBAR.close();
}

void MenuAPI::openMessage(int message, int count)
{
    openMenu(&gTownMenu_MESSAGE);
    gTownMenu_MESSAGE.openMessageForTALK();
    gTownMenu_MESSAGE.addMessageCount(message, count);
}

void MenuAPI::openCommonMessage()
{
    openMenu(&gTownMenu_MESSAGE);
    gTownMenu_MESSAGE.openMessageForTALK();
}

void MenuAPI::addCommonMessage(int message)
{
    gTownMenu_MESSAGE.addMessage(message);
}

void MenuAPI::waitCommonMessage()
{
    gTownMenu_MESSAGE.addMessageWAITKEY();
}

void MenuAPI::clearCommonMessage()
{
    gTownMenu_MESSAGE.clearMessageWAITPROG();
}

bool MenuAPI::isWaitMessage()
{
    return gTownMenu_MESSAGE.isMessageWAITPROG();
}

int MenuAPI::isMessageWaitTrigger()
{
    return s_draw->isWaitTrigger();
}

void MenuAPI::clearMessageWaitTriggerSE()
{
    s_draw->clearWaitTriggerSE();
}

void MenuAPI::clearMessageWaitTriggerNOSE()
{
    s_draw->clearWaitTriggerNoSE();
}

void MenuAPI::openEncountMessage()
{
    openMenu(&gTownMenu_MESSAGE);
    gTownMenu_MESSAGE.openMessageForENCOUNT();
    int wait = s_battleMessageWait[2];
    switch (g_Option.getBattleSpeed()) {
    case 0:
        wait = s_battleMessageWait[3];
        break;
    case 1:
        wait = s_battleMessageWait[0];
        break;
    case 2:
        wait = s_battleMessageWait[2];
        break;
    case 3:
        wait = s_battleMessageWaitFast;
        break;
    case 4:
        wait = s_battleMessageWait[1];
        break;
    }
    s_draw->waitRequest_ = wait;
    gBattleMenuSub_HISTORY.history_ = 1;
}

void MenuAPI::openBattleMessage()
{
    int statusBar = gBattleMenu_STATUSBAR.isOpen();
    openMenu(&gTownMenu_MESSAGE);
    gTownMenu_MESSAGE.openMessageForBATTLE();
    int history = gBattleMenuSub_HISTORY.history_;
    gBattleMenuSub_HISTORY.open();
    gBattleMenuSub_HISTORY.history_ = history;
    if (statusBar) {
        gBattleMenu_STATUSBAR.open();
    }
}

void MenuAPI::openVictoryMessage()
{
    int statusBar = gBattleMenu_STATUSBAR.isOpen();
    openMenu(&gTownMenu_MESSAGE);
    gTownMenu_MESSAGE.openMessageForBATTLESHOP();
    int history = gBattleMenuSub_HISTORY.history_;
    gBattleMenuSub_HISTORY.open();
    gBattleMenuSub_HISTORY.history_ = history;
    if (statusBar) {
        gBattleMenu_STATUSBAR.open();
    }
}

void MenuAPI::addMessage(int message)
{
    gTownMenu_MESSAGE.addMessage(message);
}

void MenuAPI::addMessageSerial(int message)
{
    gTownMenu_MESSAGE.addMessageSerial(message);
}

void MenuAPI::catMessage(int message)
{
    gTownMenu_MESSAGE.addMessageNOWAIT(message);
}

void MenuAPI::shakeMessage()
{
    MessageWindow* window = s_draw;
    window->shake_ = 1;
    window->shakeCount_ = 0;
    window->shakeRepeat_ = 1;
}

void MenuAPI::setMessageCursor(bool flag)
{
    gTownMenu_MESSAGE.setMessageIntervalCursor(flag);
    gTownMenu_MESSAGE.setMessageLastCursor(flag);
}

void MenuAPI::setMessageLastCursor(bool flag)
{
    gTownMenu_MESSAGE.setMessageLastCursor(flag);
}

void MenuAPI::openMessageWindowMenu()
{
    gTownMenu_MESSAGE.openMessageForMENU();
}

void MenuAPI::openMessageWindowTalk()
{
    gTownMenu_MESSAGE.openMessageForTALK();
}

int MenuAPI::isFinishMessageWindow()
{
    if (gTownMenu_MESSAGE.stat_ == menu::MenuBase::MENUBASE_STAT_CANCEL) {
        return true;
    }
    if (gTownMenu_MESSAGE.stat_ == menu::MenuBase::MENUBASE_STAT_OK) {
        return true;
    }
    return false;
}

int MenuAPI::isFinishMessage()
{
    return s_draw->isFinish();
}

int MenuAPI::isEndMessage()
{
    return s_draw->isEnd();
}

void MenuAPI::suspendMessageKeyInput(int flag)
{
    gTownMenu_MESSAGE.suspendInput_ = flag;
}

bool MenuAPI::judgeReserveWord(char* name)
{
    if (judgePartyName(name, 2)) {
        return true;
    }
    if (judgePartyName(name, 3)) {
        return true;
    }
    if (judgePartyName(name, 4)) {
        return true;
    }
    if (judgePartyName(name, 5)) {
        return true;
    }
    if (judgePartyName(name, 6)) {
        return true;
    }
    if (judgePartyName(name, 7)) {
        return true;
    }
    if (judgePartyName(name, 8)) {
        return true;
    }
    if (judgePartyName(name, 9)) {
        return true;
    }
    if (judgePartyName(name, 0x17)) {
        return true;
    }
    if (judgePartyName(name, 0x18)) {
        return true;
    }
    if (judgePartyName(name, 0x19)) {
        return true;
    }
    if (judgePartyName(name, 0x1a)) {
        return true;
    }
    if (judgePartyName(name, 0x1b)) {
        return true;
    }
    if (judgePartyName(name, 0x1c)) {
        return true;
    }
    if (judgePartyName(name, 0x1d)) {
        return true;
    }
    if (judgePartyName(name, 0x1f)) {
        return true;
    }
    return false;
}

int MenuAPI::judgePartyName(char* name, int index)
{
    char text[0x200];
    char upperText[0x200];
    char upperName[0x200];
    for (int i = 0; i < 0x200; i++) {
        text[i] = 0;
    }
    if (index == 1) {
        dss::strcpy_s(text, 0x200, status::g_Story.heroName_);
    } else {
        TextAPI::extractText(text, 0x200, 0x50000000, index + 0x1f4);
    }
    translateText(g_letterCaseTable[1], g_letterCaseTable[0], upperText, 0x200, name);
    translateText(g_letterCaseTable[1], g_letterCaseTable[0], upperName, 0x200, text);
    if (dss::strcmp(upperText, upperName) == 0) {
        return true;
    }
    return false;
}

bool MenuAPI::judgeRepeatWord(unsigned char* name)
{
    if (TextAPI::m_lang != 0) {
        return false;
    }
    int count = 0;
    Utf8Iterator it;
    it.setText((const char*)name);
    unsigned short first = it.getChar();
    if (first != 0) {
        unsigned short c;
        do {
            c = it.getChar();
            it.nextChar();
            if (c != first) {
                break;
            }
            count++;
            if (count >= 4) {
                return true;
            }
        } while (c != 0);
    }
    return false;
}

bool MenuAPI::judgeOverlapWord(unsigned char* name)
{
    status::g_Party.setBattleModeAndCarriage();
    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (dss::strcmp(status::PlayerDataAll::playerData_[status::g_Party.getPlayerStatus(i).haveStatusInfo_.haveStatus_.playerIndex_].name_, (const char*)name) == 0) {
            return true;
        }
    }
    for (int i = 0; i < 0x1e; i++) {
        if (status::PlayerDataAll::isRuidaFlag(i) == true && dss::strcmp(status::PlayerDataAll::playerData_[i].name_, (const char*)name) == 0) {
            return true;
        }
    }
    if (dss::strcmp(status::g_Party.haveItemSack_.name_, (const char*)name) == 0) {
        return true;
    }
    return false;
}
