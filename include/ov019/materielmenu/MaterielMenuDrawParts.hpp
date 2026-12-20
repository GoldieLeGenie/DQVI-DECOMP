#pragma once
#include <globaldefs.h>

// parts of the materiel menu windows (shop lists, prices, characters, items...)
int getPokerHandText(int index);
void drawShopRootCommands(int type, int flag);
void drawShopEquipCompare();
void drawShopHeldCounts();
void drawShopSackCount(int itemID);
void drawShopItemKind();
void drawShopBuyList(int flag);
void drawCharaItemNames();
void drawShopGiveCompare(int itemID);
void drawPartyIcons(int y, int flag);
void drawSellPriceList(int flag);
void drawItemPage();
void drawSellPrice();
void drawItemPageNumber();
void drawItemDetail(int itemID);
void drawSellQuantity(int value);
void drawPokerPayoutTable();
void drawPokerCoinsAndBet(int coin, int bet, int flag, int type);
void drawHighLowCommands(int flag);
void drawPokerHoldLabels(int* flags);
void drawMonsterBookPage();
void drawMonsterBookDetail(int index);
void drawChurchCommands();
void drawBankDigits(int value, int flag);
void drawActiveCharaHp(int flag);
void drawMemberCommandHeader(int type, int monster);
void drawCommandCursor(int x, int y);
void drawCharaIconFrame(int chara, int y);
void drawNameEditIcon(int icon, int y);
void drawCharaHpPercent(int chara, int x, int y);
void drawCharaConditionMarks(int chara, int x, int y);
void drawCharaStatusPanel(int chara, int x, int y);
void drawRaceOddsEntry(int first, int second, int value, int count, int x, int y, int flag);
void drawRaceSlimeNumber(int value, int x, int y, int flag);
void drawRaceOddsTable(int mode, int x, int y, int flag);
void drawRaceCoinValue(int value, int x, int y);
void drawSlimeTouchRankEntry(int first, int second, int third, int x, int y);
void drawDreamPlaceList(int page);                                  // DQ VI: dream places (warp list)
void drawDreamActorList(int page);                                  // DQ VI: dream actors (new dream)
void drawReceivedDreamList(int page, int maxPage);                  // DQ VI: received dreams
void drawReceivedDreamDetail();                                     // DQ VI: the chosen received dream
void drawContestRootMenu();                                          // DQ VI: best dresser contest commands
void drawTagModeRootMenu();
void drawTagModeIconGrid(int type, int value);
void drawTagModeTenantList(int page, int value, int flag);
void drawTagModeProfile(int index, int mode);
void drawTagModeTenantDetail(int index, int mode, int flag);
void drawTagModeProductionList(int page);
void drawTagModePriceInput(int value);
void drawTagModeComment();
void drawMeisanhinList(int mode);
void drawMeisanhinDetail();
void drawMuseumItemDetail(int index);
void drawShopItemHeader(int itemID);
int getShopEquipCompare(int chara, int* values, int itemID);
int getShopHeldCount(int chara, int* values, int itemID);
int getSellListRow(int* param, int chara, int index);
void drawTagModeName(int value, int flag);
void splitCommentLines(char* line1, char* line2, char* line3, char* message);
void drawSugorokuRootMenu();
void drawJisanRootCommands();
void drawMemberIconList(int page, int maxPage, int monster);
void drawMemberIconGrid(int page, int maxPage, short* list, int total);
void drawActiveCharaProfile();
void drawLuidaRootCommands();
void drawCurlingRootMenu();                                         // DQ VI: slime curling commands
void drawCurlingRecordList(int stageCount);                         // DQ VI: slime curling best scores
void drawCurlingStageList(int active, int stageCount);              // DQ VI: slime curling stages

// DQ VI (ov013) signatures
void drawShopGiveCompare();                                         // compare with the active member's equipment
void drawPokerHoldLabels();                                         // HOLD marks of the cards
void drawMemberCommandHeader(int type);
void drawPokerPayTable();
void drawPokerCoinWindow(int coin, int bet, int win, int type);
void drawDreamElementList(int kind, int page);
void drawPlayerDreamElements(int kind);
void drawPlayerDreamSpeaking();
void drawPlayerDreamMessage();
void drawPlayerDreamDetail();
void drawPartyIconGrid();
void drawChangeNamePrompt();
void drawCharaCareerWindow(int chara);
void drawJobHelpList();
void drawJobHelpTraits();
void drawJobHelpSpells();
void drawBlacksmithPrice();
void drawBlacksmithItemDetail();
void drawPartyIconPage();
void drawDamaPrompt(int type);
void drawJobChangeList(int* jobs, int count);
void drawJobChangeStatusCompare(int job);
void drawArenaPartyPrompt();
void drawArenaRankLabels();
void drawArenaExplainTexts();
void drawArenaPrizeList();
void drawArenaWinMarks();
void drawRuidaMemberHeader();
void drawRuidaMemberIcons(int index);
void drawRuidaHeroStatus();
void drawRuidaHeroAbility();
void drawRuidaHeroEquip();
void drawCurlingStageNames(int stageCount);
void drawCurlingStageInfo(int active, int stageCount);
