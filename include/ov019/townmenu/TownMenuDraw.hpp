#pragma once
#include <globaldefs.h>

// window types / message ids picked by the town menu window functions
struct TownMenuIdPair {
    int first;
    int second;
};

// windows of the town menus
void drawRootMenuScreen(int messageOpen);                                       // town menu root windows
void drawItemCharaSelectScreen(int messageOpen);                                       // item character selection window
void drawItemSelectScreen(int messageOpen, int page);                             // item list window
void drawItemCommandScreen(int messageOpen);                    // DQ VI: item command window
void drawItemUseTargetScreen(int messageOpen, int itemID, int page);                 // item target selection window
void drawItemTargetCharaScreen(int messageOpen);                                       // give target selection window
void drawItemMoveScreen(int messageOpen, int page);                                    // DQ VI: Rura destination window
void drawItemTargetItemScreen(int messageOpen);                                       // exchanged item selection window
void drawMagicCasterSelectScreen(int messageOpen);                                       // spell caster selection window
void drawMagicSpellSelectScreen(int messageOpen);                                       // spell list window
void drawWarpTownSelectScreen(int messageOpen, int page);                             // return spell destination window
void drawMagicTargetSelectScreen(int messageOpen, int page);                             // spell target selection window
void drawStatusMainPage();                                                       // DQ VI: status window, first page
void drawStatusSecondPage();                                                     // DQ VI: status window, second page (only shown when the g_Story checks pass)
void drawStatusSpellPage(int town);                                              // DQ VI: spell list (1: town spells, 0: battle spells)
void drawStatusPartySummaryScreen(int chara, int type);                          // DQ VI: party summary pages
void drawStatusMoneyScreen();                                                    // DQ VI: money and play time
void drawOperationRootScreen(int messageOpen);                                       // misc menu windows
void drawSortItemScreen(char* selectPlayer, int messageOpen, int mode);  // DQ VI: item sorting window, also takes the player list
void drawTacticsScreen(char* playerList);                                      // tactics character selection window
void drawTacticsSelectScreen(char* playerList, int active);                          // tactics selection window
void drawShiftPartyScreen(char* allocation, char* list, int active, int count); // party order window
void drawEquipCharaSelectScreen(int messageOpen);                                       // equipment character selection window
void drawEquipScreen(short* itemPosList, int itemCount, int itemType);  // DQ VI: equipment item window
void drawTownCommandCursor(int x, int y);
void drawTownShopGoods(int type);
inline void drawTownShopScreen(int type)                                       // town map shop list page
{
    drawTownShopGoods(type);
}
void drawItemMenuHeader(int hpRight, int target);                            // DQ VI: 1/1 = HP window on the right, target character
void drawMagicMenuHeader(int chara);
void drawStatusMenuHeader(int chara);
void drawEquipMenuHeader(int chara);
void drawCharaSelectWindow(int a, int b);
void drawStatusPartyIcons(int page);
void drawCharaItemList(int chara, int flag);
void drawItemListPage(int chara, int page, int flag);
void drawPartyHpMpList(int page);
void drawPartyHpMpListBattle(int page);
void drawFieldSpellList(int chara);
void drawOperationCommandList();
void drawSortSackOptions();
void drawPartyOrderIcons(char* list, int mode);
void drawPartyTacticsList(char* list);
void drawEquipItemList(int chara, short* itemPosList, int itemCount, int page);
void drawEquipItemInfo(int chara, int activeItem, int itemType, int itemListActive);
void drawSettingScreen();                                                     // settings window
