#pragma ipa file
#include "ov019/materielmenu/MaterielMenuWindowDraw.hpp"
#include "ov019/materielmenu/MaterielMenuDrawParts.hpp"
#include "ov019/materielmenu/MaterielMenuPlayerControl.hpp"
#include "ov013/materielmenu/shop/MaterielMenu_SHOP_MANAGER.hpp"
#include "main/menu/MenuStatusInfo.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuPartsDraw.hpp"
#include "main/menu/MenuStatusDraw.hpp"
#include "main/status/UseItem.hpp"
#include "main/status/SlimeCurlingData.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/leveldata/CurlingCourceMenu.hpp"

// DQ VI: the screens of the materiel menus (most windows are main's status windows now)

using menu::MaterielMenuPlayerControl;
using menu::MenuStatusInfo;

#define PARTS_END {0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00}

inline dq6::level::CurlingCourceMenu* dq6::level::CurlingCourceMenu::getRecord(int index)
{
    return (CurlingCourceMenu*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

static MenuParts s_curlingRecordParts[] = {
    {0x0d, 0x08, (short)0xf100, 0, 0x18, 0x08, 0x6c, 0x0a},
    {0x0f, 0x0a, (short)0xf100, 1, 0x9c, 0x08, 0x30, 0x0a},
    {0x0d, 0x08, (short)0xf100, 2, 0xd8, 0x08, 0x18, 0x0a},
    PARTS_END,
};

// >= 0x40 bytes: 4-byte aligned in the ROM
static union {
    MenuParts parts[5];
    int align;
} s_curlingStageParts = {{
    {0x0d, 0x09, (short)0xf100, 0, 0xa8, 0x08, 0x50, 0x0a},
    {0x0d, 0x08, (short)0xf100, 3, 0xaa, 0x08, 0x50, 0x0a},
    {0x0d, 0x08, (short)0xf100, 1, 0xa8, 0x20, 0x50, 0x0a},
    {0x0d, 0x08, (short)0xf100, 2, 0xa8, 0x2c, 0x50, 0x0a},
    PARTS_END,
}};

static union {
    MenuParts parts[6];
    int align;
} s_curlingRootParts = {{
    {0x0d, 0x08, (short)0xf100, 0, 0x10, 0x08, 0x90, 0x0a},
    {0x0d, 0x08, (short)0xf100, 1, 0x10, 0x17, 0x90, 0x0a},
    {0x0d, 0x08, (short)0xf100, 2, 0x10, 0x26, 0x90, 0x0a},
    {0x0d, 0x08, (short)0xf100, 3, 0x10, 0x35, 0x90, 0x0a},
    {0x01, 0x00, (short)0xf000, 0, 0x00, 0x00, 0xb0, 0x48},
    PARTS_END,
}};

THUMB void drawShopRootScreen()
{
    drawShopRootCommands(0, 0);
    drawMoneyAndPartyWindows();
}

THUMB void drawShopBuyScreen(int type)
{
    drawShopBuyList(type);
    drawShopItemKind();
    drawMoneyWindow(0x88, 0xa0, type);
    MaterielMenuPlayerControl* control = MaterielMenuPlayerControl::getSingleton();
    int itemID = MaterielMenu_SHOP_MANAGER::getSingleton()->getItem(control->activeItem_);
    drawShopSackCount(itemID);
    if (status::UseItem::getEquipItemType(itemID) <= 4) {
        drawShopEquipCompare();
    }
    else {
        drawShopHeldCounts();
    }
}

THUMB void drawShopWhoseScreen(int type)
{
    int chara = MaterielMenuPlayerControl::getSingleton()->activeChara_;
    int fukuro = MaterielMenuPlayerControl::getSingleton()->activeFukuro_;
    drawShopGiveCompare();
    drawPartyIcons(0, 1);
    drawCharaHpMp(chara, 0x48, 0xa0);
    drawMoneyWindow(0x88, 0xa0, type);
    drawCharaItemWindow(chara, fukuro);
}

THUMB void drawChurchScreen(int index, int flag)
{
    if (index == -1 && gTownMenu_MESSAGE.isMessageWAITPROG() == true && flag == 0) {
        drawChurchCommands();
    }
    drawMoneyAndPartyWindows();
}

THUMB void drawChurchMiracleScreen()
{
    int chara = MaterielMenuPlayerControl::getSingleton()->activeChara_;
    drawPartyIcons(0x28, 0);
    drawCharaHpMp(chara, 0, 0);
    drawCharaStatusWindow(chara, 0, 1);
    drawMoneyWindow(-1, -1, 0);
}

THUMB void drawChangeGiftScreen()
{
    drawPartyStatusWindows();
}

THUMB void drawBankRootScreen()
{
    drawShopRootCommands(1, 0);
    drawMoneyAndPartyWindows();
}

THUMB void drawBankAmountScreen(int mode, int flag, int value)
{
    if (mode == 0) {
        int y = 0x28;
        if (flag != 0) {
            y = 0x10;
        }
        drawCommandCursor(0xa4, y);
        drawShopRootCommands(1, 1);
        drawBankDigits(value, 1);
    }
    drawMoneyAndPartyWindows();
}

THUMB void drawCoinSaleroomScreen(int value, int flag)
{
    if (flag != 0) {
        drawBankDigits(value, 0);
    }
    drawMoneyAndPartyWindows();
}

THUMB void drawPokerBetCoinScreen(int coin, int bet, int type)
{
    drawPokerCoinWindow(coin, bet, 0, type);
    drawPokerPayTable();
}

THUMB void drawPokerChangeCardScreen(int mode, int coin, int bet, int win)
{
    if (mode == 1) {
        drawPokerHoldLabels();
    }
    drawPokerCoinWindow(coin, bet, win, 0);
    drawPokerPayTable();
}

THUMB void drawPokerHighLowScreen(int mode, int coin, int bet, int flag)
{
    if (mode == 1) {
        drawHighLowCommands(flag);
    }
    drawPokerCoinWindow(coin, bet, flag, 0);
    drawPokerPayTable();
}

THUMB void drawMemberStatusFrame(int page, int maxPage)
{
    drawMemberCommandHeader(2);
    drawMemberIconList(page, maxPage, 0);
}

THUMB void drawMemberStatusPage()
{
    int chara = MaterielMenuPlayerControl::getSingleton()->activeChara_;
    drawCharaDetailWindow(chara, 1);
    drawCharaAbilityWindow(chara);
    drawCharaEquipWindow(chara, 0);
}

THUMB void drawMemberJobPage()
{
    int chara = MaterielMenuPlayerControl::getSingleton()->activeChara_;
    drawCharaSpellPageWindow(chara, MaterielMenuPlayerControl::getSingleton()->activeItemPage_, 0);
    drawCharaJobWindow(chara);
}

THUMB void drawMemberSpellPage(int spell)
{
    int chara = MaterielMenuPlayerControl::getSingleton()->activeChara_;
    int page = MaterielMenuPlayerControl::getSingleton()->activeItemPage_;
    int type = 2;
    if (spell == 1) {
        type = 1;
    }
    drawCharaSpellPageWindow(chara, page, type);
    drawCharaSpellWindow(chara, page, spell);
}

THUMB void drawMemberChangeScreen(int page, int maxPage, int type, int monster)
{
    int chara = MaterielMenuPlayerControl::getSingleton()->activeChara_;
    drawMemberCommandHeader(type);
    drawMemberIconList(page, maxPage, monster);
    drawCharaDetailWindow(chara, 1);
    drawCharaAbilityWindow(chara);
    drawCharaEquipWindow(chara, 0);
}

THUMB void drawDreamMakeScreen(int kind, int page, int open)
{
    if (open == 0) {
        drawDreamElementList(kind, page);
    }
    drawPlayerDreamElements(kind);
}

THUMB void drawDreamMessageScreen(int confirm)
{
    if (confirm == 1) {
        drawPlayerDreamMessage();
    }
    drawPlayerDreamSpeaking();
}

THUMB void drawDreamPlaceScreen(int page)
{
    drawDreamElementList(6, page);
    drawPlayerDreamDetail();
}

THUMB void drawChangeNameSelectScreen(int edit)
{
    int chara = MaterielMenuPlayerControl::getSingleton()->activeChara_;
    if (edit == 1) {
        drawCharaIconFrame(chara, 0x48);
        return;
    }
    drawPartyIconGrid();
    drawCharaHpMp(chara, 0xc0, 0xa0);
    drawChangeNamePrompt();
    drawCharaCareerWindow(chara);
}

THUMB void drawJobHelpScreen()
{
    drawJobHelpList();
    drawJobHelpTraits();
    drawJobHelpSpells();
}

THUMB void drawShopWhoSellScreen()
{
    drawPartyIcons(0, 1);
    drawCharaHpMp(MaterielMenuPlayerControl::getSingleton()->activeChara_, 0x48, 0xa0);
    drawMoneyWindow(0x88, 0xa0, 0);
    drawSellPriceList(1);
}

THUMB void drawBlackSmithItemScreen()
{
    drawCharaHpMp(MaterielMenuPlayerControl::getSingleton()->activeChara_, 0x48, 0xa0);
    drawMoneyWindow(0x88, 0xa0, 0);
    drawItemPage();
    drawItemPageNumber();
    drawBlacksmithPrice();
    drawBlacksmithItemDetail();
}

THUMB void drawDamaRootScreen()
{
    drawCommandListWindow(4);
    drawPartyStatusWindows();
}

THUMB void drawDamaSelectCharaScreen()
{
    int chara = MaterielMenuPlayerControl::getSingleton()->activeChara_;
    drawCharaHpMp(chara, 0xc0, 0xa0);
    drawDamaPrompt(0);
    drawPartyIconPage();
    drawCharaDetailWindow(chara, 1);
    drawCharaAbilityWindow(chara);
    drawCharaEquipWindow(chara, 0);
}

THUMB void drawJobChangeScreen(int* jobs, int count)
{
    MaterielMenuPlayerControl* control = MaterielMenuPlayerControl::getSingleton();
    int index = control->activeItem_ + control->activeItemPage_ * 9;
    drawCharaHpMp(MaterielMenuPlayerControl::getSingleton()->activeChara_, 0xc0, 0xa0);
    drawJobChangeList(jobs, count);
    drawDamaPrompt(1);
    drawJobChangeStatusCompare(jobs[index]);
}

THUMB void drawArenaParty()
{
    int chara = MaterielMenuPlayerControl::getSingleton()->activeChara_;
    drawCharaHpMp(chara, 0xc0, 0xa0);
    drawArenaPartyPrompt();
    drawPartyIconPage();
    drawCharaDetailWindow(chara, 1);
    drawCharaAbilityWindow(chara);
    drawCharaEquipWindow(chara, 0);
}

THUMB void drawArenaExplainScreen()
{
    drawArenaRankLabels();
    drawArenaExplainTexts();
    drawMenuFrame(0, 0, 0x100, 0x78, -1, -1);
}

THUMB void drawArenaChampionScreen()
{
    drawArenaRankLabels();
    drawArenaWinMarks();
    drawMenuFrame(0, 0, 0xb8, 0x78, -1, -1);
}

THUMB void drawArenaRankScreen()
{
    drawArenaRankLabels();
    drawArenaWinMarks();
    drawArenaPrizeList();
    drawMenuFrame(0, 0, 0x100, 0x78, -1, -1);
    drawArenaStatusScreen();
}

THUMB void drawArenaStatusScreen()
{
    drawCharaStatusWindow(MaterielMenuPlayerControl::getSingleton()->activeChara_, 0, 1);
    drawMoneyWindow(-1, -1, 0);
}

THUMB void drawCurlingRootMenu()
{
    int param[] = {0xf5582, 0xf5583, 0xf5584, 0xf5585};
    drawMenuPartsPlain(s_curlingRootParts.parts, param);
}

THUMB void drawCurlingRecordList(int stageCount)
{
    int param[] = {0, 0, 0xf5599};
    for (int i = 0; i < stageCount; i++) {
        if (status::g_SlimeCurlingData.isPlayFlag(i)) {
            param[0] = 0xf558d + i;
        }
        else {
            param[0] = 0xf5598;
        }
        param[1] = status::g_SlimeCurlingData.getMaxScore(i);
        drawMenuPartsIndexAt(s_curlingRecordParts, param, 0, i * 0xf, 0);
    }
    drawMenuFrame(0, 0, 0x100, stageCount * 0x10 + 8, -1, -1);
}

THUMB void drawCurlingStageList(int active, int stageCount)
{
    drawCurlingStageNames(stageCount);
    int param[4] = {0, 0, 0, 0};
    param[0] = 0xf559a;
    param[3] = (int)"\xff\xfe\xac\x24";
    if (status::g_SlimeCurlingData.isPlayFlag(active)) {
        dq6::level::CurlingCourceMenu* cource = dq6::level::CurlingCourceMenu::getRecord(active + 1);
        param[1] = cource->nameId + 0xf51e0;
        param[2] = 0xf559c;
    }
    else {
        param[1] = (int)"";
        param[2] = param[1];
    }
    drawMenuPartsIndexAt(s_curlingStageParts.parts, param, 0, 0, 0);
    drawMenuFrame(0xa0, 0, 0x60, 0x40, 0x18, -1);
    drawCurlingStageInfo(active, stageCount);
}

THUMB void drawRuidaMemberScreen(int index)
{
    drawRuidaMemberHeader();
    drawRuidaMemberIcons(index);
    int chara = MaterielMenuPlayerControl::getSingleton()->activeChara_;
    if (chara == 0) {
        drawRuidaHeroStatus();
        drawRuidaHeroAbility();
        drawRuidaHeroEquip();
        return;
    }
    chara = MenuStatusInfo::getPlayerSortIndex(status::g_MenuStatusWork.bytes_[chara]);
    drawCharaDetailWindow(chara, 1);
    drawCharaAbilityWindow(chara);
    drawCharaEquipWindow(chara, 0);
}

THUMB void drawMoneyAndPartyWindows()
{
    drawMoneyWindow(-1, -1, 0);
    drawPartyStatusWindows();
}
