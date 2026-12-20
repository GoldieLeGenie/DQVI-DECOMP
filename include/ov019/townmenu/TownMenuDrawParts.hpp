#pragma once
#include <globaldefs.h>

// parts of the town menu windows (names, icons, values, arrows...)
void drawRootMenuButtonFrames(int x, int y, int flag);
void drawRootMenuCommands(int type, int sub);
void drawPartyMemberIcon(int chara, int x, int y);
void drawCharaItemNameList(int chara);
void drawBagItemNameList();
void drawActiveCharaNameBar(int chara, int a, int b, int c);
void drawTargetCharaNameBar(int chara);
void drawItemSlot(int itemID, int x, int y);
void drawBagItemSlot(int itemID, int index, int x, int y);
void drawItemEquippedMark(int index);
void drawPageIndicator(int x, int max, int page, int flag);
void drawPageIndicatorWide(int x, int max, int page);
void drawMenuDescription(int id, int a, int b);
void drawItemUsageInfo(int itemID);
void drawEquipCompareWindow(int chara, int itemID, int equipIndex, int fukuro, int flag, int mode);
void drawItemUseCommands(int commandFlag);
void drawPartyIconRow(int a, int b);
void drawCharaSummaryPanel(int chara, int index, int page);
void drawCasterMpBar(int chara, int a, int b);
void drawTownSpellList(int chara);
void drawSpellName(int x, int y, int text, int chara);
void drawRuraTownList(int page);
void drawCarriageOrderNumber(int a, int x, int y, int chara);
void drawMenuHeaderText(int a, int b, int text);
void drawCommandLabel(int x, int y, int text);
void drawCharaTacticsRow(int chara, int a, int y);
void drawTacticsOptions();
void drawShiftPartyIconList(char* allocation, char* list, int count);
void drawShiftPartyFrontSlots(char* allocation);
void drawOperationTitle(int type);
void drawEquipListCaption(int itemType);
void drawSettingScreenLabels();
void drawTownCommandCursor(int x, int y);
void drawItemTargetInfo(int chara, int itemID, int flag);
void drawChooseCharaPrompt(int flag);
void drawSpellOrTownSelectPrompt(int flag);
void drawTownShopGoods(int type);
int getCharaTextColorIndex(int chara);                                 // text color of a character
int getEquipCompareValues(int chara, int itemID, int* values);         // status change of an item
int getEquipSlotCompareValues(int chara, int equipIndex, int* values);     // status change of an equipment slot

// DQ VI ov011 parts (TownMenuDrawParts), named by address until their role is known
void drawRootMenuTitleButtons(int title, int sub);                       // menu title / command window
void drawItemListWindow(int a, int messageOpen, int b);
void drawItemHelpMessage(int itemID, int a, int b);
void drawItemTypeWindow(int itemID);
void drawItemCommandList();
void drawCharaSelectIcons(int a, int b);
void drawTargetCharaStatusPage(int page);
void drawItemTargetEquipInfo(int a);
void drawMagicMpCost(int mpMax, int mp);
void drawCharaSpellList(int chara);
void drawSpellSelectWindow();
void drawWarpTownList(int page);
void drawOperationCommands();
void drawSortItemOptions();
void drawCharaListIcons(char* list, int mode);
void drawTacticsList(char* list);
void drawTacticsChoices();
void drawOperationSubTitle(int type);
void drawActiveItemInfo();
void drawEquipScreenTitle();
void drawSettingLabels();
void drawShiftPartyLabel();
void drawEquipStatusChange(int itemType);
void drawEquipCandidateList(short* itemPosList, int itemCount, int page);
void drawStatusCharaIcons();
void drawMoneyAndPlayTime();
void drawPartyHpMpSummary();
void drawPartyAttackDefenceSummary();
void drawPageCounter(int x, int pageMax, int page, int a);
void drawPageCounterArrows(int x, int pageMax, int page);
void drawCharaSelectPrompt(int a);
void drawBottomPrompt(int a);
