#pragma ipa file
#include "ov019/townmenu/TownMenuDraw.hpp"
#include "ov019/townmenu/TownMenuDrawParts.hpp"
#include "ov019/townmenu/TownMenuPlayerControl.hpp"
#include "main/menu/MenuDataCommon.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/MenuStatusDraw.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/UseAction.hpp"

using menu::MenuDataCommon;
using menu::MenuStatusInfo;
using menu::TownMenuPlayerControl;

#pragma thumb on

void drawRootMenuScreen(int messageOpen)
{
    if (messageOpen == 0) {
        drawRootMenuTitleButtons(-1, -1);
    }
    drawPartyStatusWindows();
    drawMoneyWindow(-1, -1, 0);
}

void drawItemCharaSelectScreen(int messageOpen)
{
    int activeChara = TownMenuPlayerControl::getSingleton()->activeChara_;
    if (messageOpen == 0) {
        drawItemMenuHeader(1, 0);
        drawCharaSelectPrompt(1);
        drawCharaSelectIcons(1, 0);
    }
    drawPartyStatusWindows();
    if (messageOpen == 0) {
        drawCharaItemWindow(activeChara, TownMenuPlayerControl::getSingleton()->activeFukuro_);
    }
}

void drawItemSelectScreen(int messageOpen, int page)
{
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    int activeChara = playerControl->activeChara_;
    int activeItem = playerControl->getActiveItemIndexToAll();
    int itemID;
    if (playerControl->activeFukuro_ == 1) {
        itemID = MenuStatusInfo::getFukuroItemID(activeItem, 0);
    } else {
        itemID = MenuStatusInfo::getPlayerItemID(activeChara, activeItem);
    }
    if (messageOpen == 0) {
        drawItemMenuHeader(1, 0);
        drawItemListWindow(0, messageOpen, 0);
        drawItemHelpMessage(itemID, 0, 0);
        if (playerControl->activeFukuro_ == 1) {
            if (MenuStatusInfo::getFukuroItemCount() > 6) {
                drawPageCounter(0xb8, MenuStatusInfo::getFukuroMaxPage() - 1, page, 1);
            }
        } else if (MenuStatusInfo::getPlayerItemCount(activeChara) > 6) {
            drawPageCounter(0xd0, 1, page, 0);
        }
    }
    drawPartyStatusWindows();
    drawActiveItemInfo();
}

void drawItemCommandScreen(int messageOpen)
{
    if (messageOpen == 0) {
        int activeItem = TownMenuPlayerControl::getSingleton()->activeItem_;
        drawItemMenuHeader(1, 0);
        drawItemCommandList();
        drawItemListWindow(0, messageOpen, 1);
        drawTownCommandCursor((activeItem % 2) * 0x78 + 0x14, (activeItem / 2) * 0x20 + 0x18);
    }
    drawPartyStatusWindows();
    if (messageOpen == 0) {
        drawActiveItemInfo();
    }
}

void drawItemUseTargetScreen(int messageOpen, int itemID, int page)
{
    if (messageOpen == 0) {
        TownMenuPlayerControl::getSingleton();
        drawItemMenuHeader(1, 1);
        MenuStatusInfo::setMode(MenuStatusInfo::BATTLE_MODE);
        drawTargetCharaStatusPage(page);
        MenuStatusInfo::setMode(MenuStatusInfo::PLAYER_MODE);
    }
    drawPartyStatusWindows();
    if (messageOpen == 0) {
        drawItemTypeWindow(itemID);
    }
}

void drawItemTargetCharaScreen(int messageOpen)
{
    int targetChara = TownMenuPlayerControl::getSingleton()->targetChara_;
    if (messageOpen == 0) {
        int chara = targetChara;
        drawItemMenuHeader(0, 0);
        if (TownMenuPlayerControl::getSingleton()->targetFukuro_ == 1) {
            chara = -1;
        }
        drawCharaHpMp(chara, 0x88, 0xa0);
        drawItemTargetEquipInfo(0);
        drawCharaSelectIcons(1, 0);
    }
    drawCharaItemWindow(targetChara, TownMenuPlayerControl::getSingleton()->targetFukuro_);
    drawPartyStatusWindows();
}

void drawItemTargetItemScreen(int messageOpen)
{
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    int targetChara = playerControl->targetChara_;
    if (messageOpen == 0) {
        int chara = targetChara;
        drawItemMenuHeader(0, 0);
        if (TownMenuPlayerControl::getSingleton()->targetFukuro_ == 1) {
            chara = -1;
        }
        drawCharaHpMp(chara, 0x88, 0xa0);
        drawItemListWindow(1, messageOpen, 0);
        drawItemHelpMessage(0, 0, 1);
        if (MenuStatusInfo::getPlayerItemCount(targetChara) + 1 > 6) {
            drawPageCounter(0xd0, 1, playerControl->targetItemPage_, 0);
        }
    }
    drawItemTargetEquipInfo(1);
    drawCharaItemWindow(targetChara, 0);
}

void drawItemMoveScreen(int messageOpen, int page)
{
    if (messageOpen == 0) {
        drawItemMenuHeader(1, 0);
        drawWarpTownList(page);
        drawBottomPrompt(1);
    }
    drawPartyStatusWindows();
}

void drawMagicCasterSelectScreen(int messageOpen)
{
    if (messageOpen == 0) {
        int activeChara = TownMenuPlayerControl::getSingleton()->activeChara_;
        int mp = MenuDataCommon::getStatus(activeChara, MenuDataCommon::NOWMP, 0);
        int mpMax = MenuDataCommon::getStatus(activeChara, MenuDataCommon::MAXMP, 0);
        drawMagicMenuHeader(activeChara);
        drawCharaSelectIcons(0, 0);
        drawMagicMpCost(mpMax, mp);
        drawCharaSelectPrompt(0);
        drawCharaSpellList(activeChara);
    }
    drawPartyStatusWindows();
}

void drawMagicSpellSelectScreen(int messageOpen)
{
    if (messageOpen == 0) {
        drawMagicMenuHeader(TownMenuPlayerControl::getSingleton()->activeChara_);
        drawSpellSelectWindow();
        drawBottomPrompt(0);
    }
    drawPartyStatusWindows();
}

void drawWarpTownSelectScreen(int messageOpen, int page)
{
    if (messageOpen == 0) {
        int activeChara = TownMenuPlayerControl::getSingleton()->activeChara_;
        int mp = MenuDataCommon::getStatus(activeChara, MenuDataCommon::NOWMP, 0);
        int useMp = status::UseAction::getUseMp(0xb3);
        useMp = MenuStatusInfo::getHaveStatusInfo(activeChara).getJobUseMp(useMp);
        drawRootMenuTitleButtons(1, -1);
        drawMagicMpCost(mp, useMp);
        drawCharaHpMp(activeChara, 0, 0xa0);
        drawWarpTownList(page);
        drawBottomPrompt(1);
    }
    drawPartyStatusWindows();
}

void drawMagicTargetSelectScreen(int messageOpen, int page)
{
    if (messageOpen == 0) {
        TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
        int activeChara = playerControl->activeChara_;
        int magicID = MenuStatusInfo::getPlayerActionID(activeChara, playerControl->activeMagic_, MenuStatusInfo::USE_TOWN);
        int mp = MenuDataCommon::getStatus(activeChara, MenuDataCommon::NOWMP, 0);
        int useMp = status::UseAction::getUseMp(magicID);
        useMp = MenuStatusInfo::getHaveStatusInfo(activeChara).getJobUseMp(useMp);
        drawMagicMenuHeader(activeChara);
        drawMagicMpCost(mp, useMp);
        drawTargetCharaStatusPage(page);
    }
    drawPartyStatusWindows();
}

void drawStatusMainPage()
{
    int activeChara = TownMenuPlayerControl::getSingleton()->activeChara_;
    drawStatusMenuHeader(activeChara);
    drawCharaDetailWindow(activeChara, 1);
    drawCharaAbilityWindow(activeChara);
    drawCharaEquipWindow(activeChara, 0);
}

void drawStatusSecondPage()
{
    int activeChara = TownMenuPlayerControl::getSingleton()->activeChara_;
    int page = TownMenuPlayerControl::getSingleton()->activeItemPage_;
    drawStatusMenuHeader(activeChara);
    drawCharaSpellPageWindow(activeChara, page, 0);
    drawCharaJobWindow(activeChara);
}

void drawStatusSpellPage(int town)
{
    int activeChara = TownMenuPlayerControl::getSingleton()->activeChara_;
    int page = TownMenuPlayerControl::getSingleton()->activeItemPage_;
    int type = 2;
    if (town == 1) {
        type = 1;
    }
    drawStatusMenuHeader(activeChara);
    drawCharaSpellPageWindow(activeChara, page, type);
    drawCharaSpellWindow(activeChara, page, town);
}

void drawStatusPartySummaryScreen(int chara, int type)
{
    drawStatusMenuHeader(chara);
    if (type == 1) {
        drawPartyHpMpSummary();
    } else {
        drawPartyAttackDefenceSummary();
    }
}

void drawStatusMoneyScreen()
{
    drawStatusMenuHeader(-2);
    drawMoneyAndPlayTime();
}

void drawOperationRootScreen(int messageOpen)
{
    if (messageOpen == 0) {
        drawRootMenuTitleButtons(5, -1);
        drawOperationCommands();
    }
    drawPartyStatusWindows();
}

void drawSortItemScreen(char* selectPlayer, int messageOpen, int mode)
{
    int activeChara = TownMenuPlayerControl::getSingleton()->activeChara_;
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    if (messageOpen == 0) {
        drawRootMenuTitleButtons(5, 0);
        if (mode == 1) {
            drawOperationSubTitle(2);
            int chara = activeChara;
            if (activeChara == count) {
                chara = -2;
            }
            drawCharaHpMp(chara, 0x98, 0xa0);
            drawCharaListIcons(selectPlayer, 2);
        } else {
            drawOperationSubTitle(3);
            drawSortItemOptions();
        }
    }
    drawPartyStatusWindows();
    if (activeChara != count && mode == 1) {
        drawCharaItemWindow(activeChara, TownMenuPlayerControl::getSingleton()->activeFukuro_);
    }
}

void drawTacticsScreen(char* playerList)
{
    int activeChara = TownMenuPlayerControl::getSingleton()->activeChara_;
    drawRootMenuTitleButtons(5, 0);
    drawOperationSubTitle(1);
    drawCharaHpMp(activeChara, 0x98, 0xa0);
    drawCharaListIcons(playerList, 0);
    drawTacticsList(playerList);
}

void drawTacticsSelectScreen(char* playerList, int active)
{
    int x = (active % 5) * 0x28 + 0x14;
    int y = (active / 5) * 0x28 + 0x64;
    int count = MenuStatusInfo::getPartyCount(MenuStatusInfo::COUNT_ALL);
    if (MenuStatusInfo::getPlayerSortIndex(1) != -1) {
        count--;
    }
    if (count < 5) {
        y = 0x8c;
    }
    drawTacticsChoices();
    drawMenuFrame(0x10, 0, 0xd0, 0x48, -1, -1);
    drawTownCommandCursor(x, y);
    drawTacticsScreen(playerList);
}

void drawShiftPartyScreen(char* allocation, char* list, int active, int count)
{
    int page = TownMenuPlayerControl::getSingleton()->activeMagicPage_;
    drawShiftPartyIconList(allocation, list, count);
    drawMenuFrame(0, 0x68, 0xe0, 0x58, -1, -1);
    drawPartyListWindow(allocation, list[active], page);
    if (list[active] != -1) {
        drawCharaStatusWindow(list[active], 0, 0);
        drawCharaSpellWindow(list[active], page, 0);
    } else {
        drawShiftPartyLabel();
    }
}

void drawSettingScreen()
{
    drawSettingLabels();
    drawRootMenuTitleButtons(5, -1);
    drawPartyStatusWindows();
    drawMoneyWindow(-1, -1, 0);
}

void drawEquipCharaSelectScreen(int messageOpen)
{
    int activeChara = TownMenuPlayerControl::getSingleton()->activeChara_;
    if (messageOpen == 0) {
        drawEquipMenuHeader(activeChara);
        drawCharaSelectIcons(0, 1);
    }
    drawCharaEquipWindow(activeChara, 1);
}

void drawEquipScreen(short* itemPosList, int itemCount, int itemType)
{
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    int activeChara = playerControl->activeChara_;
    int page = playerControl->activeItemPage_;
    drawEquipMenuHeader(activeChara);
    drawEquipCandidateList(itemPosList, itemCount, page);
    if (itemCount > 6) {
        drawPageCounterArrows(0x50, (itemCount - 1) / 6, page);
    }
    drawEquipScreenTitle();
    drawMenuFrame(0, 0, 0x100, 0xa0, -1, -1);
    drawEquipStatusChange(itemType);
    drawCharaEquipWindow(activeChara, 1);
}

void drawItemMenuHeader(int hpRight, int target)
{
    TownMenuPlayerControl* playerControl = TownMenuPlayerControl::getSingleton();
    int chara = playerControl->activeChara_;
    int x = 0;
    drawRootMenuTitleButtons(2, -1);
    if (target == 1) {
        chara = playerControl->targetChara_;
        if (playerControl->targetFukuro_ == 1) {
            chara = -1;
        }
    } else if (playerControl->activeFukuro_ == 1) {
        chara = -1;
    }
    if (hpRight == 1) {
        x = 0x88;
    }
    drawCharaHpMp(chara, x, 0xa0);
}

void drawMagicMenuHeader(int chara)
{
    drawRootMenuTitleButtons(1, -1);
    drawCharaHpMp(chara, 0, 0xa0);
}

void drawStatusMenuHeader(int chara)
{
    drawRootMenuTitleButtons(4, -1);
    drawCharaHpMp(chara, 0x88, 0xa0);
    drawStatusCharaIcons();
}

void drawEquipMenuHeader(int chara)
{
    drawRootMenuTitleButtons(5, 0);
    drawOperationSubTitle(0);
    drawCharaHpMp(chara, 0x98, 0xa0);
}
